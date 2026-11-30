# /// script
# dependencies = [
#   "customtkinter",
# ]
# ///

"""
TVC Rocket Ground Control Station (GCS)
Sensor: LSM6DS3 | Plataforma: ESP32 WROOM-32

Inicia:
  1. Servidor TCP na porta 8080 (ESP32 se conecta aqui)
  2. Web Server SSE na porta 8081 (Dashboard no browser)
  3. GUI CustomTkinter para controle e telemetria
"""

import socket, json, threading, time, os, csv, io
import queue
from http.server import BaseHTTPRequestHandler
from socketserver import ThreadingTCPServer
import customtkinter as ctk

# ──────────────────────────────────────────
# CONFIGURAÇÕES DE REDE E IP
# ──────────────────────────────────────────
def get_local_ip():
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    try:
        s.connect(('8.8.8.8', 1))
        ip = s.getsockname()[0]
    except Exception:
        ip = '127.0.0.1'
    finally:
        s.close()
    return ip

DETECTED_IP = get_local_ip()
SERVER_IP   = '0.0.0.0'        # Bind em todas as interfaces para evitar erro na inicialização
SERVER_PORT = 8080
WEB_PORT    = 8081

# ──────────────────────────────────────────
# ESTADO GLOBAL DE TELEMETRIA E CONTROLE
# ──────────────────────────────────────────
telemetry_data = {
    "roll": 0.0, "pitch": 0.0, "yaw": 0.0,
    "gx": 0.0,   "gy": 0.0,   "gz": 0.0,
    "ax": 0.0,   "ay": 0.0,   "az": 0.0,
    "temp": 0.0,
    "servoX": 90.0, "servoZ": 90.0,
    "motor": 0, "armed": False,
    "loopMs": 0.0,
    # GPS (placeholder)
    "lat": 0.0, "lon": 0.0, "alt_gps": 0.0, "gps_fix": False,
    # Barômetro (placeholder)
    "press": 0.0, "alt_baro": 0.0,
    # Sistema
    "volt": 11.1, "pkt_s": 0, "total_pkts": 0,
}

control_params = {
    "Kp_X": 1.2, "Ki_X": 0.05, "Kd_X": 0.05,
    "Kp_Z": 1.2, "Ki_Z": 0.05, "Kd_Z": 0.05,
    "servoX_offset": 0.0, "servoZ_offset": 0.0,
    "motor_pwr": 0,
    "link_ratio": 1.0,
    "slew_rate": 100.0,
    "k_xz": 0.0,
    "k_zx": 0.0,
    "servoX_dir": 1.0,
    "servoZ_dir": 1.0,
}

# ──────────────────────────────────────────
# SSE WEB SERVER
# ──────────────────────────────────────────
sse_clients = []
sse_lock = threading.Lock()

# Erros de conexão quebrada pelo cliente (browser fecha/recarrega)
_CONN_ERRORS = (ConnectionAbortedError, ConnectionResetError, BrokenPipeError)

class WebHandler(BaseHTTPRequestHandler):
    def log_message(self, *a): pass

    def handle_error(self): pass  # silencia erros de socket no nível do handler

    def handle_one_request(self):
        """Sobrescreve para capturar erros de conexão sem travar o servidor."""
        try:
            super().handle_one_request()
        except _CONN_ERRORS:
            pass  # cliente fechou a conexão — normal, ignora silenciosamente

    def do_GET(self):
        if self.path == '/':
            try:
                base_dir = os.path.dirname(os.path.abspath(__file__)) if '__file__' in globals() else os.getcwd()
                html_path = os.path.join(base_dir, 'web', 'index.html')
                with open(html_path, 'rb') as f:
                    html_bytes = f.read()
                self.send_response(200)
                self.send_header('Content-type', 'text/html; charset=utf-8')
                self.send_header('Content-Length', str(len(html_bytes)))
                self.end_headers()
                self.wfile.write(html_bytes)
            except _CONN_ERRORS:
                pass  # cliente fechou antes de receber — ignora
            except FileNotFoundError:
                try:
                    self.send_error(404, 'index.html nao encontrado em web/')
                except _CONN_ERRORS:
                    pass
            except Exception as e:
                print(f'[WEB] Erro inesperado ao servir /: {e}')

        elif self.path == '/stream':
            try:
                self.send_response(200)
                self.send_header('Content-type', 'text/event-stream')
                self.send_header('Cache-Control', 'no-cache')
                self.send_header('Connection', 'keep-alive')
                self.send_header('Access-Control-Allow-Origin', '*')
                self.end_headers()
            except _CONN_ERRORS:
                return
            q = queue.Queue(maxsize=20)
            with sse_lock:
                sse_clients.append(q)
            try:
                while True:
                    try:
                        data = q.get(timeout=5)
                        msg = f'data: {json.dumps(data)}\n\n'.encode()
                        self.wfile.write(msg)
                        self.wfile.flush()
                    except queue.Empty:
                        # Envia keepalive (comentário SSE) para manter a conexão aberta
                        self.wfile.write(b": keepalive\n\n")
                        self.wfile.flush()
            except _CONN_ERRORS:
                pass  # browser fechou a aba / reconectando — normal
            except Exception as e:
                print(f"[WEB] Erro na conexao SSE: {e}")
            finally:
                with sse_lock:
                    if q in sse_clients:
                        sse_clients.remove(q)

    def do_OPTIONS(self):
        try:
            self.send_response(200)
            self.send_header('Access-Control-Allow-Origin', '*')
            self.send_header('Access-Control-Allow-Methods', 'GET, POST, OPTIONS')
            self.send_header('Access-Control-Allow-Headers', 'Content-Type')
            self.end_headers()
        except _CONN_ERRORS:
            pass

    def do_POST(self):
        if self.path == '/command':
            try:
                content_length = int(self.headers.get('Content-Length', 0))
                post_data = self.rfile.read(content_length)
                cmd_dict = json.loads(post_data.decode('utf-8'))
                
                # Encaminha o comando recebido para a placa conectada via TCP socket
                gcs_server.send_command(cmd_dict)
                
                self.send_response(200)
                self.send_header('Content-type', 'application/json')
                self.send_header('Access-Control-Allow-Origin', '*')
                self.end_headers()
                self.wfile.write(b'{"status":"ok"}')
            except _CONN_ERRORS:
                pass
            except Exception as e:
                try:
                    self.send_response(500)
                    self.send_header('Content-type', 'application/json')
                    self.send_header('Access-Control-Allow-Origin', '*')
                    self.end_headers()
                    self.wfile.write(json.dumps({"status": "error", "message": str(e)}).encode())
                except:
                    pass

def start_webserver():
    global WEB_PORT
    ThreadingTCPServer.allow_reuse_address = True
    server = None
    for port in range(WEB_PORT, WEB_PORT + 10):
        try:
            server = ThreadingTCPServer(('0.0.0.0', port), WebHandler)
            WEB_PORT = port
            break
        except OSError:
            continue
            
    if server is None:
        print("[WEB] Erro: Nenhuma porta disponível para o servidor Web (8081-8090)!")
        return

    threading.Thread(target=server.serve_forever, daemon=True).start()
    print(f"[WEB] Dashboard do Gêmeo Digital disponível em http://{DETECTED_IP}:{WEB_PORT}")

def broadcast_sse(data):
    with sse_lock:
        for q in list(sse_clients):
            try:
                q.put_nowait(data)
            except queue.Full:
                try: q.get_nowait()
                except queue.Empty: pass

# ──────────────────────────────────────────
# SERVIDOR TCP (ESP32 conecta aqui)
# ──────────────────────────────────────────
class GCS_Server:
    def __init__(self):
        self.server_socket = None
        self.conn = None
        self.running = False
        self.connected = False
        self._pkt_count = 0
        self._pkt_time  = time.time()
        self.send_lock = threading.Lock()

    def start(self):
        self.running = True
        threading.Thread(target=self._listen, daemon=True).start()
        # NOTA: A thread _sse_bridge foi DESATIVADA porque o ESP32 suporta apenas
        # 1 cliente SSE simultâneo. Se o browser estiver conectado em /stream e esta
        # thread também conectar, eles se expulsam mutuamente causando instabilidade.
        # Para uso direto pelo browser em http://192.168.4.1/, não precisa deste bridge.
        # threading.Thread(target=self._sse_bridge, daemon=True).start()
        threading.Thread(target=self._pkt_rate, daemon=True).start()

    def _pkt_rate(self):
        """Calcula pacotes/segundo a cada 1s."""
        while self.running:
            time.sleep(1.0)
            telemetry_data['pkt_s']       = self._pkt_count
            telemetry_data['total_pkts'] += self._pkt_count
            self._pkt_count = 0

    def _listen(self):
        try:
            self.server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            self.server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            self.server_socket.bind((SERVER_IP, SERVER_PORT))
            self.server_socket.listen(1)
            print(f"[TCP] Servidor iniciado em {DETECTED_IP}:{SERVER_PORT} (escutando em {SERVER_IP}:{SERVER_PORT})")
            while self.running:
                self.server_socket.settimeout(1.0)
                try:
                    self.conn, addr = self.server_socket.accept()
                    print(f"[TCP] ESP32 conectado via socket de {addr}")
                    self.connected = True
                    self._handle_client()
                except socket.timeout:
                    continue
        except Exception as e:
            print(f"[TCP] Erro servidor: {e}")

    def _handle_client(self):
        buf = ""
        while self.running and self.connected and self.conn:
            try:
                chunk = self.conn.recv(1024).decode('utf-8', errors='ignore')
                if not chunk:
                    break
                buf += chunk
                while '\n' in buf:
                    line, buf = buf.split('\n', 1)
                    try:
                        received = json.loads(line.strip())
                        telemetry_data.update(received)
                        self._pkt_count += 1
                        broadcast_sse(dict(telemetry_data))
                    except json.JSONDecodeError:
                        pass
            except Exception as e:
                print(f"[TCP] Conexão perdida: {e}")
                break
        self.connected = False
        if self.conn:
            try:
                self.conn.close()
            except:
                pass
            self.conn = None

    def _sse_bridge(self):
        """Thread que puxa telemetria do ESP32 via HTTP SSE caso não haja conexões TCP ativas."""
        import urllib.request
        import urllib.error
        while self.running:
            # Apenas conecta se não houver cliente TCP socket conectado
            if not self.conn:
                try:
                    req = urllib.request.Request("http://192.168.4.1/stream", headers={"Accept": "text/event-stream"})
                    with urllib.request.urlopen(req, timeout=4) as response:
                        print("[GCS Bridge] Conectado ao stream SSE do ESP32 (http://192.168.4.1/stream)")
                        self.connected = True
                        while self.running and not self.conn and self.connected:
                            line = response.readline()
                            if not line:
                                break
                            line_str = line.decode('utf-8', errors='ignore').strip()
                            if line_str.startswith("data:"):
                                data_json = line_str[5:].strip()
                                try:
                                    received = json.loads(data_json)
                                    telemetry_data.update(received)
                                    self._pkt_count += 1
                                    broadcast_sse(dict(telemetry_data))
                                except json.JSONDecodeError:
                                    pass
                except Exception as e:
                    # Falha na conexão ou timeout, limpa o estado
                    if not self.conn:
                        self.connected = False
            time.sleep(1.0)

    def send_command(self, data: dict):
        if self.connected:
            if self.conn:
                with self.send_lock:
                    try:
                        self.conn.send((json.dumps(data) + '\n').encode())
                    except Exception as e:
                        print(f"[TCP] Erro ao enviar comando: {e}")
            else:
                # Se conectado via SSE bridge, envia via HTTP POST
                threading.Thread(target=self._send_http_command, args=(data,), daemon=True).start()

    def _send_http_command(self, data: dict):
        import urllib.request
        try:
            req = urllib.request.Request(
                "http://192.168.4.1/command",
                data=json.dumps(data).encode('utf-8'),
                headers={"Content-Type": "application/json"}
            )
            with urllib.request.urlopen(req, timeout=1.5) as resp:
                resp.read()
        except Exception as e:
            print(f"[GCS Bridge] Erro ao enviar comando via HTTP POST: {e}")

gcs_server = GCS_Server()

# ──────────────────────────────────────────
# INTERFACE GRÁFICA (CustomTkinter)
# ──────────────────────────────────────────
class GCS_App(ctk.CTk):
    def __init__(self):
        super().__init__()
        self.title("TVC GCS — LSM6DS3 Monitor")
        self.geometry("980x680")
        ctk.set_appearance_mode("dark")
        self.configure(fg_color="#111111")

        # Layout principal
        self.grid_columnconfigure((0, 1, 2), weight=1)
        self.grid_rowconfigure((0, 1, 2), weight=1)

        self._build_telemetry()
        self._build_pid()
        self._build_controls()
        self._build_kinematics()
        self._build_sensor_raw()

        self._update_ui()

    # ── Telemetria ──────────────────────────────────────
    def _build_telemetry(self):
        f = ctk.CTkFrame(self, fg_color="#161616", border_width=1, border_color="#282828", corner_radius=0)
        f.grid(row=0, column=0, padx=6, pady=6, sticky="nsew")
        ctk.CTkLabel(f, text="TELEMETRIA REAL-TIME", font=("Courier New", 11, "bold"), text_color="#ff9900").pack(pady=4)
        self.telem_lbl = ctk.CTkLabel(f, text="", justify="left", font=("Courier New", 12), text_color="#ffffff")
        self.telem_lbl.pack(padx=10, pady=4)

    # ── PID ─────────────────────────────────────────────
    def _build_pid(self):
        f = ctk.CTkFrame(self, fg_color="#161616", border_width=1, border_color="#282828", corner_radius=0)
        f.grid(row=0, column=1, padx=6, pady=6, sticky="nsew")
        ctk.CTkLabel(f, text="PID — EIXO X (PITCH)", font=("Courier New", 11, "bold"), text_color="#ff9900").pack(pady=3)
        for p, v in [("Kp_X", 1.2), ("Ki_X", 0.05), ("Kd_X", 0.05)]:
            self._pid_row(f, p, v)
        ctk.CTkLabel(f, text="PID — EIXO Z (YAW)", font=("Courier New", 11, "bold"), text_color="#ff9900").pack(pady=3)
        for p, v in [("Kp_Z", 1.2), ("Ki_Z", 0.05), ("Kd_Z", 0.05)]:
            self._pid_row(f, p, v)

    def _pid_row(self, parent, param, default):
        row = ctk.CTkFrame(parent, fg_color="transparent")
        row.pack(fill="x", padx=12, pady=2)
        ctk.CTkLabel(row, text=f"{param}:", width=60, anchor="w", font=("Courier New", 11), text_color="#888888").pack(side="left")
        ent = ctk.CTkEntry(row, width=80, fg_color="#0a0a0a", border_color="#444444", font=("Courier New", 11), text_color="#ffffff")
        ent.insert(0, str(default))
        ent.pack(side="left", padx=4)
        ctk.CTkButton(row, text="SET", width=40, fg_color="#1a1a1a", border_width=1, border_color="#ff9900", hover_color="#2a2a2a", text_color="#ff9900", font=("Courier New", 11),
                      command=lambda p=param, e=ent: self._send_pid(p, e.get())).pack(side="left")

    def _send_pid(self, param, val):
        try:
            gcs_server.send_command({param: float(val)})
        except ValueError:
            pass

    # ── Controles ────────────────────────────────────────
    def _build_controls(self):
        f = ctk.CTkFrame(self, fg_color="#161616", border_width=1, border_color="#282828", corner_radius=0)
        f.grid(row=1, column=0, columnspan=2, padx=6, pady=4, sticky="nsew")
        ctk.CTkLabel(f, text="CONTROLES", font=("Courier New", 11, "bold"), text_color="#ff9900").pack(pady=3)
        row1 = ctk.CTkFrame(f, fg_color="transparent")
        row1.pack(fill="x", padx=10)

        btn_style = {"fg_color":"#1a1a1a", "border_width":1, "border_color":"#555", "hover_color":"#2a2a2a", "text_color":"#cccccc", "font":("Courier New", 11), "corner_radius":2}

        ctk.CTkButton(row1, text="CALIBRAR IMU", **btn_style,
                      command=lambda: gcs_server.send_command({"cmd": "calibrate"})).pack(side="left", expand=True, fill="x", padx=4)
        ctk.CTkButton(row1, text="VARREDURA TVC", **btn_style,
                      command=lambda: gcs_server.send_command({"cmd": "tvc_test"})).pack(side="left", expand=True, fill="x", padx=4)
        self.arm_btn = ctk.CTkButton(row1, text="ARM MOTOR", fg_color="#1a0000", border_color="#ff3333", border_width=2, text_color="#ff3333", font=("Courier New", 11, "bold"), hover_color="#2a0000",
                      command=lambda: gcs_server.send_command({"cmd": "arm"}))
        self.arm_btn.pack(side="left", expand=True, fill="x", padx=4)
        ctk.CTkButton(row1, text="DESARMAR", fg_color="#1a1a1a", border_color="#888", border_width=1, text_color="#aaa", font=("Courier New", 11), hover_color="#2a2a2a",
                      command=lambda: gcs_server.send_command({"cmd": "disarm"})).pack(side="left", expand=True, fill="x", padx=4)

        row2 = ctk.CTkFrame(f, fg_color="transparent")
        row2.pack(fill="x", padx=10, pady=6)
        # Servo offsets
        self._offset_slider(row2, "servoX_offset")
        self._offset_slider(row2, "servoZ_offset")
        
        # Motor
        ctk.CTkLabel(row2, text="Empuxo ESC:", font=("Courier New", 11)).pack(side="left", padx=6)
        self.motor_val_lbl = ctk.CTkLabel(row2, text="0%", width=40, text_color="#ff9900", font=("Courier New", 12, "bold"))
        self.motor_val_lbl.pack(side="left")
        self.motor_slider = ctk.CTkSlider(row2, from_=0, to=100, width=150, button_color="#ff9900", progress_color="#ff9900", command=self._on_motor_slide)
        self.motor_slider.set(0)
        self.motor_slider.pack(side="left", padx=10, expand=True, fill="x")

    def _offset_slider(self, parent, param):
        lbl = ctk.CTkLabel(parent, text=f"{param}: 0", font=("Courier New", 11))
        lbl.pack(side="left", padx=4)
        sl = ctk.CTkSlider(parent, from_=-15, to=15, button_color="#555", progress_color="#888", width=100,
                           command=lambda v, p=param, l=lbl: self._update_offset(p, v, l))
        sl.set(0)
        sl.pack(side="left", padx=4)

    def _update_offset(self, param, val, lbl):
        val = round(float(val), 1)
        lbl.configure(text=f"{param}: {val}")
        gcs_server.send_command({param: val})

    def _on_motor_slide(self, val):
        val = int(val)
        self.motor_val_lbl.configure(text=f"{val}%")
        gcs_server.send_command({"motor_pwr": val})

    # ── Cinemática & Adaptação (TCC) ─────────────────────
    def _build_kinematics(self):
        f = ctk.CTkFrame(self, fg_color="#161616", border_width=1, border_color="#282828", corner_radius=0)
        f.grid(row=2, column=0, columnspan=2, padx=6, pady=6, sticky="nsew")
        ctk.CTkLabel(f, text="CINEMÁTICA E ADAPTAÇÃO (TCC)", font=("Courier New", 11, "bold"), text_color="#ff9900").pack(pady=4)

        # Grid horizontal para os parâmetros
        grid_frame = ctk.CTkFrame(f, fg_color="transparent")
        grid_frame.pack(fill="both", expand=True, padx=10, pady=2)
        grid_frame.grid_columnconfigure((0, 1), weight=1)

        # Coluna da esquerda: Linkage Ratio & Slew Rate
        left_col = ctk.CTkFrame(grid_frame, fg_color="transparent")
        left_col.grid(row=0, column=0, padx=10, pady=2, sticky="nsew")
        self._kin_row(left_col, "link_ratio", 1.0, "Linkage Ratio")
        self._kin_row(left_col, "slew_rate", 500.0, "Slew Rate (°/s)")

        # Coluna da direita: Cross X-Z & Cross Z-X
        right_col = ctk.CTkFrame(grid_frame, fg_color="transparent")
        right_col.grid(row=0, column=1, padx=10, pady=2, sticky="nsew")
        self._kin_row(right_col, "k_xz", 0.0, "Cross X-Z (Kxz)")
        self._kin_row(right_col, "k_zx", 0.0, "Cross Z-X (Kzx)")

        # Direção dos Servos (Normal / Invertido)
        dir_frame = ctk.CTkFrame(f, fg_color="transparent")
        dir_frame.pack(fill="x", padx=10, pady=4)

        ctk.CTkLabel(dir_frame, text="Servo X Dir:", font=("Courier New", 11), text_color="#888888").pack(side="left", padx=5)
        self.btn_dir_x = ctk.CTkButton(dir_frame, text="NORMAL (+1.0)", width=120, fg_color="#1a1a1a", border_width=1, border_color="#ff9900", hover_color="#2a2a2a", text_color="#ff9900", font=("Courier New", 10),
                                       command=lambda: self._toggle_servo_dir("servoX_dir", self.btn_dir_x))
        self.btn_dir_x.pack(side="left", padx=5)

        ctk.CTkLabel(dir_frame, text="Servo Z Dir:", font=("Courier New", 11), text_color="#888888").pack(side="left", padx=15)
        self.btn_dir_z = ctk.CTkButton(dir_frame, text="NORMAL (+1.0)", width=120, fg_color="#1a1a1a", border_width=1, border_color="#ff9900", hover_color="#2a2a2a", text_color="#ff9900", font=("Courier New", 10),
                                       command=lambda: self._toggle_servo_dir("servoZ_dir", self.btn_dir_z))
        self.btn_dir_z.pack(side="left", padx=5)

    def _kin_row(self, parent, param, default, display_name):
        row = ctk.CTkFrame(parent, fg_color="transparent")
        row.pack(fill="x", pady=2)
        ctk.CTkLabel(row, text=f"{display_name}:", width=120, anchor="w", font=("Courier New", 11), text_color="#888888").pack(side="left")
        ent = ctk.CTkEntry(row, width=80, fg_color="#0a0a0a", border_color="#444444", font=("Courier New", 11), text_color="#ffffff")
        ent.insert(0, str(default))
        ent.pack(side="left", padx=4)
        ctk.CTkButton(row, text="SET", width=40, fg_color="#1a1a1a", border_width=1, border_color="#ff9900", hover_color="#2a2a2a", text_color="#ff9900", font=("Courier New", 11),
                      command=lambda p=param, e=ent: self._send_kin(p, e.get())).pack(side="left")

    def _send_kin(self, param, val):
        try:
            val_float = float(val)
            control_params[param] = val_float
            gcs_server.send_command({param: val_float})
        except ValueError:
            pass

    def _toggle_servo_dir(self, param, button):
        current_val = control_params.get(param, 1.0)
        new_val = -1.0 if current_val == 1.0 else 1.0
        control_params[param] = new_val
        text = "INVERTIDO (-1.0)" if new_val == -1.0 else "NORMAL (+1.0)"
        color = "#ff3333" if new_val == -1.0 else "#ff9900"
        button.configure(text=text, border_color=color, text_color=color)
        gcs_server.send_command({param: new_val})

    # ── Sensor Raw ───────────────────────────────────────
    def _build_sensor_raw(self):
        f = ctk.CTkFrame(self, fg_color="#161616", border_width=1, border_color="#282828", corner_radius=0)
        f.grid(row=0, column=2, rowspan=3, padx=6, pady=6, sticky="nsew")
        ctk.CTkLabel(f, text="DADOS RAW — LSM6DS3", font=("Courier New", 11, "bold"), text_color="#ff9900").pack(pady=4)
        self.raw_lbl = ctk.CTkLabel(f, text="", justify="left", font=("Courier New", 11), text_color="#dddddd")
        self.raw_lbl.pack(padx=10, pady=4)
        ctk.CTkLabel(f, text="── Log Recente ──", font=("Courier New", 9), text_color="#ff9900").pack(pady=2)
        self.log_box = ctk.CTkTextbox(f, width=280, height=200, font=("Courier New", 9), fg_color="#0a0a0a", border_color="#333", border_width=1, text_color="#999999")
        self.log_box.pack(padx=6, pady=4, fill="both", expand=True)
        ctk.CTkButton(f, text="EXPORT CSV", fg_color="#1a1a1a", border_width=1, border_color="#ff9900", hover_color="#2a2a2a", text_color="#ff9900", font=("Courier New", 11), command=self._export_csv).pack(pady=4)

    def _export_csv(self):
        import datetime
        fname = f"tvc_log_{datetime.datetime.now().strftime('%Y%m%d_%H%M%S')}.csv"
        with open(fname, 'w', newline='') as fp:
            w = csv.writer(fp)
            w.writerow(list(telemetry_data.keys()))
            w.writerow(list(telemetry_data.values()))
        self.log_box.insert("end", f"[CSV] Salvo: {fname}\n")
        self.log_box.see("end")

    # ── Update loop ──────────────────────────────────────
    def _update_ui(self):
        t = telemetry_data
        st = "● CONECTADO" if gcs_server.connected else "○ DESCONECTADO"
        col = "#00ff88" if gcs_server.connected else "#ff4444"

        ttext = (
            f"Status : {st}\n"
            f"────────────────────\n"
            f"Roll   : {t['roll']:8.2f}°\n"
            f"Pitch  : {t['pitch']:8.2f}°\n"
            f"Yaw    : {t['yaw']:8.2f}°\n"
            f"────────────────────\n"
            f"Servo X: {t['servoX']:8.2f}°\n"
            f"Servo Z: {t['servoZ']:8.2f}°\n"
            f"Motor  : {t['motor']} %\n"
            f"Armed  : {'YES ■' if t['armed'] else 'NO  □'}\n"
            f"────────────────────\n"
            f"PKT/s  : {t['pkt_s']}\n"
            f"Total  : {t['total_pkts']}\n"
            f"Loop   : {t['loopMs']:.1f} ms"
        )
        self.telem_lbl.configure(text=ttext, text_color=col)
        
        # Arm button glow
        if hasattr(self, 'arm_btn'):
            if t['armed']:
                self.arm_btn.configure(fg_color="#3a0000", border_color="#ff9900", text_color="#ff9900")
            else:
                self.arm_btn.configure(fg_color="#1a0000", border_color="#ff3333", text_color="#ff3333")

        rtext = (
            f"Gx: {t['gx']:8.3f} dps\n"
            f"Gy: {t['gy']:8.3f} dps\n"
            f"Gz: {t['gz']:8.3f} dps\n"
            f"Ax: {t['ax']:8.3f} g\n"
            f"Ay: {t['ay']:8.3f} g\n"
            f"Az: {t['az']:8.3f} g\n"
            f"T°: {t['temp']:.2f} °C\n"
            f"────────────────────\n"
            f"GPS Fix: {'SIM' if t['gps_fix'] else 'NO FIX'}\n"
            f"Lat    : {t['lat']:.6f}\n"
            f"Lon    : {t['lon']:.6f}\n"
            f"Alt GPS: {t['alt_gps']:.1f} m\n"
            f"Press  : {t['press']:.1f} hPa\n"
            f"Alt Bar: {t['alt_baro']:.1f} m"
        )
        self.raw_lbl.configure(text=rtext)

        # Log box (serial-style)
        if gcs_server.connected:
            entry = (f"R:{t['roll']:.1f} P:{t['pitch']:.1f} "
                     f"Gx:{t['gx']:.1f} Gy:{t['gy']:.1f} Gz:{t['gz']:.1f} "
                     f"T:{t['temp']:.1f}°C\n")
            self.log_box.insert("end", entry)
            self.log_box.see("end")
            lines = int(self.log_box.index("end-1c").split('.')[0])
            if lines > 500:
                self.log_box.delete("1.0", f"{lines-500}.0")

        self.after(100, self._update_ui)

# ──────────────────────────────────────────
# MAIN
# ──────────────────────────────────────────
if __name__ == "__main__":
    start_webserver()
    gcs_server.start()
    app = GCS_App()
    app.mainloop()

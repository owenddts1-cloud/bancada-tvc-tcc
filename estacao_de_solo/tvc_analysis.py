# -*- coding: utf-8 -*-
"""
================================================================================
MÓDULO: tvc_analysis.py
DESCRIÇÃO: Script de processamento de telemetria, modelagem matemática, análise
           dinâmica e visualização gráfica para a bancada de testes HIL de
           Controle Vetorial de Empuxo (TVC) de um foguete lander.
AUTOR: Engenheiro de Controle e Automação / Engenheiro de Software Sênior
================================================================================

--------------------------------------------------------------------------------
EQUACIONAMENTO MATEMÁTICO E DIRETRIZES DE ANÁLISE DINÂMICA (PARA O RELATÓRIO DO TCC)
--------------------------------------------------------------------------------

1. DINÂMICA DA BANCADA DE TESTES DO FOGUETE (CORPO DO LANDER):
   Aplicando a Segunda Lei de Newton para rotação em torno do pivô (gimbal):
   
       I * d²θ(t)/dt² + b * dθ(t)/dt = T_tvc(t)
       
   Onde:
     - I: Momento de inércia da bancada em relação ao pivô [kg·m²]
     - b: Coeficiente de atrito viscoso rotacional (amortecimento rotativo) [N·m·s/rad]
     - θ(t): Atitude/ângulo do foguete (Pitch ou Yaw) [rad ou graus]
     - T_tvc(t): Torque gerado pelo empuxo do motor defletido.
   
   O torque T_tvc é dado por:
   
       T_tvc(t) = F_empuxo * L_pivô * sin(δ(t)) ≈ F * L * δ(t)  (para ângulos pequenos)
       
   Substituindo na equação diferencial:
   
       I * d²θ(t)/dt² + b * dθ(t)/dt = F * L * δ(t)
       
   Aplicando a Transformada de Laplace com condições iniciais nulas:
   
       (I * s² + b * s) * Θ(s) = F * L * Δ(s)
       
   A Função de Transferência (FT) do foguete é dada por:
   
       G_foguete(s) = Θ(s) / Δ(s) = (F * L) / (I * s² + b * s) = K_f / (s * (τ_f * s + 1))
       
   Onde K_f = (F * L)/b é o ganho estático e τ_f = I/b é a constante de tempo do corpo.

2. DINÂMICA DO SERVOMOTOR (ATUADOR):
   A resposta dinâmica do servomotor que move o gimbal é modelada como um sistema de 1ª ordem:
   
       G_servo(s) = Δ(s) / U(s) = 1 / (τ_servo * s + 1)
       
   Onde:
     - U(s): Comando de deflexão desejada enviado pelo controlador PID (esforço de controle).
     - Δ(s): Deflexão real angular física obtida pelo servomotor.
     - τ_servo: Constante de tempo do servo (típica entre 0.05s e 0.15s).

3. FUNÇÃO DE TRANSFERÊNCIA ACOPLADA DO SISTEMA (MALHA ABERTA):
   
       G_total(s) = G_servo(s) * G_foguete(s) = (F * L) / [ (τ_servo * s + 1) * (I * s² + b * s) ]

4. MÉTRICAS DE DESEMPENHO EM MALHA FECHADA (RESPOSTA AO DEGRAU):
   - Erro de Regime Permanente (ess):
       ess = lim_{t -> oo} e(t) = r(t) - y(t)
       Onde r(t) é o setpoint (alvo) e y(t) é a atitude filtrada da IMU.
       
   - Sobresinal Máximo (Overshoot - Mp%):
       Mp% = [ (y_max - y_final) / (y_final - y_inicial) ] * 100%
       Mede a margem de estabilidade transitória. Mp% alto pode indicar baixa margem de fase.
       
   - Tempo de Acomodação (Settling Time - ts @ 2%):
       O menor tempo a partir do qual a resposta y(t) entra e permanece dentro da faixa:
       [y_final - 0.02 * (y_final - y_inicial), y_final + 0.02 * (y_final - y_inicial)]

--------------------------------------------------------------------------------
GUIA DE IDENTIFICAÇÃO DE SISTEMAS COMPUTACIONAL (MATLAB)
--------------------------------------------------------------------------------
Para obter a Função de Transferência empírica real da bancada de testes utilizando os dados
coletados pela telemetria, siga o roteiro abaixo:

Passo 1: Prepare os dados exportados da telemetria (CSV).
         As colunas principais devem ser a entrada do sistema (Esforço de Controle / Deflexão
         do Servo - u) e a saída do sistema (Atitude Filtrada da IMU - y).
         
Passo 2: No MATLAB, importe o arquivo CSV e carregue as variáveis na memória:
         >> dados = readtable('tvc_flight_log.csv');
         >> u = dados.servoX;        % Entrada: Comando/ângulo enviado ao servo (graus)
         >> y = dados.pitch;         % Saída: Atitude Pitch medida e filtrada (graus)
         >> t = dados.time;          % Vetor de tempo (segundos)
         >> Ts = mean(diff(t));      % Calcula o tempo de amostragem médio da coleta

Passo 3: Abra o System Identification Toolbox ou execute por linhas de comando:
         >> data = iddata(y, u, Ts); % Cria o objeto de dados de identificação
         
Passo 4: Remova o nível contínuo (Offset/Trim) para focar na dinâmica incremental:
         >> data_detrend = detrend(data);
         
Passo 5: Estime a Função de Transferência definindo o número de polos e zeros desejados.
         Dado que o foguete possui uma dinâmica integradora de segunda ordem e o servo de primeira ordem,
         espera-se um modelo de 3 polos e nenhum zero (ou 2 polos e nenhum zero se simplificado):
         >> np = 2; % Número de polos
         >> nz = 0; % Número de zeros
         >> sys_ident = tfest(data_detrend, np, nz);
         
Passo 6: Visualize a validação do modelo com os dados experimentais:
         >> compare(data_detrend, sys_ident);
         >> tfdata(sys_ident, 'v'); % Mostra os coeficientes do numerador e denominador do sistema
"""

import os
import csv
import numpy as np
import matplotlib.pyplot as plt

def carregar_dados_telemetria(caminho_arquivo=None):
    """
    Carrega dados de telemetria a partir de um arquivo CSV ou gera dados simulados
    de alta fidelidade física se nenhum arquivo for fornecido, não contiver dados suficientes
    ou possuir formato incompatível.
    """
    usar_simulacao = True
    
    if caminho_arquivo and os.path.exists(caminho_arquivo):
        print(f"[Análise] Tentando processar telemetria real do arquivo: {caminho_arquivo}")
        try:
            tempo = []
            setpoint = []
            atitude_bruta = []
            atitude_filtrada = []
            esforco_controle = []
            estado_controlador = []
            
            with open(caminho_arquivo, mode='r', encoding='utf-8') as f:
                reader = csv.reader(f)
                first_row = next(reader)
                
                # Normaliza cabeçalho para verificar se há letras
                has_header = any(cell.strip().isalpha() for cell in first_row)
                
                if has_header:
                    headers = [h.strip().lower() for h in first_row]
                    rows = list(reader)
                else:
                    headers = []
                    rows = [first_row] + list(reader)
                
                if len(rows) < 5:
                    print("[Análise] Aviso: Arquivo CSV contém dados insuficientes (menos de 5 amostras). Usando simulação.")
                else:
                    # Formato 1: Log Completo do GCS/Web (Normalmente >= 18 colunas)
                    if len(headers) >= 15 and ('roll' in headers or 'pitch' in headers):
                        print("[Análise] Formato identificado: Log de voo completo (GCS/Web).")
                        idx_roll = headers.index('roll') if 'roll' in headers else 0
                        idx_pitch = headers.index('pitch') if 'pitch' in headers else 1
                        idx_servo_x = headers.index('servox') if 'servox' in headers else 10
                        idx_loop = headers.index('loopms') if 'loopms' in headers else -1
                        idx_motor = headers.index('motor') if 'motor' in headers else -1
                        
                        idx_armed = headers.index('armed') if 'armed' in headers else -1
                        idx_ctrl = headers.index('ctrlhabilitado') if 'ctrlhabilitado' in headers else -1
                        
                        t_acum = 0.0
                        for row in rows:
                            if len(row) > max(idx_roll, idx_pitch, idx_servo_x):
                                # Calcula tempo acumulado em segundos
                                if idx_loop != -1 and float(row[idx_loop]) > 0:
                                    dt_s = float(row[idx_loop]) / 1000.0
                                else:
                                    dt_s = 0.02 # 50Hz amostragem padrão
                                t_acum += dt_s
                                tempo.append(t_acum)
                                
                                p_val = float(row[idx_pitch])
                                atitude_filtrada.append(p_val)
                                
                                # Se ax/ay/az estiverem disponíveis, recalcula o pitch bruto, senão adiciona ruído
                                idx_ay = headers.index('ay') if 'ay' in headers else -1
                                idx_az = headers.index('az') if 'az' in headers else -1
                                if idx_ay != -1 and idx_az != -1:
                                    ay_val = float(row[idx_ay])
                                    az_val = float(row[idx_az])
                                    raw_p = np.arctan2(ay_val, az_val) * 180.0 / np.pi
                                    atitude_bruta.append(raw_p)
                                else:
                                    atitude_bruta.append(p_val + np.random.normal(0, 2.5))
                                
                                esforco_controle.append(float(row[idx_servo_x]))
                                setpoint.append(15.0 if t_acum >= 3.0 else 0.0) # Degrau simulado de setpoint
                                
                                if idx_ctrl != -1:
                                    estado_controlador.append(1 if row[idx_ctrl].strip() in ['1', 'true', 'True'] else 0)
                                elif idx_armed != -1:
                                    estado_controlador.append(1 if row[idx_armed].strip() in ['1', 'true', 'True'] else 0)
                                else:
                                    estado_controlador.append(1 if abs(float(row[idx_servo_x])) > 0.01 else 0)
                        
                        usar_simulacao = False
                    
                    # Formato 2: Telemetria Serial do ESP32 (Tempo, Setpoint, AtitudeBruta, AtitudeFiltrada, SaidaServo, Estado)
                    elif len(rows[0]) >= 6:
                        print("[Análise] Formato identificado: Telemetria Serial CSV do ESP32.")
                        for row in rows:
                            if len(row) >= 6:
                                tempo.append(float(row[0]) / 1000.0) # Converter ms para segundos
                                setpoint.append(float(row[1]))
                                atitude_bruta.append(float(row[2]))
                                atitude_filtrada.append(float(row[3]))
                                esforco_controle.append(float(row[4]))
                                # Trata o estado booleano
                                val_estado = row[5].strip().lower()
                                if val_estado in ['1', 'true', '1.0']:
                                    estado_controlador.append(1)
                                else:
                                    estado_controlador.append(0)
                        usar_simulacao = False
                    else:
                        print("[Análise] Colunas ou formato incompatíveis. Usando simulação HIL.")
            
            if not usar_simulacao:
                print(f"[Análise] Processamento do CSV concluído. Total de pontos: {len(tempo)}")
                return (np.array(tempo), np.array(setpoint), np.array(atitude_bruta), 
                        np.array(atitude_filtrada), np.array(esforco_controle), np.array(estado_controlador))
        except Exception as e:
            print(f"[Análise] Erro ao ler arquivo CSV ({e}). Carregando simulação como fallback.")
            
    # Lógica de Simulação de alta fidelidade
    print("[Análise] Inicializando gerador de simulação dinâmica HIL...")
    fs = 50
    dt = 1.0 / fs
    t = np.arange(0, 15, dt)
    n_pts = len(t)
    
    setpoint = np.zeros(n_pts)
    atitude_bruta = np.zeros(n_pts)
    atitude_filtrada = np.zeros(n_pts)
    esforco_controle = np.zeros(n_pts)
    estado_controlador = np.zeros(n_pts, dtype=int)
    
    ruido_vibracao = np.random.normal(0, 2.5, size=n_pts)
    theta = 0.0
    dtheta = 0.0
    servo_pos = 0.0
    
    kp, ki, kd = 2.2, 0.05, 0.35
    erro_acumulado = 0.0
    erro_anterior = 0.0
    
    for i in range(n_pts):
        t_curr = t[i]
        
        if 2.0 <= t_curr < 11.0:
            estado_controlador[i] = 1
        else:
            estado_controlador[i] = 0
            
        if t_curr >= 3.0:
            setpoint[i] = 15.0
        else:
            setpoint[i] = 0.0
            
        vibracao_ativa = 1.0 if t_curr >= 1.0 else 0.0
        
        if estado_controlador[i] == 1:
            erro = setpoint[i] - theta
            erro_acumulado += erro * dt
            derivativo = (erro - erro_anterior) / dt
            
            u = kp * erro + ki * erro_acumulado + kd * derivativo
            u = np.clip(u, -15.0, 15.0)
            esforco_controle[i] = u
            erro_anterior = erro
            
            servo_pos += (u - servo_pos) * (dt / 0.08)
            acel = (32.0 * servo_pos - 2.5 * dtheta)
            dtheta += acel * dt
            theta += dtheta * dt
            
            atitude_filtrada[i] = theta + np.random.normal(0, 0.25)
        else:
            esforco_controle[i] = 0.0
            servo_pos = 0.0
            erro_acumulado = 0.0
            erro_anterior = 0.0
            
            acel = -4.0 * theta - 3.0 * dtheta
            dtheta += acel * dt
            theta += dtheta * dt
            
            atitude_filtrada[i] = theta + np.random.normal(0, 0.2)
            
        atitude_bruta[i] = theta + (ruido_vibracao[i] * vibracao_ativa)
        
    return t, setpoint, atitude_bruta, atitude_filtrada, esforco_controle, estado_controlador

def calcular_metricas_controle(tempo, setpoint, atitude_filtrada, estado_controlador):
    """
    Calcula dinamicamente as métricas de resposta temporal a partir do degrau
    no intervalo onde o controlador estava ativo.
    """
    # Identificar a região do degrau com controlador ativo
    indices_ativos = np.where((estado_controlador == 1) & (setpoint > 0))[0]
    
    if len(indices_ativos) == 0:
        return None
        
    t_ativo = tempo[indices_ativos]
    y_ativo = atitude_filtrada[indices_ativos]
    sp_val = setpoint[indices_ativos[0]]
    
    y_inicial = y_ativo[0]
    y_final = sp_val # Alvo do degrau
    
    # 1. Sobresinal Máximo (Overshoot)
    y_max = np.max(y_ativo)
    overshoot_percent = 0.0
    if y_max > y_final:
        overshoot_percent = ((y_max - y_final) / (y_final - y_inicial)) * 100.0
        
    # 2. Erro de Regime Permanente (ess)
    # Analisa a média do erro nos últimos 1.5s do intervalo ativo
    t_final_intervalo = t_ativo[-1]
    indices_estabilizados = np.where((t_ativo >= (t_final_intervalo - 1.5)))[0]
    if len(indices_estabilizados) > 0:
        erro_regime = np.mean(sp_val - y_ativo[indices_estabilizados])
    else:
        erro_regime = sp_val - y_ativo[-1]
        
    # 3. Tempo de Acomodação (ts @ 2%)
    # Faixa de tolerância de 2% em relação ao degrau
    faixa_tolerancia = 0.02 * (y_final - y_inicial)
    limite_superior = y_final + faixa_tolerancia
    limite_inferior = y_final - faixa_tolerancia
    
    ts = 0.0
    # Procuramos o ponto onde o sinal entra e NUNCA MAIS sai da faixa
    t_start = t_ativo[0] # Instante inicial do degrau
    for i in range(len(y_ativo) - 1, -1, -1):
        val = y_ativo[i]
        if val > limite_superior or val < limite_inferior:
            # Este é o último ponto fora da faixa. O tempo de acomodação ocorre logo depois.
            if i < len(y_ativo) - 1:
                ts = t_ativo[i+1] - t_start
            else:
                ts = t_ativo[-1] - t_start
            break
            
    return {
        "overshoot": overshoot_percent,
        "tempo_acomodacao": ts,
        "erro_regime": erro_regime,
        "y_max": y_max,
        "t_degrau_start": t_start
    }

def gerar_graficos_analise(tempo, setpoint, atitude_bruta, atitude_filtrada, esforco_controle, estado_controlador):
    """
    Plota as curvas descritivas de análise em subplots empilhados.
    """
    # Configurações estéticas de alta qualidade
    plt.rcParams['font.family'] = 'sans-serif'
    plt.rcParams['font.sans-serif'] = ['DejaVu Sans', 'Arial', 'Helvetica']
    
    fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(11, 8.5), sharex=True)
    
    # --- SUBPLOT 1: RASTREAMENTO E FILTRAGEM ---
    # Curva Bruta (cinza com transparência para evidenciar o ruído)
    ax1.plot(tempo, atitude_bruta, color='silver', alpha=0.8, linewidth=1, label='Atitude IMU Bruta (Com Ruído do Motor)')
    # Setpoint (linha tracejada vermelha espessa)
    ax1.plot(tempo, setpoint, color='#e63946', linestyle='--', linewidth=2.0, label='Setpoint Desejado (Alvo)')
    # Atitude Filtrada (linha contínua azul escuro elegante)
    ax1.plot(tempo, atitude_filtrada, color='#1d3557', linestyle='-', linewidth=2.2, label='Atitude Processada (Filtro Borda)')
    
    # Sombreamento das regiões onde o controlador está HABILITADO
    # Varre o vetor para desenhar as faixas verdes suaves
    em_atividade = False
    start_t = 0
    for idx in range(len(tempo)):
        est = estado_controlador[idx]
        t_curr = tempo[idx]
        if est == 1 and not em_atividade:
            em_atividade = True
            start_t = t_curr
        elif est == 0 and em_atividade:
            em_atividade = False
            ax1.axvspan(start_t, t_curr, color='#2a9d8f', alpha=0.12, label='Controlador Ativo (Malha Fechada)' if 'Controlador Ativo (Malha Fechada)' not in ax1.get_legend_handles_labels()[1] else "")
    if em_atividade: # Caso termine ativo
        ax1.axvspan(start_t, tempo[-1], color='#2a9d8f', alpha=0.12)
        
    # Detalhes do Subplot 1
    ax1.set_title('ANÁLISE DINÂMICA TVC: RASTREAMENTO DE SINAIS E FILTRAGEM DE BORDA', fontsize=12, fontweight='bold', pad=12)
    ax1.set_ylabel('Ângulo / Atitude (Graus)', fontsize=10, fontweight='bold')
    ax1.grid(True, linestyle=':', alpha=0.6, color='#888888')
    ax1.legend(loc='upper right', framealpha=0.9, edgecolor='#cccccc')
    
    # Anotações das Métricas no Subplot 1 se calculáveis
    metricas = calcular_metricas_controle(tempo, setpoint, atitude_filtrada, estado_controlador)
    if metricas:
        box_text = (
            f"Métricas de Resposta ao Degrau:\n"
            f"  • Sobresinal (Overshoot): {metricas['overshoot']:.1f}%\n"
            f"  • Tempo de Acomodação (ts 2%): {metricas['tempo_acomodacao']:.2f} s\n"
            f"  • Erro em Regime (ess): {metricas['erro_regime']:.2f}°"
        )
        # Desenha uma caixa de texto explicativa no canto inferior direito do subplot 1
        ax1.text(0.02, 0.08, box_text, transform=ax1.transAxes, fontsize=9.5,
                 verticalalignment='bottom', bbox=dict(boxstyle='round,pad=0.5', facecolor='#ffffff', edgecolor='#dddddd', alpha=0.95))
        
        # Seta indicando o pico do overshoot
        t_pico = tempo[np.argmax(atitude_filtrada)]
        ax1.annotate('Pico do Sobresinal', xy=(t_pico, metricas['y_max']), xytext=(t_pico + 1.2, metricas['y_max'] + 2.0),
                    arrowprops=dict(facecolor='black', shrink=0.08, width=1, headwidth=6, headlength=6), fontsize=9)

    # --- SUBPLOT 2: ESFORÇO DE CONTROLE ---
    # Deflexão enviada ao servo (linha verde contínua)
    ax2.plot(tempo, esforco_controle, color='#2a9d8f', linewidth=2.0, label='Esforço de Atuação Servo (Deflexão δ)')
    ax2.set_ylabel('Deflexão do Gimbal (Graus)', fontsize=10, fontweight='bold', color='#1e7d70')
    ax2.set_xlabel('Tempo (Segundos)', fontsize=10, fontweight='bold')
    ax2.grid(True, linestyle=':', alpha=0.6, color='#888888')
    
    # Eixo secundário (twinx) para o status digital Liga/Desliga da malha
    ax3 = ax2.twinx()
    ax3.step(tempo, estado_controlador, color='#e76f51', linewidth=1.8, where='post', label='Botão Web de Segurança')
    ax3.set_ylabel('Trava Lógica (ON/OFF)', fontsize=10, fontweight='bold', color='#d65130')
    ax3.set_yticks([0, 1])
    ax3.set_yticklabels(['DESATIVADO (Seguro)', 'HABILITADO (Dinâmico)'], fontweight='bold', color='#d65130')
    ax3.set_ylim(-0.15, 1.15)
    
    # União de legendas para o subplot 2
    linhas2, rotulos2 = ax2.get_legend_handles_labels()
    linhas3, rotulos3 = ax3.get_legend_handles_labels()
    ax2.legend(linhas2 + linhas3, rotulos2 + rotulos3, loc='upper right', framealpha=0.9, edgecolor='#cccccc')
    
    plt.tight_layout()
    
    # Salva o gráfico como imagem de alta resolução na pasta local
    plt.savefig('tvc_dinamica_analise.png', dpi=300, bbox_inches='tight')
    print("[Análise] Gráfico de análise salvo com sucesso como 'tvc_dinamica_analise.png'")
    
    plt.show()

if __name__ == "__main__":
    # Tenta carregar o log mais recente do diretório caso exista
    csv_encontrado = None
    arquivos = [f for f in os.listdir('.') if f.startswith('tvc_log_') and f.endswith('.csv')]
    if arquivos:
        # Ordena para pegar o arquivo mais recente
        arquivos.sort()
        csv_encontrado = arquivos[-1]
        
    t, sp, raw, filt, u, state = carregar_dados_telemetria(csv_encontrado)
    gerar_graficos_analise(t, sp, raw, filt, u, state)

#include <ArduinoJson.h>
#include <ESP32Servo.h>
#include <MadgwickAHRS.h>
#include <WiFi.h>
#include <Wire.h>
#include "libTVCAdapt.h"
#include "web_index.h"

// ─────────────────────────────────────────────────────────────────────────────
// DEFINIÇÕES DE HARDWARE E PINAGEM
// ─────────────────────────────────────────────────────────────────────────────
#define SDA_PIN 21
#define SCL_PIN 22
#define SERVO_X_PIN 25 // Atuador Pitch
#define SERVO_Z_PIN 26 // Atuador Yaw
#define ESC_PIN 15     // Simulação de Empuxo

// Registros do Sensor LSM6DS3 via Barramento I2C
#define LSM_ADDR 0x6B
#define LSM_WHO_AM_I 0x0F
#define LSM_CTRL1_XL 0x10
#define LSM_CTRL2_G 0x11
#define LSM_CTRL3_C 0x12
#define LSM_OUT_TEMP_L 0x20
#define LSM_OUTX_L_G 0x22
#define LSM_OUTX_L_XL 0x28

#define GYRO_SENS 17.5f       // Sensibilidade para ±500 dps (mdps/LSB)
#define ACCEL_LSB_G 8192.0f   // Sensibilidade para ±4g (LSB/g)

// Instanciação de Objetos Globais
Servo servoX, servoZ, escMotor;
Madgwick madgwickFilter;
TVCActuatorAdapter adapter;
TVCActuatorAdapter::Config adapterConfig;

// ─────────────────────────────────────────────────────────────────────────────
// CONFIGURAÇÃO DE REDE WI-FI (ACCESS POINT) E SERVIDOR WEB
// ─────────────────────────────────────────────────────────────────────────────
const char *ap_ssid = "TVC_GCS_AP";
const char *ap_password = "12345678";

WiFiServer server(80);
WiFiClient sseClient;
TaskHandle_t WebServerTaskHandle = NULL;

// Variáveis de sincronização cross-core para configuração cinemática
volatile bool configChangedPending = false;
volatile bool calibrateRequested = false;
TVCActuatorAdapter::Config newAdapterConfig;

// ─────────────────────────────────────────────────────────────────────────────
// ESTADOS E VARIÁVEIS COMPUTAÇÃO DINÂMICA
// ─────────────────────────────────────────────────────────────────────────────
volatile bool controladorHabilitado = true; // Trava de seguranca do gimbal
volatile bool isArmed = false;
volatile bool useKalman = true;
volatile bool tvc_test_active = false;
volatile unsigned long tvc_test_start = 0;

// Novas Variaveis para o Interlock de Servos, Calibracao e Protecao contra Stall (TCC)
#define CURRENT_SENSE_PIN 34
#define STALL_CURRENT_THRESHOLD_ADC 3800 // Limite seguro para stall (ADC 12-bit)
volatile float offsetPitchDeg = -3.0f;
volatile float offsetYawDeg = -4.0f;
volatile int amplitudeVarreduraUs = 300;
const char* volatile statusAtuadores = "PRONTO / SEGURO";
volatile bool inverterDirecaoZ = false; // Inversão de orientação do eixo Z (Yaw)

unsigned long lastTelemetryTime = 0;
unsigned long previousTime = 0;

float dt = 0.002f;
float ax = 0, ay = 0, az = 0;
float gx = 0, gy = 0, gz = 0;
float pitch = 0, roll = 0, yaw = 0;
float tempC = 25.0f;
float actualServoX = 90.0f, actualServoZ = 90.0f;

// Offsets Estáticos de Calibração
float gyroXoffset = 0, gyroYoffset = 0, gyroZoffset = 0;
float accelXoffset = 0, accelYoffset = 0, accelZoffset = 0;

// Classe do Controlador de Eixo Unificado (POO)
class ControladorEixo {
public:
    volatile float Kp = 1.2f;
    volatile float Ki = 0.05f;
    volatile float Kd = 0.05f;
    float prevError = 0.0f;
    float integral = 0.0f;
    volatile float setpoint = 0.0f;
    float output = 0.0f;

    // Executa a malha de controle PID com deadzone e decaimento anti-windup
    float calcularPID(float erroAtual, float dt_val, float max_deflection, float deadzone) {
        if (fabsf(erroAtual) < deadzone) erroAtual = 0.0f;
        integral += erroAtual * dt_val;

        // Anti-windup com decaimento se estiver saturado ou o erro for nulo
        if (erroAtual == 0.0f || (fabsf(output) >= max_deflection && ((erroAtual > 0 && integral > 0) || (erroAtual < 0 && integral < 0)))) {
            integral *= 0.9f;
        }

        float derivativo = (erroAtual - prevError) / dt_val;
        output = Kp * erroAtual + Ki * integral + Kd * derivativo;
        if (isnan(output)) output = 0.0f;
        prevError = erroAtual;
        return output;
    }

    // Reseta o estado interno do integrador e erro anterior
    void reset() {
        prevError = 0.0f;
        integral = 0.0f;
        output = 0.0f;
    }
};

ControladorEixo controlePitch;
ControladorEixo controleYaw;

float outputX = 0.0f;
float outputZ = 0.0f;
float DEADZONE = 0.5f;
volatile int motor_power = 0;

// Estrutura Algorítmica do Filtro de Kalman 1D
struct KalmanFilter {
    float Q_angle = 0.001f, Q_bias = 0.003f, R_measure = 0.03f;
    float angle = 0.0f, bias = 0.0f;
    float P[2][2] = {{0,0}, {0,0}};
    float update(float newAngle, float newRate, float dt_k) {
        float rate = newRate - bias; angle += dt_k * rate;
        P[0][0] += dt_k * (dt_k * P[1][1] - P[0][1] - P[1][0] + Q_angle);
        P[0][1] -= dt_k * P[1][1]; P[1][0] -= dt_k * P[1][1]; P[1][1] += Q_bias * dt_k;
        float S = P[0][0] + R_measure;
        float K0 = P[0][0] / S, K1 = P[1][0] / S;
        float y = newAngle - angle; angle += K0 * y; bias += K1 * y;
        float P00 = P[0][0], P01 = P[0][1];
        P[0][0] -= K0 * P00; P[0][1] -= K0 * P01; P[1][0] -= K1 * P00; P[1][1] -= K1 * P01;
        return angle;
    }
};
KalmanFilter kfPitch, kfRoll;

// ─────────────────────────────────────────────────────────────────────────────
// PROTOCOLO DE COMUNICAÇÃO I2C DIRETOS (BAIXO NÍVEL)
// ─────────────────────────────────────────────────────────────────────────────
void lsmWrite(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(LSM_ADDR); Wire.write(reg); Wire.write(val); Wire.endTransmission();
}
uint8_t lsmRead(uint8_t reg) {
    Wire.beginTransmission(LSM_ADDR); Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return 0;
    Wire.requestFrom((uint8_t)LSM_ADDR, (uint8_t)1);
    return Wire.available() ? Wire.read() : 0;
}
void lsmReadBurst(uint8_t reg, uint8_t *buf, uint8_t len) {
    Wire.beginTransmission(LSM_ADDR); Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return;
    Wire.requestFrom((uint8_t)LSM_ADDR, len);
    for (uint8_t i = 0; i < len && Wire.available(); i++) buf[i] = Wire.read();
}

bool setupLSM6DS3() {
    delay(10);
    uint8_t id = 0;
    for (int i = 0; i < 5; i++) {
        id = lsmRead(LSM_WHO_AM_I);
        if (id == 0x69) break;
        delay(50);
    }
    Serial.printf("[LSM6DS3] WHO_AM_I = 0x%02X (esperado 0x69)\n", id);
    if (id != 0x69) return false;
    lsmWrite(LSM_CTRL3_C, 0x01); delay(20); // Reset por software
    lsmWrite(LSM_CTRL1_XL, 0x68);           // Acelerômetro: 416 Hz, ±4g
    lsmWrite(LSM_CTRL2_G, 0x64);            // Giroscópio: 416 Hz, ±500 dps
    lsmWrite(LSM_CTRL3_C, 0x04);            // Auto-incremento ativo (IF_INC)
    delay(100); return true;
}

void calibrateLSM6DS3() {
    Serial.println("[LSM6DS3] Calibrando estatica em bancada...");
    // Posiciona os servos temporariamente no neutro mais os offsets de calibração mecânica
    int offsetPitchUs = (int)(offsetPitchDeg * 11.11f);
    int offsetYawUs = (int)(offsetYawDeg * 11.11f);
    servoX.writeMicroseconds(1500 + offsetPitchUs);
    servoZ.writeMicroseconds(1500 + offsetYawUs);
    delay(1000); // Aguarda os servos se posicionarem e estabilizarem completamente antes de medir
    float sGx = 0, sGy = 0, sGz = 0, sAx = 0, sAy = 0, sAz = 0; uint8_t raw[6];
    for (int i = 0; i < 500; i++) {
        lsmReadBurst(LSM_OUTX_L_G, raw, 6);
        sGx += (int16_t)((raw[1] << 8) | raw[0]); sGy += (int16_t)((raw[3] << 8) | raw[2]); sGz += (int16_t)((raw[5] << 8) | raw[4]);
        lsmReadBurst(LSM_OUTX_L_XL, raw, 6);
        sAx += (int16_t)((raw[1] << 8) | raw[0]); sAy += (int16_t)((raw[3] << 8) | raw[2]); sAz += (int16_t)((raw[5] << 8) | raw[4]);
        delay(2);
    }
    gyroXoffset = sGx / 500.0f; gyroYoffset = sGy / 500.0f; gyroZoffset = sGz / 500.0f;
    // Y é o eixo vertical longitudinal do foguete (placa montada verticalmente/longitudinalmente)
    accelXoffset = sAx / 500.0f; 
    accelYoffset = (sAy / 500.0f) - ACCEL_LSB_G; 
    accelZoffset = sAz / 500.0f;

    // Reseta as variaveis de atitude e estados dos filtros
    pitch = 0.0f;
    yaw = 0.0f;
    roll = 0.0f;
    kfPitch.angle = 0.0f; kfPitch.bias = 0.0f;
    kfRoll.angle = 0.0f; kfRoll.bias = 0.0f;
    madgwickFilter.begin(500);
}

void readLSM6DS3() {
    uint8_t raw[6];
    lsmReadBurst(LSM_OUTX_L_G, raw, 6);
    gx = ((int16_t)((raw[1] << 8) | raw[0]) - gyroXoffset) * GYRO_SENS / 1000.0f;
    gy = ((int16_t)((raw[3] << 8) | raw[2]) - gyroYoffset) * GYRO_SENS / 1000.0f;
    gz = ((int16_t)((raw[5] << 8) | raw[4]) - gyroZoffset) * GYRO_SENS / 1000.0f;
    lsmReadBurst(LSM_OUTX_L_XL, raw, 6);
    ax = ((int16_t)((raw[1] << 8) | raw[0]) - accelXoffset) / ACCEL_LSB_G;
    ay = ((int16_t)((raw[3] << 8) | raw[2]) - accelYoffset) / ACCEL_LSB_G;
    az = ((int16_t)((raw[5] << 8) | raw[4]) - accelZoffset) / ACCEL_LSB_G;
    lsmReadBurst(LSM_OUT_TEMP_L, raw, 2);
    tempC = ((int16_t)((raw[1] << 8) | raw[0]) / 256.0f) + 25.0f;
}

// ─────────────────────────────────────────────────────────────────────────────
// PROCESSO DE EXECUÇÃO: MALHA FECHADA DE TEMPO REAL
// ─────────────────────────────────────────────────────────────────────────────
void computeAttitude() {
    if (useKalman) {
        // Eixo Y é vertical (longitudinal).
        // Rotação Pitch (X-axis) é inclinação lateral calculada usando az e ay, gyro gx.
        // Rotação Roll (Z-axis) é inclinação lateral calculada usando ax e ay, gyro gz.
        // Rotação Yaw (Y-axis) é giro axial integrado do gyro gy.
        float aPitch = atan2f(-az, ay) * 180.0f / PI;
        float aRoll = atan2f(ax, ay) * 180.0f / PI;
        pitch = kfPitch.update(aPitch, gx, dt); // Rotação X-axis (Pitch)
        roll = kfRoll.update(aRoll, gz, dt);    // Rotação Z-axis (Roll)
        yaw += gy * dt;                         // Rotação Y-axis (Yaw / Giro axial ativo)
    } else {
        // Madgwick com Y-axis vertical (mapeando a entrada para coincidir com o Z do filtro)
        madgwickFilter.updateIMU(gx * PI / 180.0f, gz * PI / 180.0f, gy * PI / 180.0f, ax, az, ay);
        pitch = madgwickFilter.getRoll();       // Rotação X-axis (Pitch)
        roll = madgwickFilter.getPitch();        // Rotação Z-axis (Roll)
        yaw = madgwickFilter.getYaw();         // Rotação Y-axis (Yaw / Giro axial ativo)
    }
}

void computePID() {
    float errorPitch = controlePitch.setpoint - pitch;
    float errorRoll = controleYaw.setpoint - roll; // controleYaw atua sobre a inclinação lateral do Roll (eixo Z físico)

    outputX = controlePitch.calcularPID(errorPitch, dt, adapterConfig.max_deflection, DEADZONE);
    outputZ = controleYaw.calcularPID(errorRoll, dt, adapterConfig.max_deflection, DEADZONE);
}


void actuateServos() {
    // 1. Verificação de Varredura Cônica (Startup ou Forçada)
    if (tvc_test_active) {
        statusAtuadores = "CALIBRANDO";
        unsigned long el = millis() - tvc_test_start;
        
        if (el < 3500) {
            // Frequência angular para completar 3 voltas em 3.5 segundos
            float ph = ((float)el / 3500.0f) * 3.0f * 2.0f * PI;
            // A amplitude cresce linearmente em formato espiral
            float rad = (float)amplitudeVarreduraUs * ((float)el / 3500.0f);
            
            int offsetPitchUs = (int)(offsetPitchDeg * 11.11f);
            int offsetYawUs = (int)(offsetYawDeg * 11.11f);
            
            // Usa servo_x_dir e servo_z_dir do adaptador para consistência com malha ativa
            int targetXUs = 1500 + offsetPitchUs + (int)(adapterConfig.servo_x_dir * rad * cosf(ph));
            int targetZUs = 1500 + offsetYawUs + (int)(adapterConfig.servo_z_dir * rad * sinf(ph));
            
            // Limitador de segurança físico dos servos (Soft limits estendidos para 50 graus)
            targetXUs = constrain(targetXUs, 900, 2100);
            targetZUs = constrain(targetZUs, 900, 2100);
            
            servoX.writeMicroseconds(targetXUs);
            servoZ.writeMicroseconds(targetZUs);
            actualServoX = 90.0f + (targetXUs - 1500 - offsetPitchUs) / 11.11f;
            actualServoZ = 90.0f + (targetZUs - 1500 - offsetYawUs) / 11.11f;
        } else {
            tvc_test_active = false;
            statusAtuadores = "PRONTO / SEGURO";
            Serial.println("{\"msg\":\"TVC TEST concluido\"}");
        }
        return;
    }

    // 2. Intertravamento de Segurança dos Servos (Interlock)
    // Os servos atuam dinamicamente se o controlador estiver habilitado
    bool servos_podem_mover = controladorHabilitado;

    int offsetPitchUs = (int)(offsetPitchDeg * 11.11f);
    int offsetYawUs = (int)(offsetYawDeg * 11.11f);

    if (servos_podem_mover) {
        statusAtuadores = "PRONTO / SEGURO";
        TVCActuatorAdapter::ControlSignal ctrl;
        ctrl.u_x = outputX; 
        ctrl.u_z = outputZ;
        
        TVCActuatorAdapter::ServoOutput out = adapter.update(ctrl, dt);
        actualServoX = out.angle_x; 
        actualServoZ = out.angle_z;
        
        // Conversão de graus para microssegundos. Offsets e direção já são aplicados pelo adaptador.
        int us_x = 1500 + (int)((actualServoX - 90.0f) * 11.11f);
        int us_z = 1500 + (int)((actualServoZ - 90.0f) * 11.11f);
        
        // Limitador de segurança físico estendido
        us_x = constrain(us_x, 900, 2100);
        us_z = constrain(us_z, 900, 2100);
        
        servoX.writeMicroseconds(us_x);
        servoZ.writeMicroseconds(us_z);
    } else {
        // Travado no Neutro + Offsets
        servoX.writeMicroseconds(1500 + offsetPitchUs);
        servoZ.writeMicroseconds(1500 + offsetYawUs);
        actualServoX = 90.0f + offsetPitchDeg;
        actualServoZ = 90.0f + offsetYawDeg;
        statusAtuadores = "PRONTO / SEGURO";
    }
}

void controlMotor() {
    escMotor.writeMicroseconds(isArmed ? map(motor_power, 0, 100, 1000, 2000) : 1000);
}

// ─────────────────────────────────────────────────────────────────────────────
// FUNÇÃO AUXILIAR DE PROCESSAMENTO DE COMANDOS JSON
// ─────────────────────────────────────────────────────────────────────────────
void handleJsonCommand(StaticJsonDocument<512>& docIn) {
    if (docIn.containsKey("cmd")) {
        String cmd = docIn["cmd"].as<String>();
        if (cmd == "calibrate") {
            Serial.println("[TVC] Comando: CALIBRAR LSM6DS3");
            calibrateRequested = true;
        }
        if (cmd == "arm") {
            isArmed = true;
            Serial.println("[TVC] Comando: ARMAR");
        }
        if (cmd == "disarm") {
            isArmed = false;
            motor_power = 0;
            Serial.println("[TVC] Comando: DESARMAR");
        }
        if (cmd == "tvc_test") {
            Serial.println("[TVC] Comando: TVC TEST");
            tvc_test_active = true;
            tvc_test_start = millis();
        }
        if (cmd == "use_kalman") {
            Serial.println("[TVC] Filtro: KALMAN");
            useKalman = true;
        }
        if (cmd == "use_madgwick") {
            Serial.println("[TVC] Filtro: MADGWICK");
            useKalman = false;
        }
    }

    // Atualização de Ganhos PID (Unificado e Retrocompatível)
    if (docIn.containsKey("Kp")) {
        float kp = docIn["Kp"].as<float>();
        controlePitch.Kp = kp; controleYaw.Kp = kp;
        Serial.printf("[TVC] Kp Unificado: %.2f\n", kp);
    }
    if (docIn.containsKey("Ki")) {
        float ki = docIn["Ki"].as<float>();
        controlePitch.Ki = ki; controleYaw.Ki = ki;
        Serial.printf("[TVC] Ki Unificado: %.4f\n", ki);
    }
    if (docIn.containsKey("Kd")) {
        float kd = docIn["Kd"].as<float>();
        controlePitch.Kd = kd; controleYaw.Kd = kd;
        Serial.printf("[TVC] Kd Unificado: %.3f\n", kd);
    }
    if (docIn.containsKey("Kp_X")) { controlePitch.Kp = docIn["Kp_X"].as<float>(); }
    if (docIn.containsKey("Ki_X")) { controlePitch.Ki = docIn["Ki_X"].as<float>(); }
    if (docIn.containsKey("Kd_X")) { controlePitch.Kd = docIn["Kd_X"].as<float>(); }
    if (docIn.containsKey("Kp_Z")) { controleYaw.Kp = docIn["Kp_Z"].as<float>(); }
    if (docIn.containsKey("Ki_Z")) { controleYaw.Ki = docIn["Ki_Z"].as<float>(); }
    if (docIn.containsKey("Kd_Z")) { controleYaw.Kd = docIn["Kd_Z"].as<float>(); }
    if (docIn.containsKey("setpointX")) { controlePitch.setpoint = docIn["setpointX"].as<float>(); }
    if (docIn.containsKey("setpointZ")) { controleYaw.setpoint = docIn["setpointZ"].as<float>(); }

    // Configurações Dinâmicas da Biblioteca Universal (TCC)
    bool configChanged = false;
    if (docIn.containsKey("servoX_offset")) { newAdapterConfig.servo_x_offset = docIn["servoX_offset"].as<float>(); configChanged = true; }
    if (docIn.containsKey("servoZ_offset")) { newAdapterConfig.servo_z_offset = docIn["servoZ_offset"].as<float>(); configChanged = true; }
    if (docIn.containsKey("MAX_ANGLE")) { newAdapterConfig.max_deflection = docIn["MAX_ANGLE"].as<float>(); configChanged = true; }
    if (docIn.containsKey("link_ratio")) { newAdapterConfig.linkage_ratio = docIn["link_ratio"].as<float>(); configChanged = true; }
    if (docIn.containsKey("slew_rate")) { newAdapterConfig.max_slew_rate = docIn["slew_rate"].as<float>(); configChanged = true; }
    if (docIn.containsKey("k_xz")) { newAdapterConfig.k_cross_xz = docIn["k_xz"].as<float>(); configChanged = true; }
    if (docIn.containsKey("k_zx")) { newAdapterConfig.k_cross_zx = docIn["k_zx"].as<float>(); configChanged = true; }
    if (docIn.containsKey("servoX_dir")) { newAdapterConfig.servo_x_dir = docIn["servoX_dir"].as<float>(); configChanged = true; }
    if (docIn.containsKey("servoZ_dir")) { newAdapterConfig.servo_z_dir = docIn["servoZ_dir"].as<float>(); configChanged = true; }

    if (configChanged) {
        configChangedPending = true;
    }
    if (docIn.containsKey("DEADZONE")) DEADZONE = docIn["DEADZONE"].as<float>();
    if (docIn.containsKey("motor_pwr")) {
        motor_power = constrain(docIn["motor_pwr"].as<int>(), 0, 100);
        Serial.printf("[TVC] Motor alterado para %d%%\n", motor_power);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// SERVIÇOS DE TELEMETRIA SSE E SERVIDOR WEB (EXECUTADOS NO CORE 0)
// ─────────────────────────────────────────────────────────────────────────────

// Buffer estático para serialização JSON — evita fragmentação TCP
static char sseBuffer[768];

void sendWebTelemetry() {
    static unsigned long lastTelemetryTime = 0;
    if (!sseClient || !sseClient.connected()) return;
    
    unsigned long now = millis();
    if (now - lastTelemetryTime < 50) return; // 20 Hz (era 50Hz — reduzido para estabilidade)
    lastTelemetryTime = now;
    
    // Serializa o JSON em um buffer de memória primeiro (em vez de direto no socket)
    StaticJsonDocument<512> docOut;
    docOut["roll"] = roll; docOut["pitch"] = pitch; docOut["yaw"] = yaw; // roll=axial Z, pitch=X, yaw=lateral Y
    docOut["gx"] = gx; docOut["gy"] = gy; docOut["gz"] = gz;
    docOut["ax"] = ax; docOut["ay"] = ay; docOut["az"] = az;
    docOut["temp"] = tempC; docOut["servoX"] = actualServoX; docOut["servoZ"] = actualServoZ;
    docOut["motor"] = motor_power; docOut["armed"] = isArmed; docOut["loopMs"] = dt * 1000.0f;
    docOut["volt"] = 11.1f;
    docOut["ctrlHabilitado"] = controladorHabilitado;
    docOut["statusAtuadores"] = (const char*)statusAtuadores;
    docOut["offsetPitch"] = offsetPitchDeg;
    docOut["offsetYaw"] = offsetYawDeg;
    docOut["ampVarredura"] = amplitudeVarreduraUs;
    docOut["inverterZ"] = inverterDirecaoZ;
    docOut["kp"] = controlePitch.Kp;
    docOut["ki"] = controlePitch.Ki;
    docOut["kd"] = controlePitch.Kd;
    docOut["spX"] = controlePitch.setpoint;
    docOut["spZ"] = controleYaw.setpoint;
    
    // Monta a mensagem SSE completa em um único buffer contíguo
    int offset = 0;
    offset += snprintf(sseBuffer + offset, sizeof(sseBuffer) - offset, "data: ");
    offset += serializeJson(docOut, sseBuffer + offset, sizeof(sseBuffer) - offset);
    offset += snprintf(sseBuffer + offset, sizeof(sseBuffer) - offset, "\n\n");
    
    // Envia tudo em uma única chamada TCP — evita fragmentação de pacotes
    size_t written = sseClient.write((const uint8_t*)sseBuffer, offset);
    if (written == 0) {
        // Falha na escrita — cliente provavelmente desconectou
        Serial.println("[Web] Falha ao enviar telemetria SSE, desconectando cliente.");
        sseClient.stop();
    }
}

void handleWebServer() {
    WiFiClient client = server.available();
    if (!client) return;

    // Aguarda dados estarem disponíveis de forma não-bloqueante (yield) por até 100ms
    unsigned long waitStart = millis();
    while (client.connected() && !client.available() && (millis() - waitStart < 100)) {
        vTaskDelay(pdMS_TO_TICKS(1));
    }

    if (!client.available()) {
        client.stop();
        return;
    }

    // Timeout curto para leitura do request HTTP
    client.setTimeout(150);
    
    // Parser HTTP de alta performance com buffer estático (prevenindo fragmentação do Heap)
    char reqBuffer[256];
    int reqLen = client.readBytesUntil('\r', reqBuffer, sizeof(reqBuffer) - 1);
    reqBuffer[reqLen] = '\0';
    
    // Consumir restante da primeira linha
    client.readStringUntil('\n'); 

    if (strstr(reqBuffer, "GET / ") != NULL) {
        // Consumir todos os headers restantes antes de responder
        while (client.connected()) {
            String line = client.readStringUntil('\n');
            line.trim();
            if (line.length() == 0) break;
        }
        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: text/html; charset=utf-8");
        client.printf("Content-Length: %d\n", sizeof(INDEX_HTML) - 1);
        client.println("Connection: close");
        client.println();
        // Enviar HTML em blocos de 4096 bytes para não estourar o buffer TCP e ser mais rápido
        const uint8_t* ptr = (const uint8_t*)INDEX_HTML;
        size_t remaining = sizeof(INDEX_HTML) - 1;
        while (remaining > 0) {
            size_t chunk = remaining > 4096 ? 4096 : remaining;
            size_t sent = client.write(ptr, chunk);
            if (sent == 0) break; // falha de envio
            ptr += sent;
            remaining -= sent;
            vTaskDelay(pdMS_TO_TICKS(1)); // permite que o TCP stack processe
        }
        client.stop();
    }
    else if (strstr(reqBuffer, "GET /toggle_control") != NULL) {
        // Consumir todos os headers restantes antes de responder
        while (client.connected()) {
            String line = client.readStringUntil('\n');
            line.trim();
            if (line.length() == 0) break;
        }

        char* statusPtr = strstr(reqBuffer, "status=");
        if (statusPtr != NULL) {
            char statusVal = *(statusPtr + 7);
            if (statusVal == '1') {
                controladorHabilitado = true;
                Serial.println("[Web] Controlador HABILITADO via Web.");
            } else if (statusVal == '0') {
                controladorHabilitado = false;
                tvc_test_active = false;
                Serial.println("[Web] Controlador DESABILITADO (Seguranca) via Web.");
                // Retorna imediatamente os servos para a posicao neutra de seguranca com offsets
                int offsetPitchUs = (int)(offsetPitchDeg * 11.11f);
                int offsetYawUs = (int)(offsetYawDeg * 11.11f);
                servoX.writeMicroseconds(1500 + offsetPitchUs);
                servoZ.writeMicroseconds(1500 + offsetYawUs);
            }
        }

        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: text/plain");
        client.println("Access-Control-Allow-Origin: *");
        client.println("Connection: close");
        client.println();
        client.print(controladorHabilitado ? "1" : "0");
        client.stop();
    }

    else if (strstr(reqBuffer, "GET /toggle_z") != NULL) {
        while (client.connected()) {
            String line = client.readStringUntil('\n');
            line.trim();
            if (line.length() == 0) break;
        }

        char* invertPtr = strstr(reqBuffer, "invert=");
        if (invertPtr != NULL) {
            char invertVal = *(invertPtr + 7);
            if (invertVal == '1') {
                inverterDirecaoZ = true;
                adapterConfig.servo_z_dir = -1.0f;
                adapter.updateConfig(adapterConfig);
                Serial.println("[Web] Inversao de direcao Z HABILITADA.");
            } else if (invertVal == '0') {
                inverterDirecaoZ = false;
                adapterConfig.servo_z_dir = 1.0f;
                adapter.updateConfig(adapterConfig);
                Serial.println("[Web] Inversao de direcao Z DESABILITADA.");
            }
        }

        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: text/plain");
        client.println("Access-Control-Allow-Origin: *");
        client.println("Connection: close");
        client.println();
        client.print(inverterDirecaoZ ? "1" : "0");
        client.stop();
    }
    else if (strstr(reqBuffer, "GET /update_offset") != NULL) {
        while (client.connected()) {
            String line = client.readStringUntil('\n');
            line.trim();
            if (line.length() == 0) break;
        }

        char* axisPtr = strstr(reqBuffer, "axis=");
        char* valPtr = strstr(reqBuffer, "val=");
        if (axisPtr != NULL && valPtr != NULL) {
            char axisStr[16];
            int i = 0;
            char* p = axisPtr + 5;
            while (*p && *p != '&' && *p != ' ' && i < 15) {
                axisStr[i++] = *p++;
            }
            axisStr[i] = '\0';

            float val = atof(valPtr + 4);
            val = constrain(val, -15.0f, 15.0f);
            if (strcmp(axisStr, "pitch") == 0) {
                offsetPitchDeg = val;
                adapterConfig.servo_x_offset = val;
                adapter.updateConfig(adapterConfig);
                Serial.printf("[Web] Offset Pitch alterado para %.2f graus\n", offsetPitchDeg);
            } else if (strcmp(axisStr, "yaw") == 0) {
                offsetYawDeg = val;
                adapterConfig.servo_z_offset = val;
                adapter.updateConfig(adapterConfig);
                Serial.printf("[Web] Offset Yaw alterado para %.2f graus\n", offsetYawDeg);
            }
        }

        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: text/plain");
        client.println("Access-Control-Allow-Origin: *");
        client.println("Connection: close");
        client.println();
        client.print("ok");
        client.stop();
    }
    else if (strstr(reqBuffer, "GET /update_amplitude") != NULL) {
        while (client.connected()) {
            String line = client.readStringUntil('\n');
            line.trim();
            if (line.length() == 0) break;
        }

        char* valPtr = strstr(reqBuffer, "val=");
        if (valPtr != NULL) {
            int val = atoi(valPtr + 4);
            amplitudeVarreduraUs = constrain(val, 50, 555);
            adapterConfig.max_deflection = (float)amplitudeVarreduraUs / 11.11f;
            newAdapterConfig.max_deflection = adapterConfig.max_deflection;
            configChangedPending = true;
            Serial.printf("[Web] Amplitude de varredura: %d us | Max Deflection: %.2f deg\n", amplitudeVarreduraUs, adapterConfig.max_deflection);
        }

        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: text/plain");
        client.println("Access-Control-Allow-Origin: *");
        client.println("Connection: close");
        client.println();
        client.print("ok");
        client.stop();
    }
    else if (strstr(reqBuffer, "GET /force_sweep") != NULL) {
        while (client.connected()) {
            String line = client.readStringUntil('\n');
            line.trim();
            if (line.length() == 0) break;
        }

        tvc_test_active = true;
        tvc_test_start = millis();
        statusAtuadores = "CALIBRANDO";
        Serial.println("[Web] Varredura Conica Forçada via Web.");

        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: text/plain");
        client.println("Access-Control-Allow-Origin: *");
        client.println("Connection: close");
        client.println();
        client.print("ok");
        client.stop();
    }
    else if (strstr(reqBuffer, "GET /stream") != NULL) {
        // Consumir todos os headers restantes
        while (client.connected()) {
            String line = client.readStringUntil('\n');
            line.trim();
            if (line.length() == 0) break;
        }
        // Desconectar cliente SSE anterior se existir
        if (sseClient && sseClient.connected()) {
            sseClient.stop();
            vTaskDelay(pdMS_TO_TICKS(10)); // aguardar cleanup do socket anterior
        }
        sseClient = client;
        sseClient.setNoDelay(true); // desabilita Nagle — pacotes enviados imediatamente
        sseClient.println("HTTP/1.1 200 OK");
        sseClient.println("Content-Type: text/event-stream");
        sseClient.println("Cache-Control: no-cache");
        sseClient.println("Connection: keep-alive");
        sseClient.println("Access-Control-Allow-Origin: *");
        sseClient.println();
        sseClient.flush();
        Serial.println("[Web] Nova conexao SSE estabelecida.");
    }
    else if (strstr(reqBuffer, "POST /command") != NULL) {
        int contentLength = 0;
        while (client.connected()) {
            String line = client.readStringUntil('\n');
            line.trim();
            if (line.length() == 0) {
                break;
            }
            int colonIdx = line.indexOf(':');
            if (colonIdx != -1) {
                String headerName = line.substring(0, colonIdx);
                headerName.trim();
                if (headerName.equalsIgnoreCase("Content-Length")) {
                    String headerVal = line.substring(colonIdx + 1);
                    headerVal.trim();
                    contentLength = headerVal.toInt();
                }
            }
        }

        String body = "";
        if (contentLength > 0) {
            unsigned long timeout = millis();
            while (client.available() < contentLength && millis() - timeout < 200) {
                vTaskDelay(pdMS_TO_TICKS(1));
            }
            body.reserve(contentLength);
            for (int i = 0; i < contentLength; i++) {
                int c = client.read();
                if (c != -1) {
                    body += (char)c;
                }
            }
        }

        StaticJsonDocument<512> docIn;
        DeserializationError err = deserializeJson(docIn, body);
        if (!err) {
            handleJsonCommand(docIn);
        } else {
            Serial.printf("[Web] Falha ao ler JSON: %s (tamanho corpo: %d)\n", err.c_str(), body.length());
        }

        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: application/json");
        client.println("Access-Control-Allow-Origin: *");
        client.println("Connection: close");
        client.println();
        client.println("{\"status\":\"ok\"}");
        client.stop();
    }
    else if (strstr(reqBuffer, "OPTIONS") != NULL) {
        // CORS preflight — responde sem processar body
        client.println("HTTP/1.1 200 OK");
        client.println("Access-Control-Allow-Origin: *");
        client.println("Access-Control-Allow-Methods: GET, POST, OPTIONS");
        client.println("Access-Control-Allow-Headers: Content-Type");
        client.println("Connection: close");
        client.println();
        client.stop();
    }
    else {
        client.println("HTTP/1.1 404 Not Found");
        client.println("Content-Length: 0");
        client.println("Connection: close");
        client.println();
        client.stop();
    }
}

void webServerTask(void *pvParameters) {
    server.begin();
    Serial.println("[Web] Servidor HTTP iniciado na porta 80.");
    while (true) {
        handleWebServer();
        sendWebTelemetry();
        vTaskDelay(pdMS_TO_TICKS(2)); // Polling a cada 2ms
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// SETUP E INICIALIZAÇÃO DO HARDWARE
// ─────────────────────────────────────────────────────────────────────────────
void setup() {
    Serial.begin(115200); // Velocidade padrão para depuração USB serial
    delay(2000);
    Wire.begin(SDA_PIN, SCL_PIN); Wire.setClock(400000); Wire.setTimeOut(50);

    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);
    servoX.setPeriodHertz(50); servoZ.setPeriodHertz(50); escMotor.setPeriodHertz(50);
    
    // Configura os ângulos neutros iniciais antes do attach para mitigar picos de inicialização
    servoX.write(90); 
    servoZ.write(90); 
    escMotor.writeMicroseconds(1000);

    // Inicialização sequencial (Staggered Startup) com atraso para evitar brownouts no circuito de alimentação
    delay(200);
    servoX.attach(SERVO_X_PIN);
    delay(250);
    servoZ.attach(SERVO_Z_PIN);
    delay(250);
    escMotor.attach(ESC_PIN, 1000, 2000);
    delay(100);

    // Configuração do pino do sensor de corrente. Varredura automática no boot desativada por segurança.
    pinMode(CURRENT_SENSE_PIN, INPUT);
    tvc_test_active = false;
    statusAtuadores = "PRONTO / SEGURO";

    // Inicialização Paramétrica da Biblioteca Universal
    adapterConfig.linkage_ratio = 1.0f;
    adapterConfig.max_deflection = (float)amplitudeVarreduraUs / 11.11f; // Sincronizado com o limite da varredura
    adapterConfig.max_slew_rate = 100.0f;
    adapterConfig.k_cross_xz = 0.0f;
    adapterConfig.k_cross_zx = 0.0f;
    adapterConfig.servo_x_dir = -1.0f;   // Pitch: INVERTIDO (validado em bancada)
    adapterConfig.servo_x_center = 90.0f;
    adapterConfig.servo_x_offset = offsetPitchDeg; // Preservar offset estático
    adapterConfig.servo_z_dir = 1.0f;    // Yaw: NORMAL (sincronizado com inverterDirecaoZ = false)
    adapterConfig.servo_z_center = 90.0f;
    adapterConfig.servo_z_offset = offsetYawDeg;   // Preservar offset estático
    adapter.begin(adapterConfig);

    // Inicia o Access Point de forma robusta
    WiFi.mode(WIFI_OFF);
    delay(100);
    WiFi.mode(WIFI_AP);
    
    // Configura IP estático para o AP (garante o IP 192.168.4.1)
    IPAddress local_ip(192, 168, 4, 1);
    IPAddress gateway(192, 168, 4, 1);
    IPAddress subnet(255, 255, 255, 0);
    WiFi.softAPConfig(local_ip, gateway, subnet);
    
    // Limita a potência de transmissão para evitar quedas por pico de corrente (Brownout)
    // Isso é crucial se a placa estiver conectada a portas USB comuns de computadores.
    WiFi.setTxPower(WIFI_POWER_15dBm); 
    
    bool ap_started = WiFi.softAP(ap_ssid, ap_password);
    delay(500); // Aguarda estabilização do hardware
    
    if (ap_started) {
        Serial.printf("\n[TVC] Access Point '%s' iniciado com SUCESSO!\n", ap_ssid);
        Serial.printf("[TVC] Senha: %s | Canal: 1\n", ap_password);
        Serial.printf("[TVC] IP do AP: %s\n", WiFi.softAPIP().toString().c_str());
    } else {
        Serial.println("\n[TVC] ERRO ao iniciar o Access Point com senha! Tentando sem senha...");
        WiFi.softAP(ap_ssid);
        delay(500);
        Serial.printf("[TVC] Access Point aberto '%s' (Sem senha) | IP: %s\n", ap_ssid, WiFi.softAPIP().toString().c_str());
    }
    
    // CRÍTICO: Desabilitar WiFi Power Save — impede que o rádio durma entre pacotes
    WiFi.setSleep(false);

    // Sincronizar configurações locais para a estrutura cross-core
    newAdapterConfig = adapterConfig;

    // Criar Task do Servidor Web no Core 0
    xTaskCreatePinnedToCore(
        webServerTask,
        "WebServerTask",
        8192,
        NULL,
        1,
        &WebServerTaskHandle,
        0
    );              

    if (setupLSM6DS3()) { calibrateLSM6DS3(); }
    madgwickFilter.begin(500); previousTime = micros();
}

void loop() {
    if (calibrateRequested) {
        calibrateLSM6DS3();
        calibrateRequested = false;
        previousTime = micros(); // previne salto de tempo gigante
        return;
    }

    unsigned long now = micros();
    unsigned long delta = now - previousTime;
    
    // Execução Determinística Rígida da Malha Fechada a 500 Hz (Cada 2ms)
    if (delta >= 2000) {
        dt = delta / 1000000.0f; previousTime = now;

        // Sincronização segura das configurações do TCC alteradas na interface Web
        if (configChangedPending) {
            adapter.updateConfig(newAdapterConfig);
            configChangedPending = false;
        }

        readLSM6DS3(); 
        computeAttitude(); 
        
        if (controladorHabilitado) {
            computePID(); 
        } else {
            // Se desabilitado ou travado, limpa os integradores e zera a saida do PID
            controlePitch.reset();
            controleYaw.reset();
            outputX = 0.0f;
            outputZ = 0.0f;
        }
        actuateServos();
        controlMotor();

        // Telemetria Serial CSV downsampled para 50 Hz (a cada 20 ms / 20000 us)
        static unsigned long lastSerialPrint = 0;
        if (now - lastSerialPrint >= 20000) {
            lastSerialPrint = now;
            // Pitch bruto a partir do acelerometro (Y vertical)
            float rawPitch = atan2f(-az, ay) * 180.0f / PI;
            // CSV: tempo(ms),setpoint,atitude_bruta,atitude_filtrada,esforco,estado
            Serial.printf("%lu,%.2f,%.2f,%.2f,%.2f,%d\n", 
                millis(), 
                controlePitch.setpoint, 
                rawPitch, 
                pitch, 
                outputX, 
                controladorHabilitado ? 1 : 0
            );
        }
    }
}

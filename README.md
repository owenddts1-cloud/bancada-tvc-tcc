# Bancada física de ensaios para controle de atitude por vetorização de empuxo em foguetes

![ESP32](https://img.shields.io/badge/ESP32-Arduino-00979D?logo=espressif&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-libTVCAdapt.h-00599C?logo=cplusplus&logoColor=white)
![Python](https://img.shields.io/badge/Python-esta%C3%A7%C3%A3o%20de%20solo-3776AB?logo=python&logoColor=white)
![Testes](https://img.shields.io/badge/testes%20da%20biblioteca-15%2F15-2ea44f)

Materiais complementares do Trabalho de Conclusão de Curso de **Guilherme Lanucci Oliveira Silva**,
Engenharia de Controle e Automação, **IFMG Campus Ibirité** (2026), orientado pelo
**Prof. Me. Carlos Dias da Silva Júnior**.

Este repositório reúne o firmware, a biblioteca `libTVCAdapt.h`, a estação de solo, o painel web,
os relatórios dos ensaios e os testes da biblioteca, com as versões usadas no trabalho.

<p align="center">
  <img src="docs/img/bancada_laboratorio.jpg" width="820" alt="Bancada de ensaios com o foguete preso ao suporte e o painel de telemetria nos monitores">
</p>

---

## Sumário

1. [O que é a bancada](#o-que-é-a-bancada)
2. [Fotos do sistema](#fotos-do-sistema)
3. [Arquitetura](#arquitetura)
4. [A biblioteca libTVCAdapt.h e os seis estágios](#a-biblioteca-libtvcadapth-e-os-seis-estágios)
5. [Firmware do ESP32](#firmware-do-esp32)
6. [Painel web e estação de solo](#painel-web-e-estação-de-solo)
7. [Convenção de eixos](#convenção-de-eixos)
8. [Ensaios](#ensaios)
9. [Testes da biblioteca](#testes-da-biblioteca)
10. [Como usar](#como-usar)
11. [Estrutura do repositório](#estrutura-do-repositório)
12. [Limitações conhecidas](#limitações-conhecidas)
13. [Como citar](#como-citar)

---

## O que é a bancada

É uma **bancada física** para ensaiar o controle de atitude de um foguete de pequeno porte com
**vetorização de empuxo** (TVC, *Thrust Vector Control*). O foguete fica preso a um suporte articulado
fixado na mesa, que impede a translação e o giro em torno do próprio eixo e deixa livres as duas
inclinações (*pitch* e *roll*). Um motor *brushless* com hélice, montado num **gimbal cardã de dois eixos**
na traseira, gera o empuxo, e dois servomotores inclinam esse empuxo para corrigir a atitude.

O controlador roda no ESP32 e atua sobre o foguete real. Nenhuma parte da dinâmica é simulada; por isso
o trabalho trata o sistema como **bancada física de ensaios**, e não como simulação *Hardware-in-the-Loop*.

O trabalho tem três entregas:

| Entrega | O que faz |
|---|---|
| **Firmware do ESP32** | Lê a IMU LSM6DS3, estima a atitude com filtro de Kalman, roda um PID por eixo a 500 Hz (nominal) e comanda os servos e o ESC. |
| **Estação de solo e painel web** | Ajusta ganhos e parâmetros em execução, sem recompilar, e registra a telemetria em relatórios. |
| **Biblioteca `libTVCAdapt.h`** | Converte o ângulo pedido pelo controlador no comando de cada servo, em seis estágios. O controlador não precisa conhecer a geometria do mecanismo. |

---

## Fotos do sistema

| | |
|:---:|:---:|
| <img src="docs/img/bancada_vista_geral.jpg" width="330" alt="Foguete na bancada com o painel ao fundo"> | <img src="docs/img/painel_no_celular.jpg" width="330" alt="Painel web aberto no celular durante a varredura de calibração"> |
| Foguete na bancada, com o painel de telemetria ao fundo | Painel web no celular, conectado ao Wi-Fi do ESP32 |
| <img src="docs/img/gimbal_cardan.jpg" width="300" alt="Gimbal cardã de dois eixos impresso em PETG"> | <img src="docs/img/avionica.jpg" width="420" alt="Aviônica integrada à seção de transição"> |
| Gimbal cardã de dois eixos, impresso em PETG | Aviônica (ESP32, IMU, conversor buck, ESC) integrada |
| <img src="docs/img/pecas_impressas.jpg" width="420" alt="Peças impressas em 3D"> | <img src="docs/img/avionica_cad.jpg" width="420" alt="Módulo de aviônica no Autodesk Inventor"> |
| Peças impressas: fuselagem em PLA, gimbal em PETG | Módulo de aviônica modelado no Autodesk Inventor |

<details>
<summary><b>Prancha técnica do foguete (clique para abrir)</b></summary>
<p align="center"><img src="docs/img/prancha_tecnica.png" width="900" alt="Prancha técnica do foguete"></p>
</details>

---

## Arquitetura

<p align="center">
  <img src="docs/img/malha_de_controle.png" width="900" alt="Malha de controle: erro, PID, libTVCAdapt, gimbal, fusão sensorial">
</p>

```mermaid
flowchart LR
    REF["Referência<br/>(0°)"] --> ERR(("erro"))
    ERR --> PID["PID por eixo<br/>zona morta + anti-windup"]
    PID -- "ângulo do bocal<br/>u_x, u_z (graus)" --> LIB["libTVCAdapt.h<br/>6 estágios"]
    LIB -- "ângulo do servo<br/>0° a 180°" --> PWM["Conversão para PWM<br/>(firmware)"]
    PWM --> SERVO["2 servos SG90<br/>+ gimbal cardã"]
    SERVO --> VEIC["Foguete real<br/>no suporte"]
    VEIC --> IMU["IMU LSM6DS3<br/>I2C 400 kHz"]
    IMU --> KF["Filtro de Kalman<br/>por eixo"]
    KF -- "atitude estimada" --> ERR
    GCS["Estação de solo /<br/>painel web"] -. "ganhos, trims,<br/>parâmetros" .-> PID
    GCS -. "parâmetros do<br/>mecanismo" .-> LIB
```

O ESP32 divide o trabalho entre os dois núcleos:

```mermaid
flowchart TB
    subgraph N1["Núcleo 1: malha de controle"]
        direction TB
        A["loop(): espera 2 ms (micros)"] --> B["aplica config pendente<br/>(configChangedPending)"]
        B --> C["lê IMU: 2 rajadas de 6 bytes"]
        C --> D["Kalman: pitch e roll"]
        D --> E["PID por eixo"]
        E --> F["libTVCAdapt.update()"]
        F --> G["writeMicroseconds()<br/>servos e ESC"]
        G --> A
    end
    subgraph N0["Núcleo 0: comunicação"]
        direction TB
        H["WebServerTask"] --> I["Wi-Fi AP 192.168.4.1"]
        I --> J["painel web (porta 80)"]
        I --> K["telemetria SSE a 20 Hz"]
        I --> L["comandos JSON"]
    end
    L -. "grava em newAdapterConfig<br/>e liga o sinalizador" .-> B
    D -. "atitude e comandos<br/>(variáveis volatile)" .-> K
```

---

## A biblioteca libTVCAdapt.h e os seis estágios

O controlador só calcula **quanto o bocal deve inclinar**, em graus. A biblioteca transforma isso no
**ângulo de cada servo**, levando em conta a geometria e os limites do mecanismo. Se o mecanismo mudar,
muda a configuração da biblioteca, e não o código do controlador.

```mermaid
flowchart TB
    IN["Entrada: u_x, u_z<br/>ângulo desejado do bocal (graus)"] --> S1
    S1["I. Desacoplamento de eixos<br/>u_x + K_xz·u_z ; u_z + K_zx·u_x"] --> S2
    S2["II. Saturação de deflexão<br/>limite de ±19°"] --> S3
    S3["III. Conversão trigonométrica<br/>θ_servo = asin(R · sin δ)"] --> S4
    S4["IV. Mapeamento<br/>centro 90° + polaridade + trim"] --> S5
    S5["V. Limitador de taxa (slew rate)<br/>máx. Speed · dt por ciclo"] --> S6
    S6["VI. Trava final de segurança<br/>0° a 180° e guarda o estado"] --> OUT
    OUT["Saída: ângulo de cada servo (0° a 180°)<br/>o PWM é gerado depois, no firmware"]
```

| Estágio | O que resolve | Exemplo |
|---|---|---|
| I. Desacoplamento | O movimento de um anel do gimbal interfere no outro | Com `K_xz = 0,1`, pedir 5° em X e 10° em Z resulta em 6° em X |
| II. Saturação | O gimbal tem curso limitado | Pedido de 30° vira 19° |
| III. Conversão trigonométrica | Braços de alavanca de tamanhos diferentes não são lineares | Com `R = 2` e 19°: 40,63° no servo, contra 38,00° da conta linear |
| IV. Mapeamento | Cada servo tem centro, sentido e ajuste fino próprios | Polaridade invertida: 10° vira 80° |
| V. Limitador de taxa | O servo não acompanha saltos bruscos | 300 °/s com ciclo de 2 ms: no máximo 0,6° por ciclo |
| VI. Trava final | Nunca mandar ângulo impossível ao servo | Qualquer saída fica entre 0° e 180° |

### Toda a geometria fica numa estrutura de configuração

```cpp
struct Config {
    float linkage_ratio  = 1.0f;   // Relação de braços de alavanca (L_gimbal / L_servo)
    float k_cross_xz     = 0.0f;   // Acoplamento cruzado: interferência de X sobre Z
    float k_cross_zx     = 0.0f;   // Acoplamento cruzado: interferência de Z sobre X
    float max_deflection = 19.0f;  // Limite físico de deflexão do bocal (graus)
    float max_slew_rate  = 100.0f; // Velocidade máxima do servo (graus/segundo)

    float servo_x_dir = 1.0f;      // +1 direto, -1 invertido
    float servo_x_center = 90.0f;  // Centro elétrico do servo (graus)
    float servo_x_offset = 0.0f;   // Trim mecânico (graus)
    // ... mesmos campos para o eixo Z
};
```

### O estágio III, que dá nome à biblioteca

```cpp
// Módulo III: relação cinemática trigonométrica do mecanismo de alavanca
float ratio_sin_x = _cfg.linkage_ratio * sinf(ux_corr * DEG_TO_RAD_VAL);
ratio_sin_x = _constrain(ratio_sin_x, -1.0f, 1.0f);   // evita estourar o domínio do arco-seno
float target_servo_x = asinf(ratio_sin_x) * RAD_TO_DEG_VAL;
```

### Usando a biblioteca

```cpp
#include "libTVCAdapt.h"

TVCActuatorAdapter adapter;

void setup() {
    TVCActuatorAdapter::Config cfg;
    cfg.max_slew_rate = 300.0f;    // tudo que é do mecanismo fica aqui
    adapter.begin(cfg);
}

void loop() {
    TVCActuatorAdapter::ControlSignal u{ saidaPID_X, saidaPID_Z };   // graus do bocal
    TVCActuatorAdapter::ServoOutput s = adapter.update(u, 0.002f);   // graus de cada servo
    // s.angle_x e s.angle_z vão para a conversão em PWM
}
```

A configuração também pode ser trocada **em execução**, sem reiniciar, com `adapter.updateConfig(novaCfg)`.

---

## Firmware do ESP32

| Item | Valor |
|---|---|
| Microcontrolador | ESP32 Dev Module (38 pinos) |
| IMU | LSM6DS3, I2C a 400 kHz (SDA 21, SCL 22), ±4 g e ±500 °/s, 416 Hz |
| Servos | 2× SG90, PWM a 50 Hz (pino 25 eixo X, pino 26 eixo Z) |
| Motor | A2212/13T 1000 kV com ESC de 30 A (pino 15) |
| Alimentação | LiPo 3S 11,1 V; conversor buck para ESP32 e servos |
| Malha de controle | 500 Hz nominal, no núcleo 1 |
| Telemetria | SSE a 20 Hz; serial CSV a 50 Hz para depuração |

### Malha a 500 Hz no núcleo 1

```cpp
unsigned long now = micros();
unsigned long delta = now - previousTime;

if (delta >= 2000) {                          // ciclo de 2 ms (500 Hz nominal)
    dt = delta / 1000000.0f; previousTime = now;

    if (configChangedPending) {               // parâmetros novos vindos do núcleo 0
        adapter.updateConfig(newAdapterConfig);
        configChangedPending = false;
    }

    readLSM6DS3();
    computeAttitude();                        // Kalman em pitch e roll
    if (controladorHabilitado) computePID();
    actuateServos();                          // libTVCAdapt + PWM
    controlMotor();
}
```

### Comunicação isolada no núcleo 0

```cpp
xTaskCreatePinnedToCore(
    webServerTask,          // servidor HTTP, SSE e comandos
    "WebServerTask",
    8192, NULL, 1,
    &WebServerTaskHandle,
    0                       // núcleo 0
);
```

### PID por eixo, com zona morta e anti-windup por decaimento

```cpp
float calcularPID(float erroAtual, float dt_val, float max_deflection, float deadzone) {
    if (fabsf(erroAtual) < deadzone) erroAtual = 0.0f;       // zona morta
    integral += erroAtual * dt_val;

    // anti-windup: o integrador decai se o erro é nulo ou se a saída está saturada no mesmo sentido
    if (erroAtual == 0.0f || (fabsf(output) >= max_deflection &&
        ((erroAtual > 0 && integral > 0) || (erroAtual < 0 && integral < 0)))) {
        integral *= 0.9f;
    }

    float derivativo = (erroAtual - prevError) / dt_val;
    output = Kp * erroAtual + Ki * integral + Kd * derivativo;
    if (isnan(output)) output = 0.0f;
    prevError = erroAtual;
    return output;
}
```

Ganhos padrão: `Kp = 1,2`, `Ki = 0,05`, `Kd = 0,05`, ajustáveis em execução.

---

## Painel web e estação de solo

<p align="center">
  <img src="docs/img/painel_web.png" width="820" alt="Painel web com horizontes artificiais, gráficos e visualização 3D">
</p>

O painel é servido pelo próprio ESP32. Basta conectar ao Wi-Fi da bancada e abrir `http://192.168.4.1`.
Ele mostra:

- os horizontes artificiais;
- os gráficos do giroscópio e do acelerômetro;
- uma visualização 3D do foguete;
- os controles de armar, intertravamento, trim e varredura de calibração.

| Serviço | Como funciona |
|---|---|
| Rede | ESP32 em modo *Access Point*, SSID `TVC_GCS_AP`, IP `192.168.4.1` |
| Telemetria | *Server-Sent Events* a 20 Hz, em JSON: atitude, giroscópio, acelerômetro, comandos dos servos, motor, estado |
| Comandos | Requisições HTTP (por exemplo `/toggle_control`, `/update_offset`) e JSON com `Kp`, `Ki`, `Kd`, `DEADZONE`, `MAX_ANGLE`, `slew_rate`, `link_ratio`, `k_xz`, `k_zx`, `servoX_offset`, `servoZ_offset` |
| Relatórios | A estação gera relatórios com configuração, estatísticas e curvas de cada sessão (pasta `relatorios_dos_ensaios`) |

---

## Convenção de eixos

A IMU é montada com o **eixo Y no eixo longitudinal** do foguete.

| Grandeza | Eixo da IMU | Nome no firmware | Na biblioteca | Controlado? |
|---|---|---|---|---|
| Inclinação 1 | X | `pitch` | eixo X (`u_x`) | Sim |
| Inclinação 2 | Z | `roll` | eixo Z (`u_z`, chamado *yaw* no código) | Sim |
| Giro axial | Y | `yaw` (integração do giroscópio) | não se aplica | Não (travado pelo suporte) |

---

## Ensaios

Foram quatro registros de telemetria, gravados pela estação de solo (versão 2.1.0-TCC) em 20 e 21/06/2026.

| Ensaio | Kp; Ki; Kd | Duração | Condição | Relatório |
|---|---|---|---|---|
| A | 3,0; 0,02; 0,40 | 5,6 s (112 amostras) | Foguete parado, durante a varredura de calibração | [PDF](relatorios_dos_ensaios/Ensaio_A_2026-06-20_18h40.pdf) |
| B | 1,2; 0,05; 0,05 | 15 s (300) | Malha fechada, perturbação manual | [PDF](relatorios_dos_ensaios/Ensaio_B_2026-06-20_19h05.pdf) |
| C | 1,2; 0,05; 0,05 | 15 s (300) | Malha fechada, perturbações manuais | [PDF](relatorios_dos_ensaios/Ensaio_C_2026-06-21_17h55.pdf) |
| D | 1,2; 0,05; 0,05 | 15 s (300) | Malha fechada, firmware corrigido | [PDF](relatorios_dos_ensaios/Ensaio_D_2026-06-21_18h53.pdf) |

<p align="center">
  <img src="docs/img/ensaio_D.png" width="760" alt="Relatório do Ensaio D: atitude, sinais filtrado e bruto e comandos dos servos">
  <br><em>Ensaio D: depois das perturbações manuais, pitch e roll caem para uma oscilação residual de 2° a 3°.</em>
</p>

O que os registros mostram:

- **Ensaio D (firmware corrigido):** depois das perturbações, as duas inclinações caíram para uma oscilação residual de poucos graus em torno da referência, que se manteve até o fim do registro.
- **Ensaios A a C:** foram gravados com uma revisão anterior do firmware, que tomava o eixo Z do sensor como vertical, enquanto o sensor estava montado com o Y no eixo do foguete. A própria telemetria mostrou o problema, que foi corrigido antes do Ensaio D.
- **Filtro de Kalman:** em todos os registros, a dispersão do ângulo filtrado foi menor que a do ângulo calculado só pelo acelerômetro. No Ensaio D, a razão foi de cerca de 1,7 no pitch e 1,9 no roll.

---

## Testes da biblioteca

A `libTVCAdapt.h` não depende do Arduino, então dá para testá-la no computador:

```bash
cd testes_da_biblioteca
g++ -std=c++11 -O2 test.cpp -o teste
./teste
```

| Estágio | Caso testado | Esperado | Resultado |
|---|---|---|---|
| I. Desacoplamento | `K_xz = 0,1`; `u_x = 5°`, `u_z = 10°` | 6° no eixo X | OK |
| II. Saturação | `u_x = 30°` e `u_z = −30°` | 109° e 71° | OK |
| III. Conversão | `R = 2`, δ = 19° | 40,63° (linear: 38,00°) | OK |
| III. Domínio do arco-seno | `R = 2`, δ = 40° | servo limitado a 180° | OK |
| IV. Mapeamento | polaridade invertida; trim de −3° | 80°; 87° | OK |
| V. Limite de taxa | 300 °/s, dt = 2 ms | 0,6° por ciclo; 19° após 0,4 s | OK |
| VI. Trava final | centro em 175° com 10° | 180° | OK |
| Reconfiguração | `updateConfig()` com R de 1 para 1,5 | 105,10° | OK |
| Robustez | entrada NaN ou infinita | tratada como 0° (centro 90°) | OK |

Resultado completo em [`testes_da_biblioteca/resultado_testes.txt`](testes_da_biblioteca/resultado_testes.txt): **15 de 15**.

Os testes acharam uma falha: um valor inválido (NaN) na entrada chegava ao servo. Ela foi corrigida nesta
versão da biblioteca. A versão usada nos ensaios está em
[`libTVCAdapt_versao_dos_ensaios.h.txt`](firmware/tvc_esp32/libTVCAdapt_versao_dos_ensaios.h.txt).

---

## Como usar

### Firmware

1. Instale a Arduino IDE com o pacote **esp32** (Espressif) e as bibliotecas **ArduinoJson**, **ESP32Servo** e **MadgwickAHRS**.
2. Abra `firmware/tvc_esp32/tvc_esp32.ino`, escolha a placa **ESP32 Dev Module** e grave.
3. Se faltar espaço na gravação, use *Tools > Partition Scheme > Huge APP*.
4. Conecte ao Wi-Fi `TVC_GCS_AP` e abra `http://192.168.4.1`.

> **Segurança:** faça os primeiros testes **sem a hélice**. A senha da rede da bancada está no código
> (`ap_password`); troque-a antes de usar.

### Painel web

O painel fica em `painel_web/index.html`. Depois de editar, rode `python gen_web_index.py` para gerar de novo
o `web_index.h` que vai dentro do firmware.

### Estação de solo

```bash
cd estacao_de_solo
pip install -r requirements.txt
python tvc_gcs.py
```

---

## Estrutura do repositório

```text
bancada-tvc-tcc/
├── firmware/
│   ├── tvc_esp32/
│   │   ├── tvc_esp32.ino                        firmware (revisão de 21/06/2026, usada no Ensaio D)
│   │   ├── libTVCAdapt.h                        biblioteca, com a correção do NaN
│   │   ├── libTVCAdapt_versao_dos_ensaios.h.txt versão da biblioteca usada nos ensaios
│   │   └── web_index.h                          painel web compilado para o firmware
│   └── referencia_revisao_18-06-2026/           revisão anterior, só como referência
├── estacao_de_solo/                             tvc_gcs.py, análise e dependências
├── painel_web/                                  index.html e gen_web_index.py
├── relatorios_dos_ensaios/                      relatórios dos Ensaios A, B, C e D
├── testes_da_biblioteca/                        test.cpp e resultado
└── docs/img/                                    imagens deste README
```

---

## Limitações conhecidas

- Há um registro por condição, sem repetições, então os ensaios são **estudos de caso**.
- O período real da malha (*jitter*) não foi medido; 500 Hz é o valor nominal.
- A biblioteca foi ensaiada na bancada só com acoplamento zero e relação de alavanca 1. As outras configurações foram verificadas apenas pelos testes de software.
- O código exato da revisão do firmware usada nos Ensaios A a C não foi guardado. A revisão de 18/06 é a mais próxima.
- As séries numéricas originais dos ensaios não foram preservadas; existem só os relatórios em PDF.
- O painel web desta pasta é a versão 2.2.0-TCC, de 22/06/2026, um dia depois dos ensaios (que usaram a 2.1.0-TCC).

---

## Como citar

> SILVA, Guilherme Lanucci Oliveira. **Desenvolvimento de uma bancada física de ensaios para controle de
> atitude por vetorização de empuxo em foguetes**. 2026. Trabalho de Conclusão de Curso (Engenharia de
> Controle e Automação) – Instituto Federal de Educação, Ciência e Tecnologia de Minas Gerais, *Campus*
> Ibirité, 2026.

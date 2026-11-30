#ifndef LIB_TVC_ADAPT_H
#define LIB_TVC_ADAPT_H

#include <math.h>

/**
 * @class TVCActuatorAdapter
 * @brief Camada de Abstração Cinemática Aeroespacial para Gimbals TVC de 2 Eixos.
 * Isolamento completo entre algoritmos de controle (GNC) e atuação física.
 */
class TVCActuatorAdapter {
public:
    struct Config {
        float linkage_ratio = 1.0f;     // Relação de braços de alavanca (L_gimbal / L_servo)
        float k_cross_xz = 0.0f;        // Coeficiente de acoplamento cruzado: Interferência de X em Z
        float k_cross_zx = 0.0f;        // Coeficiente de acoplamento cruzado: Interferência de Z em X
        float max_deflection = 19.0f;   // Ângulo limite físico de deflexão do bocal (graus)
        float max_slew_rate = 100.0f;   // Velocidade máxima do servo (graus / segundo)
        
        // Atuação do Eixo X (Pitch / Arfagem)
        float servo_x_dir = 1.0f;       // Vetor de direção: +1.0 (Direto) ou -1.0 (Invertido)
        float servo_x_center = 90.0f;   // Centro elétrico do servo (graus)
        float servo_x_offset = 0.0f;    // Ajuste fino mecânico de trim (graus)
        
        // Atuação do Eixo Z (Yaw / Guinada)
        float servo_z_dir = 1.0f;       // Vetor de direção: +1.0 (Direto) ou -1.0 (Invertido)
        float servo_z_center = 90.0f;   // Centro elétrico do servo (graus)
        float servo_z_offset = 0.0f;    // Ajuste fino mecânico de trim (graus)
    };

    struct ControlSignal {
        float u_x;                      // Comando abstrato de deflexão para Pitch (graus desejados)
        float u_z;                      // Comando abstrato de deflexão para Yaw (graus desejados)
    };

    struct ServoOutput {
        float angle_x;                  // Ângulo físico final calibrado para o Servo X (0 a 180)
        float angle_z;                  // Ângulo físico final calibrado para o Servo Z (0 a 180)
    };

    TVCActuatorAdapter() {}
    
    /**
     * @brief Inicializa o adaptador cinemático salvando o estado central.
     */
    void begin(const Config& cfg) {
        _cfg = cfg;
        _last_x = _cfg.servo_x_center;
        _last_z = _cfg.servo_z_center;
    }

    /**
     * @brief Atualiza as propriedades mecânicas em tempo real sem reinicializar o sistema.
     */
    void updateConfig(const Config& cfg) {
        _cfg = cfg;
    }

    /**
     * @brief Processa o sinal abstrato de controle aplicando as restrições físicas do gimbal.
     */
    ServoOutput update(const ControlSignal& input, float dt) {
        // Módulo I: Compensação de Acoplamento Cruzado (Cross-Coupling Matrix)
        // Protecao contra entrada invalida (NaN/Inf): trata como deflexao nula,
        // para nunca repassar um valor invalido ao servo.
        float ux_in = isfinite(input.u_x) ? input.u_x : 0.0f;
        float uz_in = isfinite(input.u_z) ? input.u_z : 0.0f;
        if (!isfinite(dt)) dt = 0.0f;

        float ux_corr = ux_in + _cfg.k_cross_xz * uz_in;
        float uz_corr = uz_in + _cfg.k_cross_zx * ux_in;

        // Módulo II: Saturação Física de Deflexão do Bocal
        ux_corr = _constrain(ux_corr, -_cfg.max_deflection, _cfg.max_deflection);
        uz_corr = _constrain(uz_corr, -_cfg.max_deflection, _cfg.max_deflection);

        // Módulo III Otimizado: Relação Cinemática Trigonométrica Não-Linear Real de Linkage
        // Previne erros de subesterçamento geométrico em deflexões extremas do bocal
        const float RAD_TO_DEG_VAL = 180.0f / 3.1415926535f;
        const float DEG_TO_RAD_VAL = 3.1415926535f / 180.0f;
        
        float ratio_sin_x = _cfg.linkage_ratio * sinf(ux_corr * DEG_TO_RAD_VAL);
        ratio_sin_x = _constrain(ratio_sin_x, -1.0f, 1.0f); // Evita estouro de domínio do arcsin
        float target_servo_x = asinf(ratio_sin_x) * RAD_TO_DEG_VAL;

        float ratio_sin_z = _cfg.linkage_ratio * sinf(uz_corr * DEG_TO_RAD_VAL);
        ratio_sin_z = _constrain(ratio_sin_z, -1.0f, 1.0f);
        float target_servo_z = asinf(ratio_sin_z) * RAD_TO_DEG_VAL;

        // Módulo IV: Mapeamento de Coordenadas (Orientação + Centro Elétrico + Trim)
        float target_angle_x = _cfg.servo_x_center + (_cfg.servo_x_dir * target_servo_x) + _cfg.servo_x_offset;
        float target_angle_z = _cfg.servo_z_center + (_cfg.servo_z_dir * target_servo_z) + _cfg.servo_z_offset;

        // Módulo V: Limitador de Taxa de Variação (Slew Rate Limiter para atenuação de Phase Lag)
        if (_cfg.max_slew_rate > 0.0f && dt > 0.0001f) {
            float max_step = _cfg.max_slew_rate * dt;
            
            float diff_x = target_angle_x - _last_x;
            diff_x = _constrain(diff_x, -max_step, max_step);
            target_angle_x = _last_x + diff_x;

            float diff_z = target_angle_z - _last_z;
            diff_z = _constrain(diff_z, -max_step, max_step);
            target_angle_z = _last_z + diff_z;
        }

        // Módulo VI: Saturação Final de Segurança de Hardware e Salvamento de Estado
        _last_x = _constrain(target_angle_x, 0.0f, 180.0f);
        _last_z = _constrain(target_angle_z, 0.0f, 180.0f);

        ServoOutput out;
        out.angle_x = _last_x;
        out.angle_z = _last_z;
        return out;
    }

private:
    Config _cfg;
    float _last_x;
    float _last_z;

    static inline float _constrain(float val, float min_val, float max_val) {
        if (val < min_val) return min_val;
        if (val > max_val) return max_val;
        return val;
    }
};

#endif // LIB_TVC_ADAPT_H

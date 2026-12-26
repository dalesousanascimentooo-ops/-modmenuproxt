#include <cmath>

extern bool gInstantStick;
extern bool gZeroDelay;

// Bypass da suavização/deadzone do analógico (Instant Stick).
// Recebe o valor cru do eixo e devolve a direção normalizada
// com magnitude máxima — o personagem responde no mesmo frame.
float applyInstantStick(float axis, float deadzone) {
    if (!gInstantStick) return axis;
    if (std::fabs(axis) < deadzone) return 0.0f;
    return (axis > 0.0f) ? 1.0f : -1.0f;
}

// "Ponto Zero": compensa o atraso de input injetando o valor
// já no primeiro frame, reduzindo o delay de resposta.
float applyZeroDelay(float axis, float dt) {
    if (!gZeroDelay) return axis;
    // Antecipação por dt (segundos do frame)
    return axis + (axis * dt * 4.0f);
}

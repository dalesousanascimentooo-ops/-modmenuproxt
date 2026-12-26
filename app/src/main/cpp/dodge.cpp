#include <cmath>

extern bool gDodge;

struct DodgeVec { float x, y; };

// Vetor de desvio: o Auto Dodge analisa a posição e velocidade
// dos projéteis dentro de um raio e devolve a direção de fuga.
DodgeVec computeDodge(Vec2 myPos, Vec2 projPos, Vec2 projVel, float radius) {
    if (!gDodge) return {0.0f, 0.0f};

    float dx = myPos.x - projPos.x;
    float dy = myPos.y - projPos.y;
    float dist = std::sqrt(dx * dx + dy * dy);

    if (dist > radius) return {0.0f, 0.0f};

    // Direção de fuga: perpendicular ao vetor do projétil
    float len = std::sqrt(projVel.x * projVel.x + projVel.y * projVel.y);
    if (len < 0.001f) return {0.0f, 0.0f};

    float nx = projVel.x / len;
    float ny = projVel.y / len;

    // Escolhe o lado mais seguro (oposto à trajetória do projétil)
    float cross = nx * dy - ny * dx;
    float side = (cross > 0.0f) ? 1.0f : -1.0f;

    return { -ny * side, nx * side };
}

#include <cmath>
#include "offsets.h"

extern bool gAimbot;
extern float gFov;

// Estrutura de vetor 2D
struct Vec2 { float x, y; };

// Predição linear simples: estima a posição do inimigo
// com base na velocidade e no tempo de voo do projétil.
static Vec2 predictPosition(Vec2 enemyPos, Vec2 enemyVel, float projectileSpeed) {
    float dist = std::sqrt(
        (enemyPos.x * enemyPos.x) + (enemyPos.y * enemyPos.y)
    );
    float timeToHit = (projectileSpeed > 0.0f) ? (dist / projectileSpeed) : 0.0f;
    return {
        enemyPos.x + enemyVel.x * timeToHit,
        enemyPos.y + enemyVel.y * timeToHit
    };
}

// Calcula o ângulo de mira com predição e compensação de latência.
// Retorna o delta em graus (yaw, pitch) para o inimigo mais próximo
// dentro do FOV configurado.
Vec2 computeAimDelta(Vec2 myPos, Vec2 enemyPos, Vec2 enemyVel,
                     float projectileSpeed, float rttMs) {
    if (!gAimbot) return {0.0f, 0.0f};

    Vec2 target = predictPosition(enemyPos, enemyVel, projectileSpeed);

    // Compensação de latência (RTT)
    float rttSec = rttMs / 1000.0f;
    target.x += enemyVel.x * rttSec;
    target.y += enemyVel.y * rttSec;

    float dx = target.x - myPos.x;
    float dy = target.y - myPos.y;

    float angle = std::atan2(dy, dx) * 180.0f / 3.14159265f;
    float dist = std::sqrt(dx * dx + dy * dy);

    // Checa se o alvo está dentro do FOV
    if (dist > gFov) return {0.0f, 0.0f};

    return {angle, dist};
}

// Aplicação do smoothing (suavização da mira)
Vec2 applySmoothing(Vec2 current, Vec2 target, float smooth) {
    if (smooth <= 0.0f) return target; // bruto (instantâneo)
    return {
        current.x + (target.x - current.x) * (1.0f / smooth),
        current.y + (target.y - current.y) * (1.0f / smooth)
    };
}

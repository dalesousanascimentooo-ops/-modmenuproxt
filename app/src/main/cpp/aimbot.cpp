#include "common.h"

static Vec2 predictPosition(Vec2 enemyPos, Vec2 enemyVel, float projectileSpeed) {
    float dist = std::sqrt(enemyPos.x * enemyPos.x + enemyPos.y * enemyPos.y);
    float timeToHit = (projectileSpeed > 0.0f) ? (dist / projectileSpeed) : 0.0f;
    return { enemyPos.x + enemyVel.x * timeToHit,
             enemyPos.y + enemyVel.y * timeToHit };
}

Vec2 computeAimDelta(Vec2 myPos, Vec2 enemyPos, Vec2 enemyVel,
                     float projectileSpeed, float rttMs) {
    if (!gAimbot) return {0.0f, 0.0f};

    Vec2 target = predictPosition(enemyPos, enemyVel, projectileSpeed);

    float rttSec = rttMs / 1000.0f;
    target.x += enemyVel.x * rttSec;
    target.y += enemyVel.y * rttSec;

    float dx = target.x - myPos.x;
    float dy = target.y - myPos.y;

    float angle = std::atan2(dy, dx) * 180.0f / 3.14159265f;
    float dist = std::sqrt(dx * dx + dy * dy);

    if (dist > gFov) return {0.0f, 0.0f};
    return {angle, dist};
}

Vec2 applySmoothing(Vec2 current, Vec2 target, float smooth) {
    if (smooth <= 0.0f) return target;
    return { current.x + (target.x - current.x) * (1.0f / smooth),
             current.y + (target.y - current.y) * (1.0f / smooth) };
}

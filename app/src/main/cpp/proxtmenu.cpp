#include <jni.h>
#include <android/log.h>
#include <dlfcn.h>
#include <cmath>
#include <EGL/egl.h>

#define LOG_TAG "ProxtMenu"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

// ---------- flags globais ----------
bool gAimbot = false;
bool gDodge = false;
bool gInstantStick = false;
bool gFpsUnlock = false;
bool gEsp = false;
bool gZeroDelay = false;
float gFov = 120.0f;

struct Vec2 { float x, y; };

// ---------- aimbot ----------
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

// ---------- dodge ----------
Vec2 computeDodge(Vec2 myPos, Vec2 projPos, Vec2 projVel, float radius) {
    if (!gDodge) return {0.0f, 0.0f};
    float dx = myPos.x - projPos.x;
    float dy = myPos.y - projPos.y;
    float dist = std::sqrt(dx * dx + dy * dy);
    if (dist > radius) return {0.0f, 0.0f};
    float len = std::sqrt(projVel.x * projVel.x + projVel.y * projVel.y);
    if (len < 0.001f) return {0.0f, 0.0f};
    float nx = projVel.x / len;
    float ny = projVel.y / len;
    float cross = nx * dy - ny * dx;
    float side = (cross > 0.0f) ? 1.0f : -1.0f;
    return { -ny * side, nx * side };
}

// ---------- input (Instant Stick / Ponto Zero) ----------
float applyInstantStick(float axis, float deadzone) {
    if (!gInstantStick) return axis;
    if (std::fabs(axis) < deadzone) return 0.0f;
    return (axis > 0.0f) ? 1.0f : -1.0f;
}

float applyZeroDelay(float axis, float dt) {
    if (!gZeroDelay) return axis;
    return axis + (axis * dt * 4.0f);
}

// ---------- fps unlock ----------
void applyFpsUnlock() {
    if (!gFpsUnlock) return;
    void* libegl = dlopen("libEGL.so", RTLD_NOW);
    if (!libegl) return;
    typedef EGLBoolean (*eglSwapInterval_t)(EGLDisplay, EGLint);
    auto orig = (eglSwapInterval_t)dlsym(libegl, "eglSwapInterval");
    if (orig) orig(eglGetCurrentDisplay(), 0);
}

// ---------- JNI ----------
extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_init(JNIEnv *, jobject) { LOGI("ProxtMenu init OK"); }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setAimbot(JNIEnv *, jobject, jboolean v) { gAimbot = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setDodge(JNIEnv *, jobject, jboolean v) { gDodge = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setInstantStick(JNIEnv *, jobject, jboolean v) { gInstantStick = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setFpsUnlock(JNIEnv *, jobject, jboolean v) { gFpsUnlock = v; applyFpsUnlock(); }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setEsp(JNIEnv *, jobject, jboolean v) { gEsp = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setZeroDelay(JNIEnv *, jobject, jboolean v) { gZeroDelay = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setFov(JNIEnv *, jobject, jfloat v) { gFov = v; }

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM *, void *) { return JNI_VERSION_1_6; }

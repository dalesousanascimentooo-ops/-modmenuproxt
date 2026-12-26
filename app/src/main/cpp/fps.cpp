#include <EGL/egl.h>
#include <dlfcn.h>
#include "offsets.h"

extern bool gFpsUnlock;

// Desliga o VSync no nível do EGL (afeta só o processo do jogo)
typedef EGLBoolean (*eglSwapInterval_t)(EGLDisplay, EGLint);
static eglSwapInterval_t orig_eglSwapInterval = nullptr;

void hookEglSwapInterval() {
    if (!gFpsUnlock) return;
    void* libegl = dlopen("libEGL.so", RTLD_NOW);
    if (!libegl) return;
    orig_eglSwapInterval = (eglSwapInterval_t)dlsym(libegl, "eglSwapInterval");
    if (orig_eglSwapInterval) {
        // Força interval 0 = sem VSync
        orig_eglSwapInterval(eglGetCurrentDisplay(), 0);
    }
}

// Target frame rate -1 (ilimitado) e vSyncCount = 0 via il2cpp.
// Chame depois de localizar os offsets de Application/QualitySettings.
void applyFpsUnlock() {
    if (!gFpsUnlock) return;
    if (!Offsets::isReady()) return;

    typedef void (*setTarget_t)(int);
    typedef void (*setVsync_t)(int);

    auto setTarget = (setTarget_t)Offsets::Application_set_targetFrameRate;
    auto setVsync = (setVsync_t)Offsets::QualitySettings_set_vSyncCount;

    if (setTarget) setTarget(-1);
    if (setVsync) setVsync(0);
}

#include <jni.h>
#include <android/log.h>
#include <dlfcn.h>
#include <cstring>
#include "offsets.h"

#define LOG_TAG "ProxtMenu"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Estado global das features
bool gAimbot = false;
bool gDodge = false;
bool gInstantStick = false;
bool gFpsUnlock = false;
bool gEsp = false;
bool gZeroDelay = false;
float gFov = 120.0f;

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_init(JNIEnv *env, jobject) {
    if (Offsets::isReady()) {
        gFpsUnlock = true;
        LOGI("ProxtMenu init - offsets OK");
    } else {
        LOGI("ProxtMenu init - offsets placeholder (V70 nao preenchido)");
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setAimbot(JNIEnv *, jobject, jboolean v) {
    gAimbot = v;
}

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setDodge(JNIEnv *, jobject, jboolean v) {
    gDodge = v;
}

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setInstantStick(JNIEnv *, jobject, jboolean v) {
    gInstantStick = v;
}

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setFpsUnlock(JNIEnv *, jobject, jboolean v) {
    gFpsUnlock = v;
}

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setEsp(JNIEnv *, jobject, jboolean v) {
    gEsp = v;
}

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setZeroDelay(JNIEnv *, jobject, jboolean v) {
    gZeroDelay = v;
}

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setFov(JNIEnv *, jobject, jfloat v) {
    gFov = v;
}

// Thread de trabalho (placeholder para o hook loop)
extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM *vm, void *) {
    LOGI("ProxtMenu lib carregada");
    return JNI_VERSION_1_6;
}

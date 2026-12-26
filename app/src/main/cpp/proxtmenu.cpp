#include <jni.h>
#include <android/log.h>
#include <dlfcn.h>
#include <cstring>

#define LOG_TAG "ProxtMenu"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

bool gAimbot = false;
bool gDodge = false;
bool gInstantStick = false;
bool gFpsUnlock = false;
bool gEsp = false;
bool gZeroDelay = false;
float gFov = 120.0f;

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_init(JNIEnv *, jobject) {
    LOGI("ProxtMenu init OK");
}

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setAimbot(JNIEnv *, jobject, jboolean v) { gAimbot = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setDodge(JNIEnv *, jobject, jboolean v) { gDodge = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setInstantStick(JNIEnv *, jobject, jboolean v) { gInstantStick = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setFpsUnlock(JNIEnv *, jobject, jboolean v) { gFpsUnlock = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setEsp(JNIEnv *, jobject, jboolean v) { gEsp = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setZeroDelay(JNIEnv *, jobject, jboolean v) { gZeroDelay = v; }

extern "C" JNIEXPORT void JNICALL
Java_com_proxt_modmenu_NativeBridge_setFov(JNIEnv *, jobject, jfloat v) { gFov = v; }

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM *, void *) {
    return JNI_VERSION_1_6;
}

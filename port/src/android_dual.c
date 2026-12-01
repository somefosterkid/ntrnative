// Android dual screen: the JNI side of com.bwport.app.DualScreen (tools/android/app/src/main/java/com/bwport/app/DualScreen.java).
// The contract is C:\stress\ads2\jni_contract.md's. libntr's sim_dual.cpp does the EGL and GL.
#ifdef __ANDROID__
#include <android/native_window_jni.h>
#include <jni.h>

extern int SIM_Dual_Mode(void);
extern void SIM_Dual_SetWindow(void *win);
extern void SIM_Dual_Touch(float nx, float ny, int action);
extern void SIM_Dual_SetPlacement(int touchOnMain, int rot2, int fit2);
extern int SIM_UISettingGet(const char *key);
extern int SIM_ConfigLoaded(void);

// surface = the presentation SurfaceView's; null = it is going away (returns at once: the game thread lets go before its next draw)
JNIEXPORT void JNICALL Java_com_bwport_app_DualScreen_nativeSetSurface(JNIEnv *env, jclass cls, jobject surface) {
    (void)cls;
    SIM_Dual_SetWindow(surface != NULL ? (void *)ANativeWindow_fromSurface(env, surface) : NULL);
}

// the first finger, normalised 0..1 over the view; action 0 down, 1 move, 2 up
JNIEXPORT void JNICALL Java_com_bwport_app_DualScreen_nativeTouch(JNIEnv *env, jclass cls, jfloat nx, jfloat ny, jint action) {
    (void)env; (void)cls;
    SIM_Dual_Touch(nx, ny, action);
}

// where the screens go: touchOnMain 0/1, rot2 0/90/180/270 (clockwise, the second display's picture), fit2 0 fit 4:3 / 1 fill / 2 integer
JNIEXPORT void JNICALL Java_com_bwport_app_DualScreen_nativeSetPlacement(JNIEnv *env, jclass cls, jint touchOnMain, jint rot2, jint fit2) {
    (void)env; (void)cls;
    SIM_Dual_SetPlacement(touchOnMain, rot2, fit2);
}

// 0 no second display in use, 1 main shows the top screen, 2 swapped
JNIEXPORT jint JNICALL Java_com_bwport_app_DualScreen_nativeMode(JNIEnv *env, jclass cls) {
    (void)env; (void)cls;
    return SIM_Dual_Mode();
}

// the Settings row: 0 Auto, 1 Off, 2 Swap; -1 while sim_config.ini is not read yet (the Java side waits: the value would be Auto's default)
JNIEXPORT jint JNICALL Java_com_bwport_app_DualScreen_nativeSetting(JNIEnv *env, jclass cls) {
    (void)env; (void)cls;
    if (!SIM_ConfigLoaded()) {
        return -1;
    }
    return SIM_UISettingGet("dualscreen");
}
#endif

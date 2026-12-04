#ifndef POKEHEARTGOLD_SCREEN_FADE_H
#define POKEHEARTGOLD_SCREEN_FADE_H

#include "heap.h"

enum FadeMode {
    FADE_BOTH_SCREENS = 0,
    FADE_MAIN_THEN_SUB,
    FADE_SUB_THEN_MAIN,
    FADE_MAIN_ONLY,
    FADE_SUB_ONLY,
};

enum FadeType {
    FADE_TYPE_BRIGHTNESS_OUT = 0,
    FADE_TYPE_BRIGHTNESS_IN,
    FADE_TYPE_DOWNWARD_OUT,
    FADE_TYPE_DOWNWARD_IN,
    FADE_TYPE_UPWARD_OUT,
    FADE_TYPE_UNK_5, // Used in intro movie scene 5.
    FADE_TYPE_UNK_6,
    FADE_TYPE_UNK_7,
    FADE_TYPE_CAMERA_SHUTTER_CLOSE, // Used for camera shutter out.
    FADE_TYPE_CAMERA_SHUTTER_OPEN,  // Used for camera shutter in.
    FADE_TYPE_UNK_20 = 20,          // Used in Voltorb Flip.
    FADE_TYPE_UNK_21,
    FADE_TYPE_UNK_10 = 10,
    FADE_TYPE_UNK_11 = 11,
    FADE_TYPE_UNK_12 = 12,
    FADE_TYPE_UNK_13 = 13,
    FADE_TYPE_UNK_14 = 14,
    FADE_TYPE_UNK_15 = 15,
    FADE_TYPE_CIRCLE_OUT = 16,
    FADE_TYPE_CIRCLE_IN = 17,
    FADE_TYPE_TOP_HALF_CIRCLE_OUT = 18,
    FADE_TYPE_TOP_HALF_CIRCLE_IN = 19,
    FADE_TYPE_UNK_22 = 22,
    FADE_TYPE_UNK_23 = 23,
    FADE_TYPE_UNK_24 = 24,
    FADE_TYPE_UNK_25 = 25,
    FADE_TYPE_UNK_26 = 26,
    FADE_TYPE_UNK_27 = 27,
    FADE_TYPE_UNK_28 = 28,
    FADE_TYPE_UNK_29 = 29,
    FADE_TYPE_UNK_30 = 30,
    FADE_TYPE_UNK_31 = 31,
    FADE_TYPE_UNK_32 = 32,
    FADE_TYPE_UNK_33 = 33,
    FADE_TYPE_UNK_34 = 34,
    FADE_TYPE_UNK_35 = 35,
    FADE_TYPE_UNK_36 = 36,
    FADE_TYPE_UNK_37 = 37,
    FADE_TYPE_UNK_38 = 38,
    FADE_TYPE_UNK_39 = 39,
    FADE_TYPE_CLAMP_OUT = 40,
    FADE_TYPE_CLAMP_IN = 41,
    FADE_TYPE_MAX = 42,
    FADE_TYPE_UNK_43 = 43,
};

void BeginNormalPaletteFade(enum FadeMode fadeMode, enum FadeType typeMain, enum FadeType typeSub, u16 color, int steps, int framesPerStep, enum HeapID heapID);
void HandleFadeUpdateFrame(void);
BOOL IsPaletteFadeFinished(void);
void sub_0200FB70(void);
void ResetVisibleHardwareWindows(PMLCDTarget screen);
void SetMasterBrightnessNeutral(PMLCDTarget screen);
void sub_0200FBF4(PMLCDTarget screen, u16 color);

#endif // POKEHEARTGOLD_SCREEN_FADE_H

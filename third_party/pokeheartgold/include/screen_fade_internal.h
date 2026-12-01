#ifndef POKEHEARTGOLD_SCREEN_FADE_INTERNAL_H
#define POKEHEARTGOLD_SCREEN_FADE_INTERNAL_H

#include "global.h"

#include "screen_fade.h"

// The screen fade's work record (one ScreenFade per screen, in ScreenFadeManager) and what it points to, shared by the FadeFunc_NN
// callbacks (CallFadeFunc passes each one its ScreenFade). Pointer members, so offsets differ between DS and 64-bit hosts: use the fields.

typedef struct HardwareWindowVisibility HardwareWindowVisibility;

typedef struct HardwareWindowInsidePlane HardwareWindowInsidePlane;

typedef struct HardwareWindowOutsidePlane HardwareWindowOutsidePlane;

typedef struct HardwareWindowDimensions HardwareWindowDimensions;

typedef struct HardwareWindowSettings HardwareWindowSettings;

typedef struct ScreenFadeHBlanks ScreenFadeHBlanks;

typedef struct ScreenFade ScreenFade;

enum DSScreen {
    DS_SCREEN_MAIN = 0,
    DS_SCREEN_SUB,
    DS_SCREEN_MAX,
};

enum HardwareWindow {
    HW_WINDOW_WND0 = 0,
    HW_WINDOW_WND1,
    HW_WINDOW_MAX,
};

struct HardwareWindowVisibility {
    GXWndMask windowMask;
    enum DSScreen screen;
};

struct HardwareWindowInsidePlane {
    int wnd;
    BOOL applyColorEffect;
    int windowID;
    enum DSScreen screen;
};

struct HardwareWindowOutsidePlane {
    int wnd;
    BOOL applyColorEffect;
    enum DSScreen screen;
};

struct HardwareWindowDimensions {
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    int windowID;
    enum DSScreen screen;
};

struct HardwareWindowSettings {
    HardwareWindowVisibility visible[DS_SCREEN_MAX];
    HardwareWindowInsidePlane inside[DS_SCREEN_MAX][HW_WINDOW_MAX];

    u8 padding_50[24];

    HardwareWindowOutsidePlane outside[DS_SCREEN_MAX];
    HardwareWindowDimensions dimensions[DS_SCREEN_MAX][HW_WINDOW_MAX];
};

typedef void (*Callback)(void *);

enum FadeDirection {
    FADE_IN = 0,
    FADE_OUT,
};

enum FadeMethod {
    FADE_BY_WINDOW = 0,
    FADE_BY_BRIGHTNESS,
};

enum FadeState {
    FADE_IDLE,
    FADE_ACTIVE,
    FADE_CLEANUP,
    FADE_DONE,
};

struct ScreenFadeHBlanks {
    void *data[DS_SCREEN_MAX];
    Callback callback[DS_SCREEN_MAX];
    BOOL running[DS_SCREEN_MAX];
};

struct ScreenFade {
    enum FadeType type;
    int steps;
    int framesPerStep;
    enum FadeState state;
    enum DSScreen screen;
    void *data;
    HardwareWindowSettings *hwSettings;
    ScreenFadeHBlanks *hblanks;
    enum HeapID heapID;
    u16 color;

    enum FadeDirection direction;
    enum FadeMethod method;
};

void sub_0200FF88(ScreenFadeHBlanks *hblanks, void *data, Callback callback, enum DSScreen screen, enum HeapID heapID);
void sub_0200FFB4(ScreenFadeHBlanks *hblanks, enum DSScreen screen, enum HeapID heapID);
void sub_02010C38(void *data);
void sub_02011130(void *data);
void sub_02011068(HardwareWindowSettings *settings, GXWndMask windowMask, enum DSScreen screen, int deferred);
void sub_02010FEC(HardwareWindowSettings *settings, int windowID, enum DSScreen screen, BOOL deferred);
void sub_02013424(HardwareWindowSettings *settings, GXWndMask windowMask, enum DSScreen screen);
void sub_02013440(HardwareWindowSettings *settings, int wnd, BOOL applyColorEffect, int windowID, enum DSScreen screen);
void sub_02013468(HardwareWindowSettings *settings, int wnd, BOOL applyColorEffect, enum DSScreen screen);
void sub_02013488(HardwareWindowSettings *settings, int left, int top, int right, int bottom, int windowID, enum DSScreen screen);
void sub_02010F34(int param0, HardwareWindowSettings *param1, enum DSScreen screen);
void sub_02010F84(HardwareWindowSettings *param0, int param1, int param2, int param3, enum DSScreen screen, int param5, int param6, int param7, int param8, int param9);

#endif // POKEHEARTGOLD_SCREEN_FADE_INTERNAL_H

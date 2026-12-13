#include "screen_fade.h"

#include <string.h>

#include "constants/graphics.h"
#include "constants/heap.h"

#include "brightness_controller.h"
#include "enums.h"
#include "hardware_window.h"
#include "heap.h"
#include "screen_fade_funcs.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

#define LOCAL_TASK_PRIORIITY 1024

enum ScreenFadeOrder {
    ORDER_SIMULTANEOUS,
    ORDER_MAIN_FIRST,
    ORDER_SUB_FIRST
};

typedef struct EnableHBlankTemplate {
    ScreenFadeHBlanks *hblanks;
    void *data;
    Callback callback;
    enum DSScreen screen;
} EnableHBlankTemplate;

typedef struct DisableHBlankTemplate {
    ScreenFadeHBlanks *hblanks;
    enum DSScreen screen;
} DisableHBlankTemplate;

typedef struct ScreenFadeParams {
    enum ScreenFadeOrder order;
    BOOL activeMain;
    BOOL activeSub;
    BOOL existsMain;
    BOOL existsSub;
} ScreenFadeParams;

typedef struct ScreenFadeManager {
    ScreenFadeParams screen;
    ScreenFade mainScreenFade;
    ScreenFade subScreenFade;
    ScreenFadeHBlanks hblanks;
    HardwareWindowSettings hwSettings;
    u16 active;
    u8 dummy_14E;
    u8 dummy_14F;
    u16 savedColor;
} ScreenFadeManager;

void ResetScreenFadeManager(ScreenFadeManager *manager);
void ZeroScreenFadeManager(ScreenFadeManager *manager);
void ClearHBlanks(ScreenFadeHBlanks *hblanks);
void RunHBlankCallbacks(void *data);
BOOL TryScreenFade(ScreenFadeParams *screen, ScreenFade *fadeMain, ScreenFade *fadeSub);
void TryScreenFadeFunc(BOOL *running, ScreenFade *fade);
BOOL CallScreenFadeFunc(ScreenFade *fade);
void SetupScreenFadeParams(enum FadeMode mode, ScreenFadeParams *params);
void InitScreenFade(ScreenFade *fade, enum FadeType type, int steps, int framesPerStep, enum FadeState state, void *data, enum DSScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID, u16 color);
void InitScreenFadeParams(ScreenFadeParams *params, enum ScreenFadeOrder order, BOOL fadeMain, BOOL fadeSub);
void EnableScreenHBlank(ScreenFadeHBlanks *hblanks, void *data, Callback callback, enum DSScreen screen);
void DisableScreenHBlank(ScreenFadeHBlanks *hblanks, enum DSScreen screen);
u16 GetFadeColor(ScreenFadeManager *manager, u16 color);
u16 GetSavedFadeColor(const ScreenFadeManager *manager);
void ResetWindowScreenFade(ScreenFade *fade);
void RequestResetScreenMasterBrightness(ScreenFade *fade);

void Task_EnableScreenHBlank(SysTask *task, void *data);
void Task_DisableScreenHBlank(SysTask *task, void *data);
void Task_ResetScreenMasterBrightness(SysTask *task, void *data);

void DummyHBlankCallback(void *data);

extern const ScreenFadeFunc sScreenFadeFuncs[FADE_TYPE_MAX];

#if defined(SDK_PORT) || defined(NONMATCHING)
extern ScreenFadeManager sScreenFadeManager __asm__("dp_plat_screen_fade_sScreenFadeManager");
#else
extern ScreenFadeManager sScreenFadeManager;
#endif

void StartScreenFade(enum FadeMode mode, enum FadeType typeMain, enum FadeType typeSub, u16 color, int steps, int framesPerStep, enum HeapID heapID);

void ExecScreenFade(void);

BOOL IsScreenFadeDone(void);

void FinishScreenFade(void);

void ResetVisibleHardwareWindows(enum DSScreen screen);

void ResetScreenMasterBrightness(enum DSScreen screen);

void SetScreenColorBrightness(enum DSScreen screen, u16 color);

void SetColorBrightness(u16 color);

void SetupScreenFadeRegisters(enum DSScreen screen, u16 color);

void SetScreenBackgroundColor(u16 color);

void SetScreenMasterBrightness(enum DSScreen screen, int brightness);

void ResetScreenFadeManager(ScreenFadeManager *manager);

BOOL TryScreenFade(ScreenFadeParams *screen, ScreenFade *fadeMain, ScreenFade *fadeSub);

void TryScreenFadeFunc(BOOL *running, ScreenFade *fade);

BOOL CallScreenFadeFunc(ScreenFade *fade);

void SetupScreenFadeParams(enum FadeMode mode, ScreenFadeParams *params);

void InitScreenFadeParams(ScreenFadeParams *params, enum ScreenFadeOrder order, BOOL fadeMain, BOOL fadeSub);

void InitScreenFade(ScreenFade *fade, enum FadeType type, int steps, int framesPerStep, enum FadeState state, void *data, enum DSScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID, u16 color);

void ClearHBlanks(ScreenFadeHBlanks *hblanks);

void RunHBlankCallbacks(void *data);

void EnableScreenHBlank(ScreenFadeHBlanks *hblanks, void *data, Callback callback, enum DSScreen screen);

void DisableScreenHBlank(ScreenFadeHBlanks *hblanks, enum DSScreen screen);

void RequestEnableScreenHBlank(ScreenFadeHBlanks *hblanks, void *data, Callback callback, enum DSScreen screen, enum HeapID heapID);

void RequestDisableScreenHBlank(ScreenFadeHBlanks *hblanks, enum DSScreen screen, enum HeapID heapID);

void Task_EnableScreenHBlank(SysTask *task, void *data);

void Task_DisableScreenHBlank(SysTask *task, void *data);

void DummyHBlankCallback(void *data);

u16 GetFadeColor(ScreenFadeManager *manager, u16 color);

u16 GetSavedFadeColor(const ScreenFadeManager *manager);

void Task_ResetScreenMasterBrightness(SysTask *task, void *data);

void RequestResetScreenMasterBrightness(ScreenFade *fade);

void ResetWindowScreenFade(ScreenFade *fade);

void ZeroScreenFadeManager(ScreenFadeManager *manager);


void SetScreenColorBrightness(enum DSScreen screen, u16 color)
{
    int brightness;
    if (color == COLOR_WHITE) {
        brightness = BRIGHTNESS_WHITE;
    } else {
        brightness = BRIGHTNESS_BLACK;
    }

    SetScreenMasterBrightness(screen, brightness);
}

void sub_0200E3BC(enum DSScreen screen, u16 color)
{
    if (screen == DS_SCREEN_MAIN) {
        GX_LoadBGPltt((void *)&color, 0, sizeof(u16));
    } else {
        GXS_LoadBGPltt((void *)&color, 0, sizeof(u16));
    }

    RequestVisibleHardwareWindows(&sScreenFadeManager.hwSettings, GX_WNDMASK_W0, screen);
    RequestHardwareWindowMaskInsidePlane(&sScreenFadeManager.hwSettings, GX_BLEND_ALL, 0, 0, screen);
    RequestHardwareWindowDimensions(&sScreenFadeManager.hwSettings, 0, 0, 0, 0, 0, screen);
    RequestHardwareWindowMaskOutsidePlane(&sScreenFadeManager.hwSettings, GX_BLEND_PLANEMASK_BD, 0, screen);
}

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

const ScreenFadeFunc sScreenFadeFuncs[FADE_TYPE_MAX] = {
    [FADE_TYPE_BRIGHTNESS_OUT] = sub_0200F85C,
    [FADE_TYPE_BRIGHTNESS_IN] = sub_0200F878,
    [FADE_TYPE_DOWNWARD_OUT] = sub_0200F898,
    [FADE_TYPE_DOWNWARD_IN] = sub_0200F8D4,
    [FADE_TYPE_UPWARD_OUT] = sub_0200F90C,
    [FADE_TYPE_UNK_5] = sub_0200F948,
    [FADE_TYPE_UNK_6] = sub_0200F980,
    [FADE_TYPE_UNK_7] = sub_0200F9AC,
    [FADE_TYPE_UNK_8] = sub_0200F9D8,
    [FADE_TYPE_UNK_9] = sub_0200FA14,
    [FADE_TYPE_UNK_10] = sub_0200FA4C,
    [FADE_TYPE_UNK_11] = sub_0200FA88,
    [FADE_TYPE_UNK_12] = sub_0200FAC0,
    [FADE_TYPE_UNK_13] = sub_0200FAEC,
    [FADE_TYPE_UNK_14] = sub_0200FB18,
    [FADE_TYPE_UNK_15] = sub_0200FB4C,
    [FADE_TYPE_CIRCLE_OUT] = sub_0200FB7C,
    [FADE_TYPE_CIRCLE_IN] = sub_0200FBA8,
    [FADE_TYPE_TOP_HALF_CIRCLE_OUT] = sub_0200FBD4,
    [FADE_TYPE_TOP_HALF_CIRCLE_IN] = sub_0200FC00,
    [FADE_TYPE_UNK_20] = sub_0200FC2C,
    [FADE_TYPE_UNK_21] = sub_0200FC58,
    [FADE_TYPE_UNK_22] = sub_0200FC84,
    [FADE_TYPE_UNK_23] = sub_0200FCB0,
    [FADE_TYPE_UNK_24] = sub_0200FCDC,
    [FADE_TYPE_UNK_25] = sub_0200FD08,
    [FADE_TYPE_UNK_26] = sub_0200FD34,
    [FADE_TYPE_UNK_27] = sub_0200FD60,
    [FADE_TYPE_UNK_28] = sub_0200FD8C,
    [FADE_TYPE_UNK_29] = sub_0200FDE0,
    [FADE_TYPE_UNK_30] = sub_0200FE30,
    [FADE_TYPE_UNK_31] = sub_0200FE6C,
    [FADE_TYPE_UNK_32] = sub_0200FEA4,
    [FADE_TYPE_UNK_33] = sub_0200FEEC,
    [FADE_TYPE_UNK_34] = sub_0200FF30,
    [FADE_TYPE_UNK_35] = sub_0200FF78,
    [FADE_TYPE_UNK_36] = sub_0200FFBC,
    [FADE_TYPE_UNK_37] = sub_0200FFE8,
    [FADE_TYPE_UNK_38] = sub_02010014,
    [FADE_TYPE_UNK_39] = sub_02010040,
    [FADE_TYPE_CLAMP_OUT] = sub_0201006C,
    [FADE_TYPE_CLAMP_IN] = sub_020100A8,
};

extern ScreenFadeManager sScreenFadeManager;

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

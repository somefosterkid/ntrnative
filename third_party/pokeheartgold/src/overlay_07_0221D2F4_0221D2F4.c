#include "global.h"

/* HDR-OVERLAY {"StartBrightnessTransition": {"file": "include/brightness.h", "new": "void StartBrightnessTransition(arg0->stepCount, s16 targetBrightness, s16 startBrightness, GXBlendPlaneMask surfaceMask, u32 screenMask);", "old": "void StartBrightnessTransition(arg0->stepCount, s16 targetBrightness, s16 startBrightness, GXBlendPlaneMask surfaceMask, u32 screenMask);"}} */
#define StartBrightnessTransition StartBrightnessTransition__hdr

/* HDR-OVERLAY defines done */
#include "brightness.h"
#include "overlay_07_battle_anim_system.h"

/* HDR-OVERLAY end */
#undef StartBrightnessTransition

#if defined(SDK_PORT) || defined(NONMATCHING)
void StartBrightnessTransition(u16 stepCount, s16 targetBrightness, s16 startBrightness, GXBlendPlaneMask surfaceMask, u32 screenMask);
#else
void StartBrightnessTransition(u8 stepCount, s16 targetBrightness, s16 startBrightness, GXBlendPlaneMask surfaceMask, u32 screenMask);
#endif

void ov07_0221D2F4(BattleAnimBrightnessTask *arg0, s32 arg1);

void ov07_0221D2F4(BattleAnimBrightnessTask *arg0, s32 arg1) {
    if (arg1 != 0) {
        StartBrightnessTransition(arg0->stepCount, 0x10, 0, (GXBlendPlaneMask)(0x3C), 1U);
        return;
    }
    StartBrightnessTransition(arg0->stepCount, 0, 0x10, (GXBlendPlaneMask)(0x3C), 1U);
}

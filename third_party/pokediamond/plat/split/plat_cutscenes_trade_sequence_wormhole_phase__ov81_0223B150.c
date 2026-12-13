#include <nitro.h>
#include <string.h>

#include "cutscenes/trade_sequence/main.h"

#include "bg_window.h"
#include "enums.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define BG2_SCROLL_START 80
#define BG2_SCROLL_END   -48
#define BG1_SCROLL_START -384
#define BG1_SCROLL_END   -48
#define SCROLL_DURATION  60

typedef struct TradeWormholePhase {
    TradeSequenceData *sequenceData;
    int subStepCounter;
    int framesRemaining;
    BgConfig *bgConfig;
    fx32 bg1Scroll;
    fx32 bg2Scroll;
    fx32 bg1ScrollStep;
    fx32 bg2ScrollStep;
    BOOL scrollDone;
} TradeWormholePhase;

int TradeWormholePhase_Setup(TradeWormholePhase *twPhase, int *unused);
int TradeWormholePhase_Animate(TradeWormholePhase *twPhase, int *subStepCounter);
void TradeWormholePhase_ScrollTask(SysTask *task, void *param);
void TradeWormholePhase_InitGraphics(TradeWormholePhase *twPhase);
void TradeWormholePhase_FreeGraphics(TradeWormholePhase *twPhase);
void TradeWormholePhase_SetBgScroll(BgConfig *bgConfig, int bg1Scroll, int bg2Scroll);

void *TradeWormholePhase_New(TradeSequenceData *sequenceData);

void TradeWormholePhase_Free(void *param);

BOOL TradeWormholePhase_Run(void *param, int *state);

int TradeWormholePhase_Setup(TradeWormholePhase *twPhase, int *unused)
{
    TradeWormholePhase_InitGraphics(twPhase);
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 8, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    return 1;
}

int TradeWormholePhase_Animate(TradeWormholePhase *twPhase, int *subStepCounter)
{
    switch (*subStepCounter) {
    case 0:
        if (IsScreenFadeDone()) {
            twPhase->bg1Scroll = BG1_SCROLL_START << 12;
            twPhase->bg2Scroll = BG2_SCROLL_START << 12;
            twPhase->bg1ScrollStep = ((BG1_SCROLL_END - BG1_SCROLL_START) << 12) / SCROLL_DURATION;
            twPhase->bg2ScrollStep = ((BG2_SCROLL_END - BG2_SCROLL_START) << 12) / SCROLL_DURATION;
            twPhase->framesRemaining = SCROLL_DURATION;
            twPhase->scrollDone = 0;
            SysTask_ExecuteOnVBlank(TradeWormholePhase_ScrollTask, twPhase, 0);
            (*subStepCounter)++;
        }
        break;
    case 1:
        if (twPhase->scrollDone) {
            Sound_PlayEffect(SEQ_SE_DP_KOUKAN03_sseq);
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 16, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
            (*subStepCounter)++;
        }
        break;
    case 2:
        if (IsScreenFadeDone()) {
            return 1;
        }
        break;
    }

    return 0;
}

void TradeWormholePhase_ScrollTask(SysTask *task, void *param)
{
    TradeWormholePhase *twPhase = param;

    if (twPhase->framesRemaining) {
        twPhase->framesRemaining--;
        twPhase->bg1Scroll += twPhase->bg1ScrollStep;
        twPhase->bg2Scroll += twPhase->bg2ScrollStep;

        TradeWormholePhase_SetBgScroll(twPhase->bgConfig, twPhase->bg1Scroll >> 12, twPhase->bg2Scroll >> 12);
    } else {
        TradeWormholePhase_SetBgScroll(twPhase->bgConfig, BG1_SCROLL_END, BG2_SCROLL_END);
        twPhase->scrollDone = 1;
        SysTask_Done(task);
    }
}

void TradeWormholePhase_InitGraphics(TradeWormholePhase *twPhase);

void TradeWormholePhase_FreeGraphics(TradeWormholePhase *twPhase);

void TradeWormholePhase_SetBgScroll(BgConfig *bgConfig, int bg1Scroll, int bg2Scroll);

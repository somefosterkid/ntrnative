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

int TradeWormholePhase_Setup(TradeWormholePhase *twPhase, int *unused);

int TradeWormholePhase_Animate(TradeWormholePhase *twPhase, int *subStepCounter);

void TradeWormholePhase_ScrollTask(SysTask *task, void *param);

void TradeWormholePhase_InitGraphics(TradeWormholePhase *twPhase);

void TradeWormholePhase_FreeGraphics(TradeWormholePhase *twPhase)
{
    Bg_FreeTilemapBuffer(twPhase->bgConfig, BG_LAYER_MAIN_3);
    Bg_FreeTilemapBuffer(twPhase->bgConfig, BG_LAYER_SUB_3);
    Bg_FreeTilemapBuffer(twPhase->bgConfig, BG_LAYER_MAIN_2);
    Bg_FreeTilemapBuffer(twPhase->bgConfig, BG_LAYER_SUB_2);
    Bg_FreeTilemapBuffer(twPhase->bgConfig, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(twPhase->bgConfig, BG_LAYER_SUB_1);
}

void TradeWormholePhase_SetBgScroll(BgConfig *bgConfig, int bg1Scroll, int bg2Scroll)
{
    bg2Scroll &= 0x1ff;
    bg1Scroll &= 0x1ff;

    Bg_SetOffset(bgConfig, BG_LAYER_MAIN_2, 3, bg2Scroll);
    Bg_SetOffset(bgConfig, BG_LAYER_MAIN_1, 3, bg1Scroll);
    Bg_SetOffset(bgConfig, BG_LAYER_SUB_1, 3, bg1Scroll + 192);
}

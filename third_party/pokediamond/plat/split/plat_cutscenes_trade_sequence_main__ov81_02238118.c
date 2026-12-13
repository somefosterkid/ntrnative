#include "cutscenes/trade_sequence/main.h"

#include <nitro.h>
#include <string.h>

#include "overlay006/struct_npc_trade_animation_template.h"

#include "bg_window.h"
#include "character_sprite.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pokemon.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

typedef struct PaletteShimmerSpark {
    PaletteShimmerEffect *shimmerEffect;
    int paletteIndex;
    int framesPerStep;
    int frameCounter;
    int slotIndex;
    int direction;
} PaletteShimmerSpark;

typedef void *(*TradePhaseNewFunc)(TradeSequenceData *);
typedef BOOL (*TradePhaseOverlayFunc)(void *, int *);
typedef void (*TradePhaseFreeFunc)(void *);

BOOL DoesMonSpeciesFlipsSprite(BoxPokemon *boxMon);
void TradeSequence_VBlankCallback(SysTask *unused, void *param);
void PaletteShimmerEffect_VBlankTask(SysTask *task, void *param);
void PaletteShimmerEffect_SetEntry(PaletteShimmerEffect *shimmerEffect, int clearIndex, int setIndex, int color);
void PaletteShimmerEffect_SpawnSpark(PaletteShimmerEffect *shimmerEffect);
void PaletteShimmerEffect_FreeSpark(PaletteShimmerEffect *shimmerEffect, int slotIdx);
void PaletteShimmerEffect_SparkTask(SysTask *unused, void *param);
void BgScaleAnimation_Task(SysTask *task, void *param);
void BgScaleAnimation_Apply(BgScaleAnimation *bgScaleAnim);
void DeferredFree_Init(void);
void DeferredFree_Flush(void);

static const struct {
    TradePhaseNewFunc New;
    TradePhaseOverlayFunc Run;
    TradePhaseFreeFunc Free;
    int tradeTypeFlags;
} sTradePhaseTable[] = {
    { TradeSendPhase_New, TradeSendPhase_Run, TradeSendPhase_Free, 1 | 2 },
    { TradeTubePhase_New, TradeTubePhase_Run, TradeTubePhase_Free, 1 | 2 },
    { TradeBallFlybyPhase_New, TradeBallFlybyPhase_Run, TradeBallFlybyPhase_Free, 1 | 2 },
    { TradeWormholePhase_New, TradeWormholePhase_Run, TradeWormholePhase_Free, 1 },
    { ReceiveBall_New, ReceiveBall_Run, ReceiveBall_Free, 1 | 4 },
    { TradePokemonRevealPhase_New, TradePokemonRevealPhase_Run, TradePokemonRevealPhase_Free, 1 | 4 },
    { TradeReceivePhase_New, TradeReceivePhase_Run, TradeReceivePhase_Free, 1 | 4 },
};

int TradeSequence_Init(ApplicationManager *appMan, int *unused);

BOOL DoesMonSpeciesFlipsSprite(BoxPokemon *boxMon);

int TradeSequence_Exit(ApplicationManager *appMan, int *unused);

int TradeSequence_Main(ApplicationManager *appMan, int *state);

void TradeSequence_VBlankCallback(SysTask *unused, void *param);

PaletteShimmerEffect *PaletteShimmerEffect_New(BOOL *isAlive, int direction)
{
    PaletteShimmerEffect *shimmerEffect = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE, sizeof(PaletteShimmerEffect));

    *isAlive = 0;

    if (shimmerEffect) {
        NNSG2dPaletteData *plttData;
        void *rawPaletteBuffer;

        rawPaletteBuffer = Graphics_GetPlttData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 6, &plttData, HEAP_ID_TRADE_SEQUENCE);

        if (rawPaletteBuffer) {
            MI_CpuFill16(shimmerEffect->paletteBuffer, 0x0, 96);
            Heap_Free(rawPaletteBuffer);
        }

        shimmerEffect->dirty = 0;
        shimmerEffect->stopping = 0;
        shimmerEffect->spawnTimer = 0;
        shimmerEffect->activeSparkCount = 0;
        shimmerEffect->isAlive = isAlive;
        shimmerEffect->nextSparkSlot = 0;
        shimmerEffect->direction = direction;

        for (int i = 0; i < 8; i++) {
            shimmerEffect->sparkTasks[i] = NULL;
        }

        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, 16, 8);
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, 16, 8);

        shimmerEffect->vblankTask = SysTask_ExecuteAfterVBlank(PaletteShimmerEffect_VBlankTask, shimmerEffect, 20);

        if (shimmerEffect->vblankTask) {
            *(shimmerEffect->isAlive) = 1;
        }
    }

    return shimmerEffect;
}

void PaletteShimmerEffect_Stop(PaletteShimmerEffect *shimmerEffect)
{
    if (*(shimmerEffect->isAlive) == 1) {
        shimmerEffect->stopping = 1;
    }
}

void PaletteShimmerEffect_Free(PaletteShimmerEffect *shimmerEffect)
{
    if (*(shimmerEffect->isAlive) == 1) {
        for (int i = 0; i < 8; i++) {
            if (shimmerEffect->sparkTasks[i]) {
                PaletteShimmerEffect_FreeSpark(shimmerEffect, i);
            }
        }

        *(shimmerEffect->isAlive) = 0;
        SysTask_Done(shimmerEffect->vblankTask);
        Heap_Free(shimmerEffect);
    }
}

void PaletteShimmerEffect_VBlankTask(SysTask *task, void *param)
{
    PaletteShimmerEffect *shimmerEffect = param;

    if (shimmerEffect->stopping == 0) {
        if (--(shimmerEffect->spawnTimer) <= 0) {
            Sound_PlayEffect(SEQ_SE_DP_KOUKAN08_sseq);
            shimmerEffect->spawnTimer = 30;
            PaletteShimmerEffect_SpawnSpark(shimmerEffect);
        }

        if (shimmerEffect->dirty) {
            GX_BeginLoadBGExtPltt();
            GXS_BeginLoadBGExtPltt();

            DC_FlushRange(shimmerEffect->paletteBuffer, 96);
            GX_LoadBGExtPltt(shimmerEffect->paletteBuffer, 0x6000, 96);
            GXS_LoadBGExtPltt(shimmerEffect->paletteBuffer, 0x6000, 96);

            GX_EndLoadBGExtPltt();
            GXS_EndLoadBGExtPltt();

            shimmerEffect->dirty = 0;
        }
    } else {
        if (shimmerEffect->dirty) {
            GX_BeginLoadBGExtPltt();
            GXS_BeginLoadBGExtPltt();

            DC_FlushRange(shimmerEffect->paletteBuffer, 96);
            GX_LoadBGExtPltt(shimmerEffect->paletteBuffer, 0x6000, 96);
            GXS_LoadBGExtPltt(shimmerEffect->paletteBuffer, 0x6000, 96);

            GX_EndLoadBGExtPltt();
            GXS_EndLoadBGExtPltt();

            shimmerEffect->dirty = 0;
        }

        if (shimmerEffect->activeSparkCount == 0) {
            *(shimmerEffect->isAlive) = 0;
            Heap_Free(shimmerEffect);
            SysTask_Done(task);
        }
    }
}

void PaletteShimmerEffect_SetEntry(PaletteShimmerEffect *shimmerEffect, int clearIndex, int setIndex, int color)
{
    if ((clearIndex >= 0) && (clearIndex < 96)) {
        shimmerEffect->paletteBuffer[clearIndex] = 0x0;
    }

    if ((setIndex >= 0) && (setIndex < 96)) {
        shimmerEffect->paletteBuffer[setIndex] = color;
    }

    shimmerEffect->dirty = 1;
}

void PaletteShimmerEffect_SpawnSpark(PaletteShimmerEffect *shimmerEffect)
{
    if (shimmerEffect->sparkTasks[shimmerEffect->nextSparkSlot] == NULL) {
        PaletteShimmerSpark *spark = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE, sizeof(PaletteShimmerSpark));

        if (spark) {
            spark->shimmerEffect = shimmerEffect;

            if (shimmerEffect->direction == 1) {
                spark->paletteIndex = -1;
            } else {
                spark->paletteIndex = 15;
            }

            spark->frameCounter = 0;
            spark->framesPerStep = 2;
            spark->slotIndex = shimmerEffect->nextSparkSlot;
            spark->direction = shimmerEffect->direction;
            shimmerEffect->sparkTasks[shimmerEffect->nextSparkSlot] = SysTask_Start(PaletteShimmerEffect_SparkTask, spark, 10);

            if (shimmerEffect->sparkTasks[shimmerEffect->nextSparkSlot]) {
                shimmerEffect->activeSparkCount++;

                if (++(shimmerEffect->nextSparkSlot) >= 8) {
                    shimmerEffect->nextSparkSlot = 0;
                }
            } else {
                Heap_Free(spark);
            }
        }
    }
}

void PaletteShimmerEffect_FreeSpark(PaletteShimmerEffect *shimmerEffect, int slotIdx)
{
    if (shimmerEffect->sparkTasks[slotIdx]) {
        Heap_Free(SysTask_GetParam(shimmerEffect->sparkTasks[slotIdx]));
        SysTask_Done(shimmerEffect->sparkTasks[slotIdx]);
        shimmerEffect->sparkTasks[slotIdx] = NULL;
        shimmerEffect->activeSparkCount--;
    }
}

void PaletteShimmerEffect_SparkTask(SysTask *unused, void *param)
{
    PaletteShimmerSpark *spark = param;

    if (++(spark->frameCounter) >= spark->framesPerStep) {
        spark->frameCounter = 0;

        if (spark->direction == 1) {
            if (spark->paletteIndex + 1 >= 15) {
                PaletteShimmerEffect_SetEntry(spark->shimmerEffect, spark->paletteIndex, spark->paletteIndex + 1, 0x0);
                PaletteShimmerEffect_FreeSpark(spark->shimmerEffect, spark->slotIndex);
            } else {
                PaletteShimmerEffect_SetEntry(spark->shimmerEffect, spark->paletteIndex, spark->paletteIndex + 1, 0x7fff);
                spark->paletteIndex++;
            }
        } else {
            if (spark->paletteIndex < 0) {
                PaletteShimmerEffect_SetEntry(spark->shimmerEffect, spark->paletteIndex, spark->paletteIndex + 1, 0x0);
                PaletteShimmerEffect_FreeSpark(spark->shimmerEffect, spark->slotIndex);
            } else {
                PaletteShimmerEffect_SetEntry(spark->shimmerEffect, spark->paletteIndex + 1, spark->paletteIndex, 0x7fff);
                spark->paletteIndex--;
            }
        }
    }
}

BgScaleAnimation *BgScaleAnimation_New(BgConfig *bgConfig, fx32 currentScale, fx32 targetScale, fx32 rate, fx32 acceleration, int centerIndex, volatile BOOL *done)
{
    BgScaleAnimation *bgScaleAnim = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE, sizeof(BgScaleAnimation));

    *done = 1;

    if (bgScaleAnim) {
        bgScaleAnim->bgConfig = bgConfig;
        bgScaleAnim->currentScale = currentScale;
        bgScaleAnim->targetScale = targetScale;
        bgScaleAnim->rate = rate;
        bgScaleAnim->acceleration = acceleration;
        bgScaleAnim->direction = (currentScale < targetScale) ? 0 : 1;
        bgScaleAnim->centerIndex = centerIndex;
        bgScaleAnim->done = done;
        *done = 0;

        bgScaleAnim->task = SysTask_ExecuteOnVBlank(BgScaleAnimation_Task, bgScaleAnim, 0);

        if (bgScaleAnim->task) {
            (void)0;
        } else {
            *done = 1;
            Heap_Free(bgScaleAnim);
        }
    }

    return bgScaleAnim;
}

void BgScaleAnimation_Task(SysTask *task, void *param)
{
    BgScaleAnimation *bgScaleAnim = param;
    fx32 step;

    step = ((bgScaleAnim->currentScale * bgScaleAnim->rate) >> FX32_SHIFT) / 32;

    switch (bgScaleAnim->direction) {
    case 0:
        if ((bgScaleAnim->currentScale + step) < bgScaleAnim->targetScale) {
            bgScaleAnim->currentScale += step;
        } else {
            bgScaleAnim->currentScale = bgScaleAnim->targetScale;
            *(bgScaleAnim->done) = 1;
        }
        break;
    case 1:
        if ((bgScaleAnim->currentScale - step) > bgScaleAnim->targetScale) {
            bgScaleAnim->currentScale -= step;
        } else {
            bgScaleAnim->currentScale = bgScaleAnim->targetScale;
            *(bgScaleAnim->done) = 1;
        }
        break;
    }

    BgScaleAnimation_Apply(bgScaleAnim);

    if (*(bgScaleAnim->done)) {
        DeferredFree_Enqueue(bgScaleAnim);
        SysTask_Done(task);
    } else {
        bgScaleAnim->rate += bgScaleAnim->acceleration;
    }
}

void BgScaleAnimation_Apply(BgScaleAnimation *bgScaleAnim);

void TradeSequence_LoadPokemonBGTiles(TradeSequenceData *sequenceData, int pokemonIndex, u32 bgLayer, u32 paletteSlot, BOOL loadBothFrames);

void TradeSequence_LoadPokemonPlatform(TradeSequenceData *sequenceData, int pokemonIndex, u32 bgLayer, u32 paletteIdx, u32 tilemapX, u32 tilemapY);

void SpriteAnimResources_Load(SpriteAnimResources *animResources, u32 narcID, u32 cellMemberIdx, u32 animMemberIdx);

void SpriteAnimResources_Free(SpriteAnimResources *animResources);

void SpriteResourcesHeader_InitFromAnimResources(SpriteResourcesHeader *srHeader, SpriteAnimResources *animResources, NNSG2dImageProxy *imageProxy, NNSG2dImagePaletteProxy *paletteProxy, u32 priority);

Sprite *TradeSequence_AddSprite(TradeSequenceData *sequenceData, SpriteResourcesHeader *srHeader, u32 x, u32 y, u32 priority, int vramType);

BgConfig *TradeSequence_GetBgConfig(TradeSequenceData *sequenceData);

StringTemplate *TradeSequence_GetStrTemplate(TradeSequenceData *sequenceData);

MessageLoader *TradeSequence_GetMsgLoader(TradeSequenceData *sequenceData);

const BoxPokemon *TradeSequence_GetSendingPokemon(TradeSequenceData *sequenceData);

const BoxPokemon *TradeSequence_GetReceivingPokemon(TradeSequenceData *sequenceData);

enum TradeBackground TradeSequence_GetBackground(TradeSequenceData *sequenceData);

u16 TradeSequence_GetSendingSpecies(TradeSequenceData *sequenceData);

u16 TradeSequence_GetSendingForm(TradeSequenceData *sequenceData);

u16 TradeSequence_GetReceivingSpecies(TradeSequenceData *sequenceData);

u16 TradeSequence_GetReceivingForm(TradeSequenceData *sequenceData);

int TradeSequence_GetOptionsFrame(TradeSequenceData *sequenceData);

enum TradeType TradeSequence_GetTradeType(TradeSequenceData *sequenceData);

extern int sDeferredFreeCount;
extern void *sDeferredFreeQueue[32];

void DeferredFree_Init(void);

void DeferredFree_Flush(void);

void DeferredFree_Enqueue(void *param);

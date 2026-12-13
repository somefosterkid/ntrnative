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

PaletteShimmerEffect *PaletteShimmerEffect_New(BOOL *isAlive, int direction);

void PaletteShimmerEffect_Stop(PaletteShimmerEffect *shimmerEffect);

void PaletteShimmerEffect_Free(PaletteShimmerEffect *shimmerEffect);

void PaletteShimmerEffect_VBlankTask(SysTask *task, void *param);

void PaletteShimmerEffect_SetEntry(PaletteShimmerEffect *shimmerEffect, int clearIndex, int setIndex, int color);

void PaletteShimmerEffect_SpawnSpark(PaletteShimmerEffect *shimmerEffect);

void PaletteShimmerEffect_FreeSpark(PaletteShimmerEffect *shimmerEffect, int slotIdx);

void PaletteShimmerEffect_SparkTask(SysTask *unused, void *param);

BgScaleAnimation *BgScaleAnimation_New(BgConfig *bgConfig, fx32 currentScale, fx32 targetScale, fx32 rate, fx32 acceleration, int centerIndex, volatile BOOL *done);

void BgScaleAnimation_Task(SysTask *task, void *param);

void BgScaleAnimation_Apply(BgScaleAnimation *bgScaleAnim);

void TradeSequence_LoadPokemonBGTiles(TradeSequenceData *sequenceData, int pokemonIndex, u32 bgLayer, u32 paletteSlot, BOOL loadBothFrames);

void ov81_022386BC(TradeSequenceData *sequenceData, int pokemonIndex, u32 bgLayer, u32 paletteIdx, u32 tilemapX, u32 tilemapY)
{
    void *screenBuffer;
    NNSG2dScreenData *screenData;
    u32 narcMemberIdx;

    if (pokemonIndex == 0) {
        narcMemberIdx = 198;
    } else if (sequenceData->flipSprite) {
        narcMemberIdx = 199;
    } else {
        narcMemberIdx = 198;
    }

    screenBuffer = Graphics_GetScrnData(NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_BG, narcMemberIdx, FALSE, &screenData, HEAP_ID_TRADE_SEQUENCE);

    if (screenBuffer) {
        Bg_CopyToTilemapRect(sequenceData->bgConfig, bgLayer, tilemapX, tilemapY, 10, 10, screenData->rawData, 0, 0, 32, 32);
        Bg_ChangeTilemapRectPalette(sequenceData->bgConfig, bgLayer, tilemapX, tilemapY, 10, 10, paletteIdx);
        Heap_Free(screenBuffer);
    }
}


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

#if defined(SDK_PORT) || defined(NONMATCHING)
extern int sDeferredFreeCount __asm__("dp_plat_cutscenes_trade_sequence_main_sDeferredFreeCount");
#else
extern int sDeferredFreeCount;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern void *sDeferredFreeQueue[32] __asm__("dp_plat_cutscenes_trade_sequence_main_sDeferredFreeQueue");
#else
extern void *sDeferredFreeQueue[32];
#endif

void DeferredFree_Init(void);

void DeferredFree_Flush(void);

void DeferredFree_Enqueue(void *param);

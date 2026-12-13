// TradeReceivePhase_InitGraphics: the trade sequence's receive screen: banks, backgrounds, the message window, the ball's
// 3D scene and the sprite. Stands for arm9/overlays/81/asm/TradeReceivePhase_InitGraphics.s. From the asm and Platinum's
// receive_phase.c; the struct is the decomp's D/P one (its animation frames are 2 bytes, Platinum's 4).
#include <nitro.h>

#include "constants/heap.h"
#include "constants/narc.h"
#include "cutscenes/trade_sequence/3d_scene.h"
#include "cutscenes/trade_sequence/main.h"
#include "struct_defs/sprite_animation_frame.h"

#include "bg_window.h"
#include "graphics.h"
#include "gx_layers.h"
#include "message.h"
#include "narc.h"
#include "pokemon_sprite.h"
#include "screen_fade.h"
#include "sprite.h"
#include "string_gf.h"
#include "sys_task.h"

#include "notwin/ov81_0223C854.h"

void GfGfxLoader_LoadCharData(enum NarcID narcID, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 offset, u32 size, BOOL compressed, u32 heapID);
void GfGfxLoader_LoadScrnData(enum NarcID narcID, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 offset, u32 size, BOOL compressed, u32 heapID);
void TradeReceivePhase_CreateBallSprites(TradeReceivePhase *trPhase);
void TradeReceivePhase_Init3DScene(TradeReceivePhase *trPhase);
PokemonSprite *ov81_0223CB90(TradeReceivePhase *trPhase);
extern const VecFx16 ov81_0223D314; // the ball's first rotation
extern GraphicsModes ov81_0223D32C;
extern BgTemplate ov81_0223D33C;
extern BgTemplate ov81_0223D358;
extern GXBanks ov81_0223D374;
void AddWindowParameterized(BgConfig *bgConfig, Window *window, u8 bgLayer, u8 tilemapLeft, u8 tilemapTop, u8 width, u8 height, u8 palette, u16 baseTile);
void BG_FillCharDataRange(BgConfig *bgConfig, u32 bgLayer, u32 fillVal, u32 numTiles, u32 offset);
void BeginNormalPaletteFade(enum FadeMode mode, enum FadeType typeMain, enum FadeType typeSub, u16 color, int steps, int framesPerStep, enum HeapID heapID);
void BgCommitTilemapBufferToVram(BgConfig *bgConfig, u8 bgLayer);
void FillBgTilemapRect(BgConfig *bgConfig, u8 bgLayer, u16 fillVal, u8 x, u8 y, u8 width, u8 height, u8 palette);
void FillWindowPixelBuffer(Window *window, u8 val);
void GfGfxLoader_GXLoadPal(enum NarcID narcID, u32 narcMemberIdx, enum PaletteLoadLocation loadLocation, u32 palOffset, u32 size, enum HeapID heapID);
void GfGfx_EngineATogglePlanes(u32 layerMask, int enable);
void GfGfx_EngineBTogglePlanes(u32 layerMask, int enable);
void GfGfx_SetBanks(const GXBanks *banks);
void InitBgFromTemplate(BgConfig *bgConfig, u8 bgLayer, const BgTemplate *bgTemplate, u8 bgType);
void SetBothScreensModesAndDisable(const GraphicsModes *graphicsModes);
void sub_0200CD68(BgConfig *bgConfig, u32 bgLayer, u32 tileOffset, u32 palOffset, u8 messageBoxFrame, u32 heapID);


int TradeReceivePhase_InitGraphics(TradeReceivePhase *trPhase, int *unused)
{
    VecFx16 rotation;

    GfGfx_SetBanks(&ov81_0223D374);
    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
    SetBothScreensModesAndDisable(&ov81_0223D32C);
    InitBgFromTemplate(trPhase->bgConfig, 1, &ov81_0223D33C, 0);
    InitBgFromTemplate(trPhase->bgConfig, 2, &ov81_0223D358, 0);
    GfGfx_EngineATogglePlanes(1, 1);
    G2_SetBG0Priority(1);
    BG_FillCharDataRange(trPhase->bgConfig, 1, 0, 1, 0);
    FillBgTilemapRect(trPhase->bgConfig, 1, 0, 0, 0, 0x20, 0x20, 0);
    sub_0200CD68(trPhase->bgConfig, 1, 0x6D, 2, TradeSequence_GetOptionsFrame(trPhase->sequenceData), 0x3A);
    AddWindowParameterized(trPhase->bgConfig, &trPhase->window, 1, 2, 0x13, 0x1B, 4, 1, 1);
    FillWindowPixelBuffer(&trPhase->window, 0xF);
    GfGfxLoader_GXLoadPal(NARC_INDEX_GRAPHIC__PL_FONT, 7, PAL_LOAD_MAIN_BG, 0x20, 0x20, HEAP_ID_58);
    BgCommitTilemapBufferToVram(trPhase->bgConfig, 1);
    GfGfxLoader_LoadCharData(0x5D, 0x16, trPhase->bgConfig, 2, 0, 0, 1, 0x3A);
    GfGfxLoader_LoadScrnData(0x5D, 0x15, trPhase->bgConfig, 2, 0, 0, 1, 0x3A);
    GfGfxLoader_GXLoadPal(NARC_INDEX_GRAPHIC__DEMO_TRADE, 0x17, PAL_LOAD_MAIN_BG, 0, 0x20, HEAP_ID_58);
    TradeReceivePhase_Init3DScene(trPhase);
    trPhase->scene = Trade3DScene_New(1, 0, 0, 0);
    trPhase->pokemonSprite = ov81_0223CB90(trPhase);
    PokemonSprite_SetAttribute(trPhase->pokemonSprite, MON_SPRITE_HIDE, 1);
    trPhase->model = Trade3DModel_Load(trPhase->scene, 0, 0x5D, 0x1B, 0, 0x13000, 0x78000, 0);
    rotation = ov81_0223D314;
    Trade3DModel_SetRotation(trPhase->model, &rotation);
    TradeReceivePhase_CreateBallSprites(trPhase);
    GfGfx_EngineATogglePlanes(0x10, 1);
    GfGfx_EngineBTogglePlanes(0x10, 1);
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, GX_BLEND_PLANEMASK_BG2, 16, 0);
    BeginNormalPaletteFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, 0, 0x10, 1, HEAP_ID_58);
    return 1;
}

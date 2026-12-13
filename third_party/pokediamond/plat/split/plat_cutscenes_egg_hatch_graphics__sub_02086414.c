#include "cutscenes/egg_hatch/graphics.h"

#include <nitro.h>

#include "constants/heap.h"
#include "constants/narc.h"

#include "struct_defs/sprite_animation_frame.h"

#include "bg_window.h"
#include "camera.h"
#include "font.h"
#include "g3d_pipeline.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "text.h"
#include "unk_0202419C.h"
#include "vram_transfer.h"

#include "res/fonts/pl_font.naix"
#include "res/graphics/egg_hatch/egg_graphics.naix"
#include "res/graphics/poketch/poketch.naix"
#include "res/text/bank/egg_hatch.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define ID_EGG_CHAR 20000
#define ID_EGG_PLTT 20001
#define ID_EGG_CELL 20002
#define ID_EGG_ANIM 20003
#define ID_BAR_CHAR 25000
#define ID_BAR_PLTT 25001
#define ID_BAR_CELL 25002
#define ID_BAR_ANIM 25003

void G3DPipelineCallback(void);
u32 AllocTexVram(u32 size, BOOL is4x4comp);
u32 AllocPaletteVram(u32 size, BOOL is4pltt);
ParticleSystem *NewParticleSystem(enum HeapID heapID);
ParticleSystem *CreateParticleSystem(enum HeapID heapID, int narcID, int narcMemberIdx);
void SetSPLEmitterPos(SPLEmitter *emitter);

void EggHatch_InitGraphicsPlane(void)
{
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();

    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
}

void EggHatch_SetBlendAlphas(void)
{
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, 11, 7);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, 7, 8);
}

G3DPipelineBuffers *EggHatch_InitG3DPipeline(void)
{
    return G3DPipeline_Init(HEAP_ID_EGG_HATCH, TEXTURE_VRAM_SIZE_256K, PALETTE_VRAM_SIZE_32K, G3DPipelineCallback);
}

void G3DPipelineCallback(void)
{
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, TRUE);

    G2_SetBG0Priority(1);
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(TRUE);
    G3X_AlphaTest(FALSE, 0);
    G3X_AlphaBlend(TRUE);
    G3X_EdgeMarking(FALSE);
    G3X_SetFog(FALSE, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
    G3X_SetClearColor(COLOR_BLACK, 0, G3X_DEPTH_MAX, 63, FALSE);
    G3_ViewPort(0, 0, HW_LCD_WIDTH - 1, HW_LCD_HEIGHT - 1);
}

void EggHatch_ZeroParticleSystem(void)
{
    NNSGfdTexKey texKey = NNS_GfdAllocTexVram(0x8000, FALSE, 0);
    NNSGfdPlttKey plttKey = NNS_GfdAllocPlttVram(0x80, FALSE, 0);

    GF_ASSERT(texKey != NNS_GFD_ALLOC_ERROR_TEXKEY);
    GF_ASSERT(plttKey != NNS_GFD_ALLOC_ERROR_PLTTKEY);

    NNS_GfdGetTexKeyAddr(texKey);
    NNS_GfdGetPlttKeyAddr(plttKey);

    ParticleSystem_ZeroAll();
}

void EggHatch_InitBackgrounds(BgConfig *bgConfig);

void EggHatch_VBlankCallback(void *arg);

void EggHatchParticleSystem_Update(void);

void EggHatch_FadeIn(void);

void EggHatch_FadeOut(void);

void EggHatch_LoadMessageBoxGraphics(BgConfig *bgConfig, PaletteData *plttData, int frame);

void EggHatch_CreateMessageWindow(BgConfig *bgConfig, Window *window, enum BgLayer bgLayer, int tilemapTop, int tilemapLeft, int width, int height, int baseTile, int palette);

int EggHatch_PrintMessage(Window *window, int entryID, Pokemon *mon, int renderDelay);

void EggHatch_CreateYesNoMenu(EggHatchCutscene *eggHatch, BgConfig *bgConfig, Window *window, int bgLayer, int tilemapLeft, int tilemapTop, int width, int height, int baseTile, int palette);

void EggHatch_FreeMenu(EggHatchCutscene *eggHatch);

void EggHatch_FreeWindow(Window *window);

void EggHatch_LoadMainBackground(BgConfig *bgConfig, PaletteData *plttData);

void EggHatch_LoadSubScreenBackground(BgConfig *bgConfig, PaletteData *plttData);

u32 AllocTexVram(u32 size, BOOL is4x4Comp);

u32 AllocPaletteVram(u32 size, BOOL is4Pltt);

ParticleSystem *NewParticleSystem(enum HeapID heapID);

ParticleSystem *CreateParticleSystem(enum HeapID heapID, int narcID, int narcMemberIdx);

void EggHatchParticleSystem_FreeParticleSystem(ParticleSystem *ps);

void SetSPLEmitterPos(SPLEmitter *emitter);

EggHatchParticleSystem *EggHatchParticleSystem_New(EggHatchParticleSystemArgs *args);

void EggHatchParticleSystem_CreateEmitter(EggHatchParticleSystem *eps, int resourceID);

BOOL EggHatchParticleSystem_EmittersActive(EggHatchParticleSystem *eps);

void EggHatchParticleSystem_Free(EggHatchParticleSystem *eps);

void EggHatch_LoadSpriteResources(EggHatchCutscene *eggHatch);

void EggHatch_CreateSprites(EggHatchCutscene *eggHatch);

extern const s16 sXOffsets[][10];
extern const s16 sYOffsets[][10];
extern const f32 sXScales[][10];
extern const f32 sYScales[][10];

BOOL IncrementShakeAnimation(EggHatchCutscene *eggHatch, enum EggHatchShakeAnimID idx);

int EggHatch_ShakeEgg(EggHatchCutscene *eggHatch, enum EggHatchShakeAnimID idx);

void EggHatch_DeleteSprites(EggHatchCutscene *eggHatch);

void EggHatch_InitSpriteSystem(EggHatchGraphics *graphics);

void EggHatch_FreeSpriteSystem(EggHatchGraphics *eggHatch);

void EggHatch_CreateMonSprite(EggHatchCutscene *eggHatch);

void EggHatch_PlayMonAnim(EggHatchCutscene *eggHatch);

void EggHatch_DeleteMonSprite(EggHatchCutscene *eggHatch);

void EggHatch_HideMonSprite(EggHatchCutscene *eggHatch, BOOL hide);

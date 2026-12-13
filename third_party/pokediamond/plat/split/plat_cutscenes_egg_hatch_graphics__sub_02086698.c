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

void EggHatch_InitGraphicsPlane(void);

void EggHatch_SetBlendAlphas(void);

G3DPipelineBuffers *EggHatch_InitG3DPipeline(void);

void G3DPipelineCallback(void);

void EggHatch_ZeroParticleSystem(void);

void EggHatch_InitBackgrounds(BgConfig *bgConfig);

void EggHatch_VBlankCallback(void *arg);

void EggHatchParticleSystem_Update(void)
{
    G3_ResetG3X();

    if (ParticleSystem_DrawAll() > 0) {
        G3_ResetG3X();
        NNS_G2dSetupSoftwareSpriteCamera();
    }

    ParticleSystem_UpdateAll();
    G3_RequestSwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
}

void EggHatch_FadeIn(void)
{
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_EGG_HATCH);
}

void EggHatch_FadeOut(void)
{
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_EGG_HATCH);
}

void EggHatch_LoadMessageBoxGraphics(BgConfig *bgConfig, PaletteData *plttData, int frame)
{
    LoadMessageBoxGraphics(bgConfig, BG_LAYER_MAIN_1, BASE_TILE_OFFSET, 15, frame, HEAP_ID_EGG_HATCH);
    PaletteData_LoadBufferFromFileStart(plttData, NARC_INDEX_GRAPHIC__PL_WINFRAME, GetMessageBoxPaletteNARCMember(frame), HEAP_ID_EGG_HATCH, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(12));
    LoadStandardWindowGraphics(bgConfig, BG_LAYER_MAIN_1, BASE_TILE_OFFSET + SCROLLING_MESSAGE_BOX_TILE_COUNT, 13, STANDARD_WINDOW_SYSTEM, HEAP_ID_EGG_HATCH);
    PaletteData_LoadBufferFromFileStart(plttData, NARC_INDEX_GRAPHIC__PL_WINFRAME, GetStandardWindowPaletteNARCMember(), HEAP_ID_EGG_HATCH, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(13));
    PaletteData_LoadBufferFromFileStart(plttData, NARC_INDEX_GRAPHIC__PL_FONT, screen_indicators_NCLR, HEAP_ID_EGG_HATCH, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(14));
}

void EggHatch_CreateMessageWindow(BgConfig *bgConfig, Window *window, enum BgLayer bgLayer, int tilemapTop, int tilemapLeft, int width, int height, int baseTile, int palette)
{
    Window_Init(window);
    Window_Add(bgConfig, window, bgLayer, tilemapTop, tilemapLeft, width, height, palette, baseTile);
    Window_DrawMessageBoxWithScrollCursor(window, TRUE, BASE_TILE_OFFSET, 12);
    Window_FillTilemap(window, 15);
    Window_CopyToVRAM(window);
}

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

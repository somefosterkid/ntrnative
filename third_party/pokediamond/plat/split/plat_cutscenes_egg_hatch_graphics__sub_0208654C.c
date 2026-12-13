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

#define ID_EGG_CHAR 20000
#define ID_EGG_PLTT 20001
#define ID_EGG_CELL 20002
#define ID_EGG_ANIM 20003
#define ID_BAR_CHAR 25000
#define ID_BAR_PLTT 25001
#define ID_BAR_CELL 25002
#define ID_BAR_ANIM 25003

static void G3DPipelineCallback(void);
static u32 AllocTexVram(u32 size, BOOL is4x4comp);
static u32 AllocPaletteVram(u32 size, BOOL is4pltt);
static ParticleSystem *NewParticleSystem(enum HeapID heapID);
static ParticleSystem *CreateParticleSystem(enum HeapID heapID, int narcID, int narcMemberIdx);
static void SetSPLEmitterPos(SPLEmitter *emitter);

void EggHatch_InitGraphicsPlane(void);

void EggHatch_SetBlendAlphas(void);

G3DPipelineBuffers *EggHatch_InitG3DPipeline(void);

void G3DPipelineCallback(void);

void EggHatch_ZeroParticleSystem(void);

void EggHatch_InitBackgrounds(BgConfig *bgConfig)
{
    GXLayers_DisableEngineALayers();

    GXBanks gxBanks = {
        GX_VRAM_BG_128_A,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_32_H,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_64_E,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_01_BC,
        GX_VRAM_TEXPLTT_01_FG
    };

    GXLayers_SetBanks(&gxBanks);

    MI_CpuClear32((void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClear32((void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClear32((void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClear32((void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);

    GraphicsModes grapicsModes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_3D
    };

    SetAllGraphicsModes(&grapicsModes);

    BgTemplate bgTemplates[] = {
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x0000,
            .charBase = GX_BG_CHARBASE_0x04000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x2000,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x1000,
            .charBase = GX_BG_CHARBASE_0x0c000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x1000,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x3000,
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        },
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &bgTemplates[0], BG_TYPE_STATIC);
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &bgTemplates[1], BG_TYPE_STATIC);
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_3, &bgTemplates[2], BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_1);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_2);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_3);

    G2_SetBG0Priority(1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, TRUE);

    GXLayers_TurnBothDispOn();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);

    BgTemplate subBgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x6800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_0, &subBgTemplate, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_0);
}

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

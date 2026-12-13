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

void EggHatch_InitBackgrounds(BgConfig *bgConfig);

void EggHatch_VBlankCallback(void *arg);

void EggHatchParticleSystem_Update(void);

void EggHatch_FadeIn(void);

void EggHatch_FadeOut(void);

void EggHatch_LoadMessageBoxGraphics(BgConfig *bgConfig, PaletteData *plttData, int frame);

void EggHatch_CreateMessageWindow(BgConfig *bgConfig, Window *window, enum BgLayer bgLayer, int tilemapTop, int tilemapLeft, int width, int height, int baseTile, int palette);

int EggHatch_PrintMessage(Window *window, int entryID, Pokemon *mon, int renderDelay)
{
    Window_FillTilemap(window, 15);

    MessageLoader *loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x13f, HEAP_ID_EGG_HATCH);
    StringTemplate *strTemplate = StringTemplate_Default(HEAP_ID_EGG_HATCH);
    String *fmtStr = MessageLoader_GetNewString(loader, entryID);
    String *displayStr = String_Init(255, HEAP_ID_EGG_HATCH);
    BoxPokemon *boxMon = Pokemon_GetBoxPokemon(mon);

    BufferBoxMonSpeciesName(strTemplate, 0, boxMon);
    StringTemplate_Format(strTemplate, displayStr, fmtStr);

    int printerID = Text_AddPrinterWithParams(window, FONT_MESSAGE, displayStr, 0, 0, renderDelay, NULL);

    MessageLoader_Free(loader);
    String_Free(displayStr);
    String_Free(fmtStr);
    StringTemplate_Free(strTemplate);

    return printerID;
}

void EggHatch_CreateYesNoMenu(EggHatchCutscene *eggHatch, BgConfig *bgConfig, Window *window, int bgLayer, int tilemapLeft, int tilemapTop, int width, int height, int baseTile, int palette)
{
    Window_Init(window);
    Window_Add(bgConfig, window, bgLayer, tilemapLeft, tilemapTop, width, height, palette, baseTile);

    eggHatch->graphics.strList = StringList_New(2, HEAP_ID_EGG_HATCH);

    MessageLoader *loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x13f, HEAP_ID_EGG_HATCH);

    for (int i = 0; i < 2; i++) {
        String *string = MessageLoader_GetNewString(loader, EggHatch_Text_Yes + i);
        StringList_AddFromString(eggHatch->graphics.strList, string, i);
        String_Free(string);
    }

    MessageLoader_Free(loader);

    MenuTemplate menuTemplate;
    menuTemplate.choices = eggHatch->graphics.strList;
    menuTemplate.fontID = FONT_SYSTEM;
    menuTemplate.window = window;
    menuTemplate.xSize = 1;
    menuTemplate.ySize = 2;
    menuTemplate.lineSpacing = 0;
    menuTemplate.suppressCursor = FALSE;
    menuTemplate.loopAround = TRUE;

    Window_DrawStandardFrame(window, TRUE, BASE_TILE_OFFSET + SCROLLING_MESSAGE_BOX_TILE_COUNT, 13);
    eggHatch->graphics.yesNoMenu = Menu_NewAndCopyToVRAM(&menuTemplate, 8, 0, 0, HEAP_ID_EGG_HATCH, PAD_BUTTON_B);
}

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

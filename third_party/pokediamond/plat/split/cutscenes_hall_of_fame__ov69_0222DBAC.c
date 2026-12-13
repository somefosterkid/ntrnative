#define BgConfig_New BgConfig_Alloc
#define Bg_CopyTilemapBufferToVRAM BgCommitTilemapBufferToVram
#define Bg_FillTilemapRect FillBgTilemapRect
#define Bg_FillTilesRange BG_FillCharDataRange
#define Bg_InitFromTemplate InitBgFromTemplate
#define GXLayers_SetBanks GfGfx_SetBanks
#define Graphics_LoadPalette GfGfxLoader_GXLoadPal
#define Graphics_LoadTilemapToBgLayer GfGfxLoader_LoadScrnData
#define Graphics_LoadTilesToBgLayer GfGfxLoader_LoadCharData
#define SetAllGraphicsModes SetBothScreensModesAndDisable
#define Window_Add AddWindowParameterized
#define Window_FillTilemap FillWindowPixelBuffer
#define Window_LoadTiles CopyWindowPixelsToVram_TextMode
#define Window_PutToTilemap PutWindowTilemap
#include "pch/global_pch.h"
#define DP_SPRITE_ANIM_FRAME
#include "cutscenes/hall_of_fame.h"

#include <nitro.h>

#include "constants/versions.h"

#include "struct_defs/hall_of_fame_display_data.h"
#include "struct_defs/sprite_animation_frame.h"

#include "bg_window.h"
#include "camera.h"
#include "character_sprite.h"
#include "enums.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "party.h"
#include "play_time.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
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
#include "text.h"
#include "trainer_info.h"

#include "res/text/bank/hall_of_fame.h"

#define ROW_HEIGHT 16
#define POKEMON_TEXT_Y_OFFSET 8 // D/P: rows start 8 px lower than in Platinum, and the rows after the welcome line one row lower

#define POKEMON_FRAME_WIDTH  96
#define POKEMON_FRAME_HEIGHT 128
#define PLAYER_FRAME_HEIGHT  144

#define VIEWPORT_X_MIN 0
#define VIEWPORT_X_MAX 255
#define VIEWPORT_Y_MIN 0
#define VIEWPORT_Y_MAX 191

#define NUM_CONFETTI 48

#define MAX_SPOTLIGHT_TASKS 8

typedef struct HallOfFameMovement {
    fx32 start;
    fx32 stepSize;
    fx32 end;
    int numSteps;
    BOOL done;
} HallOfFameMovement;

typedef struct HallOfFameMan {
    int state;
    int monCount;
    int delay;
    HallOfFameDisplayData *displayData;
    BgConfig *bgConfig;
    Window window;
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    Sprite *monSprites[MAX_PARTY_SIZE];
    Sprite *sprite;
    void *unk_1D0;
    void *unk_1D4;
    SpriteAnimFrame animFrames[MAX_PARTY_SIZE][MAX_ANIMATION_FRAMES];
    // D/P: no forms[MAX_PARTY_SIZE]
    int slotIndexes[MAX_PARTY_SIZE];
    int species[MAX_PARTY_SIZE];
    u8 unk_310[6400];
    Camera *camera;
    VecFx32 position;
    CameraAngle cameraAngle;
    SysTask *task_1C28;
    SysTask *taskSpotlights;
    SysTask *taskConfetti;
    SysTask *tasks[4];
    StringTemplate *strTemplate;
    String *string_1C30;
    String *string_1C4C;
    MessageLoader *msgLoaderHallOfFame;
    // D/P: no NARC *narc (resources load straight from the NARC)
} HallOfFameMan;

typedef struct HallOfFameConfetti {
    int color;
    int unk_04;
    VecFx16 unk_08[4];
    VecFx16 unk_20;
    VecFx16 unk_26;
    MtxFx44 pDst;
    BOOL unk_6C;
} HallOfFameConfetti;

typedef struct HallOfFameConfettiAnimation {
    BOOL active;
    volatile BOOL unk_04;
    HallOfFameConfetti confetti[48];
    GXDLInfo info;
    u32 unk_151C[7680];
    u32 unk_8D1C;
    int unk_8D20;
    MtxFx44 pDst;
} HallOfFameConfettiAnimation;

typedef struct HallOfFameTask {
    void *data;
    SysTask **task;
} HallOfFameTask;

typedef struct HallOfFamePokemonSprite {
    HallOfFameTask hallOfFameTask;
    Sprite *sprite;
    VecFx32 position;
    HallOfFameMovement movement;
} HallOfFamePokemonSprite;

typedef struct HallOfFamePlayerSprite {
    HallOfFameTask hallOfFameTask;
    Sprite *sprite;
    VecFx32 position;
    HallOfFameMovement movement;
} HallOfFamePlayerSprite;

typedef struct HallOfFameFrameSliderHorizontal {
    HallOfFameTask hallOfFameTask;
    HallOfFameMovement movement;
} HallOfFameFrameSliderHorizontal;

typedef struct HallOfFameFrameSliderVertical {
    HallOfFameTask hallOfFameTask;
    HallOfFameMovement movement;
    int left;
    int right;
    int height;
} HallOfFameFrameSliderVertical;

typedef struct HallOfFameFrameExpander {
    HallOfFameTask hallOfFameTask;
    HallOfFameMovement movementLeft;
    HallOfFameMovement movementRight;
    int top;
    int bottom;
} HallOfFameFrameExpander;

typedef struct HallOfFameSliderToBlack {
    HallOfFameTask hallOfFameTask;
    HallOfFameMovement movementTop;
    HallOfFameMovement movementBottom;
    int left;
    int right;
} HallOfFameSliderToBlack;

typedef struct HallOfFamePokemonAnimation {
    HallOfFameTask hallOfFameTask;
    Sprite *sprite;
    const SpriteAnimFrame *animFrame;
    PokemonSpriteTaskAnim anim;
    NNSG2dImageProxy imageProxies[2];
    BOOL playCry;
    int species;
} HallOfFamePokemonAnimation;

typedef struct HallOfFamePokemonTextAdder {
    HallOfFameTask hallOfFameTask;
    HallOfFameMan *hallOfFameMan;
    BgConfig *bgConfig;
    Window *window;
    StringTemplate *strTemplate;
    String *string_18;
    String *string_1C;
    MessageLoader *msgLoader;
    Pokemon *mon;
    const TrainerInfo *trainerInfo;
    int xPosition;
    int delay;
    int state;
} HallOfFamePokemonTextAdder;

typedef struct HallOfFamePokemonTextRemover {
    HallOfFameTask hallOfFameTask;
    HallOfFameMan *hallOfFameMan;
    BgConfig *bgConfig;
    Window *window;
    HallOfFameMovement movement;
    int state;
    int bgLayer;
} HallOfFamePokemonTextRemover;

typedef struct HallOfFamePartySprites {
    HallOfFameTask hallOfFameTask;
    Sprite **sprites;
    HallOfFameMan *hallOfFameMan;
    int monIndex;
    int monCount;
    int delay;
    HallOfFameMovement movements[6];
    VecFx32 positions[6];
} HallOfFamePartySprites;

typedef struct HallOfFameSpotlights {
    GXDLInfo info;
    u32 ptr[512];
    u32 ptrSize;
    SysTask *tasks[MAX_SPOTLIGHT_TASKS];
    SysTask *task;
    int taskID;
    HallOfFameMan *hallOfFameMan;
} HallOfFameSpotlights;

typedef struct {
    GXDLInfo *info;
    u32 unk_04[512];
    u32 unk_804;
    fx32 unk_808;
    fx32 unk_80C;
    int color;
    int unk_814;
    fx16 unk_818;
    VecFx16 unk_81A;
    VecFx16 unk_820;
    VecFx16 unk_826;
    VecFx16 unk_82C;
    HallOfFameMan *hallOfFameMan;
} UnkStruct_ov86_0223CAE4;

void inline inline_ov86_0223CB74(UnkStruct_ov86_0223CAE4 *wk);
BOOL HallOfFame_State_FadeIn(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_FadeOut(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_ShowIndividualPokemon(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_ShowPartyAndPlayer(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_WipeToBlack(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_IsSysTaskDone(HallOfFameMan *hallOfFameMan, int taskID);
void ov86_0223B6CC(SysTask *task, void *data);
SysTask *HallOfFame_ExecuteSysTaskOnVBlank(SysTaskFunc callback, void *param, int priority);
void ov69_0222DBAC(HallOfFameMan *hallOfFameMan);
void ov86_0223B8C4(HallOfFameMan *hallOfFameMan);
void ov86_0223B900(HallOfFameMan *hallOfFameMan);
void HallOfFame_InitCamera(HallOfFameMan *hallOfFameMan);
void HallOfFame_DeleteCamera(HallOfFameMan *hallOfFameMan);
void ov86_0223BA44(HallOfFameMan *hallOfFameMan);
void ov86_0223BAC8(HallOfFameMan *hallOfFameMan, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank, NARC *narc);
void HallOfFame_DeleteSprites(HallOfFameMan *hallOfFameMan);
void HallOfFame_ShowPokemonSprite(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_SlideInPokemonSprite(SysTask *task, void *data);
void HallOfFame_ShowPlayerSprite(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_SlideInPlayerSprite(SysTask *task, void *data);
void HallOfFame_SlideFrameHorizontal(SysTask *task, void *data);
void HallOfFame_SlideFrameVertical(SysTask *task, void *data);
void HallOfFame_ExpandFrameHorizontal(SysTask *task, void *data);
void HallOfFame_SlideToBlack(SysTask *task, void *data);
void HallOfFame_ShowPokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_RemovePokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_ShowPlayerFrame(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_ExpandFrame(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_WipeToBlack(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_InitPokemonAnimation(HallOfFameMan *hallOfFameMan, int monIndex, BOOL playCry, int taskID);
void HallOfFame_PlayPokemonAnimation(SysTask *task, void *data);
u32 sub_02005578(u16 species); // D/P: 1-arg cry (no form)
void HallOfFame_ShowPokemonText(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_PrintPokemonText(SysTask *task, void *data);
void HallOfFame_RemovePokemonText(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_SlideOutPokemonText(SysTask *task, void *data);
void HallOfFame_ShowPlayerText(HallOfFameMan *hallOfFameMan);
void HallOfFame_ShowPartySprites(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_SlideInPartySprites(SysTask *task, void *data);
SysTask *HallOfFame_InitSpotlightsTask(HallOfFameMan *hallOfFameMan);
void ov86_0223CA10(SysTask *task, void *data);
void ov86_0223CA64(SysTask *task, void *data);
void ov86_0223CAA0(SysTask *task, fx16 param1, fx32 param2);
void Task_RegisterHallOfFame_SpotlightInstance(SysTask *task, void *data);
void ov86_0223CD00(SysTask *task);
void HallOfFame_FreeSpotlightTasks(SysTask *task);
BOOL ov86_0223CD80(void);
SysTask *HallOfFame_InitConfettiTask(HallOfFameMan *hallOfFameMan);
void HallOfFame_SysTaskDone(SysTask *task);
void HallOfFame_SetConfettiActive(SysTask *task);
void HallOfFame_DoConfettiAnimation(SysTask *task, void *data);
void ov86_0223D220(SysTask *task);
void HallOfFameMovement_Init(HallOfFameMovement *movement, fx32 start, fx32 end, int numSteps);
fx32 HallOfFameMovement_Run(HallOfFameMovement *movement);
BOOL HallOfFameMovement_IsDone(HallOfFameMovement *movement);
int HallOfFame_GetMetStringIndex(HallOfFameMan *hallOfFameMan, Pokemon *mon, const TrainerInfo *trainerInfo);
SysTask *ov86_0223CAE4(HallOfFameSpotlights *spotlights, fx16 param1, fx32 param2, int taskID);

BOOL HOF_OverlayInit(ApplicationManager *appMan, int *state);

BOOL HOF_OverlayTeardown(ApplicationManager *appMan, int *state);

BOOL HallOfFameManager_Main(ApplicationManager *appMan, int *state);

BOOL HallOfFame_State_FadeIn(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_FadeOut(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_ShowIndividualPokemon(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_ShowPartyAndPlayer(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_WipeToBlack(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_IsSysTaskDone(HallOfFameMan *hallOfFameMan, int taskID);

void ov86_0223B6CC(SysTask *task, void *data);

SysTask *HallOfFame_ExecuteSysTaskOnVBlank(SysTaskFunc callback, void *param, int priority);

void ov69_0222DBAC(HallOfFameMan *hallOfFameMan)
{
    static const GXBanks v1 = {
        GX_VRAM_BG_128_B,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_64_E,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_0_A,
        GX_VRAM_TEXPLTT_01_FG
    };
    static const GraphicsModes graphicsModes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_3D
    };
    static const BgTemplate v3 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x1000,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x512,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe000,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    static const BgTemplate v4 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x18000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    static const BgTemplate v5 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x18000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    hallOfFameMan->bgConfig = BgConfig_New(HEAP_ID_HALL_OF_FAME);

    GXLayers_SetBanks(&v1);
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);

    SetAllGraphicsModes(&graphicsModes);
    Bg_InitFromTemplate(hallOfFameMan->bgConfig, BG_LAYER_MAIN_1, &v3, 0);
    Bg_InitFromTemplate(hallOfFameMan->bgConfig, BG_LAYER_MAIN_2, &v4, 0);
    Bg_InitFromTemplate(hallOfFameMan->bgConfig, BG_LAYER_MAIN_3, &v5, 0);
    Bg_FillTilesRange(hallOfFameMan->bgConfig, BG_LAYER_MAIN_1, 0x0, 1, 0);
    Bg_FillTilemapRect(hallOfFameMan->bgConfig, BG_LAYER_MAIN_1, 0x0, 0, 0, 32, 32, 0);
    Window_Add(hallOfFameMan->bgConfig, &(hallOfFameMan->window), BG_LAYER_MAIN_1, 0, 0, 32, 24, 1, 1);
    Window_FillTilemap(&(hallOfFameMan->window), 0);
    Window_LoadTiles(&(hallOfFameMan->window));
    Window_PutToTilemap(&hallOfFameMan->window);

    // D/P: loads each resource straight from the NARC instead of an opened NARC

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DENDOU_DEMO, 3, hallOfFameMan->bgConfig, BG_LAYER_MAIN_3, 0, 0, TRUE, HEAP_ID_HALL_OF_FAME);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__DENDOU_DEMO, 0, hallOfFameMan->bgConfig, BG_LAYER_MAIN_3, 0, 0, TRUE, HEAP_ID_HALL_OF_FAME);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__DENDOU_DEMO, 4, 0, 0, 0x60, HEAP_ID_HALL_OF_FAME);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__DENDOU_DEMO, 2, hallOfFameMan->bgConfig, BG_LAYER_MAIN_2, 0, 0, TRUE, HEAP_ID_HALL_OF_FAME);
    Bg_CopyTilemapBufferToVRAM(hallOfFameMan->bgConfig, 1);

    G2_SetWnd0Position(0, 0, 0, 0);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_ALL ^ GX_WND_PLANEMASK_BG2, 1);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_ALL, 1);
    GX_SetVisibleWnd(GX_WNDMASK_W0);

}

void ov86_0223B8C4(HallOfFameMan *hallOfFameMan);

void ov86_0223B900(HallOfFameMan *hallOfFameMan);

void HallOfFame_InitCamera(HallOfFameMan *hallOfFameMan);

void HallOfFame_DeleteCamera(HallOfFameMan *hallOfFameMan);

void ov86_0223BA44(HallOfFameMan *hallOfFameMan);

void ov86_0223BAC8(HallOfFameMan *hallOfFameMan, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank, NARC *narc);

void HallOfFame_DeleteSprites(HallOfFameMan *hallOfFameMan);

void HallOfFameTask_Finish(SysTask *task, void *data);

void HallOfFameTask_Init(HallOfFameTask *hallOfFameTask, void *data, SysTask **task);

void HallOfFameTask_FinishAfterVBlank(HallOfFameTask *hallOfFameTask);

void HallOfFame_ShowPokemonSprite(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_SlideInPokemonSprite(SysTask *task, void *data);

void HallOfFame_ShowPlayerSprite(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_SlideInPlayerSprite(SysTask *task, void *data);

void HallOfFame_SlideFrameHorizontal(SysTask *task, void *data);

void HallOfFame_SlideFrameVertical(SysTask *task, void *data);

void HallOfFame_ExpandFrameHorizontal(SysTask *task, void *data);

void HallOfFame_SlideToBlack(SysTask *task, void *data);

void HallOfFame_ShowPokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_RemovePokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_ShowPlayerFrame(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_ExpandFrame(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_WipeToBlack(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_InitPokemonAnimation(HallOfFameMan *hallOfFameMan, int monIndex, BOOL playCry, int taskID);

void HallOfFame_PlayPokemonAnimation(SysTask *task, void *data);

void HallOfFame_ShowPokemonText(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_PrintTextAtRow(HallOfFamePokemonTextAdder *textAdder, int yOffset);

void HallOfFame_LoadPokemonText(HallOfFamePokemonTextAdder *textAdder);

void HallOfFame_LoadMetString(HallOfFamePokemonTextAdder *textAdder);

void HallOfFame_PrintPokemonText(SysTask *task, void *data);

void HallOfFame_RemovePokemonText(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_SlideOutPokemonText(SysTask *task, void *data);

void HallOfFame_ShowPlayerText(HallOfFameMan *hallOfFameMan);

void HallOfFame_ShowPartySprites(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_SlideInPartySprites(SysTask *task, void *data);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern u32 Unk_ov86_0223D564 __asm__("dp_cutscenes_hall_of_fame_Unk_ov86_0223D564");
#else
extern u32 Unk_ov86_0223D564;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern BOOL Unk_ov86_0223D540 __asm__("dp_cutscenes_hall_of_fame_Unk_ov86_0223D540");
#else
extern BOOL Unk_ov86_0223D540;
#endif

SysTask *HallOfFame_InitSpotlightsTask(HallOfFameMan *hallOfFameMan);

void ov86_0223CA10(SysTask *task, void *data);

void ov86_0223CA64(SysTask *task, void *data);

void ov86_0223CAA0(SysTask *task, fx16 param1, fx32 param2);

SysTask *ov86_0223CAE4(HallOfFameSpotlights *spotlights, fx16 param1, fx32 param2, int taskID);

void inline inline_ov86_0223CB74(UnkStruct_ov86_0223CAE4 *param0);

void Task_RegisterHallOfFame_SpotlightInstance(SysTask *task, void *data);

void ov86_0223CD00(SysTask *task);

void HallOfFame_FreeSpotlightTasks(SysTask *task);

BOOL ov86_0223CD80(void);

SysTask *HallOfFame_InitConfettiTask(HallOfFameMan *hallOfFameMan);

void HallOfFame_SysTaskDone(SysTask *task);

void HallOfFame_SetConfettiActive(SysTask *task);

void HallOfFame_DoConfettiAnimation(SysTask *task, void *data);

void ov86_0223D220(SysTask *task);

void HallOfFameMovement_Init(HallOfFameMovement *movement, fx32 start, fx32 end, int numSteps);

fx32 HallOfFameMovement_Run(HallOfFameMovement *movement);

BOOL HallOfFameMovement_IsDone(HallOfFameMovement *movement);

int HallOfFame_GetMetStringIndex(HallOfFameMan *hallOfFameMan, Pokemon *mon, const TrainerInfo *trainerInfo);

#include "applications/poffin_case/cutscene.h"

#include <nitro.h>

#include "applications/poffin_case/cutscene_sprite.h"
#include "applications/poffin_case/main.h"

#include "bg_window.h"
#include "communication_system.h"
#include "font.h"
#include "gx_layers.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "poffin_sprite.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"

#include "res/graphics/poffin_case/feeding_cutscene/cutscene.naix"

#define MON_SPRITE_FAR_SIZE      0x1000
#define MON_SPRITE_FAR_X         128
#define MON_SPRITE_FAR_Y         96
#define MON_SPRITE_CLOSE_SIZE    0x1800
#define MON_SPRITE_CLOSE_X       128
#define MON_SPRITE_CLOSE_Y       112
#define POFFIN_SPRITE_START_SIZE 0x1000
#define POFFIN_SPRITE_END_SIZE   0x800

enum PoffinCutsceneState {
    STATE_FEED_POFFIN = 0,
    STATE_WAIT_FEED,
    STATE_PLAY_CRY,
    STATE_WAIT_CRY,
    STATE_MOVE_MON_BACK,
    STATE_WAIT_MOVE_MON_BACK,
    STATE_PRINT_MESSAGE,
    STATE_WAIT_MESSAGE_CLOSE,
    STATE_CLOSE_APP,
};

typedef struct PoffinCutsceneMessages {
    StringTemplate *template;
    String *buffer;
    String *strings[3];
} PoffinCutsceneMessages;

typedef struct SpriteData {
    VecFx32 startPos;
    VecFx32 endPos;
    VecFx32 posChangeStep;
    VecFx32 startSize;
    VecFx32 endSize;
    VecFx32 sizeStep;
    fx32 sineStep;
    fx32 unused;
    u16 offset;
    u16 unused2;
    fx32 unused3;
    int unused4;
} SpriteData;

typedef struct PoffinCutsceneTaskManager PoffinCutsceneTaskManager;

typedef struct PoffinCutsceneTask {
    int unused;
    int remainingCycles;
    int unused2;
    fx32 elapsedCycles;
    int unused3;
    PoffinCutsceneTaskManager *taskMan;
    SysTask *task;
} PoffinCutsceneTask;

struct PoffinCutsceneTaskManager {
    int unused;
    int runningTasks;
    int poffinPreference;
    SpriteData poffinSpriteState;
    SpriteData monSpriteState;
    Sprite *poffinSprite;
    PokemonSprite *monSprite;
    PoffinCutsceneTask tasks[4];
};

typedef struct PoffinCutscene {
    enum HeapID heapID;
    int subState;
    int unused;
    u16 printerID;
    u16 messageClearDelay;
    PoffinCutsceneData *data;
    int unused2;
    MessageLoader *msgLoader;
    PoffinCutsceneMessages messages;
    PoffinCutscenePokemon mon;
    PoffinCutsceneMonSprite monSprite;
    PoffinSpriteManager *poffinSpriteMan;
    PoffinSprite *poffinSprite;
    int unused3;
    BgConfig *bgConfig;
    Window window;
    SpriteSystem *spriteSys;
    PoffinCutsceneTaskManager taskMan;
} PoffinCutscene;

static BOOL FeedPoffinToPokemon(PoffinCutscene *app);
void VblankCallback(void *arg);
static BOOL LoadApp(PoffinCutscene *app);
static BOOL UnloadApp(PoffinCutscene *app);
void InitBackgrounds(PoffinCutscene *app);
static void FreeBackgrounds(PoffinCutscene *app);
static void LoadGraphics(PoffinCutscene *app);
static void InitWindow(PoffinCutscene *app);
static void FreeWindow(PoffinCutscene *app);
static void InitMessages(PoffinCutscene *app);
static void FreeMessages(PoffinCutscene *app);
static void GetPokemonInfo(PoffinCutscene *app);
static void FreeMonsName(PoffinCutscene *app);
static void InitSpriteSystem(PoffinCutscene *app);
static void FreeSpriteSystem(PoffinCutscene *app);

static enum PoffinCutsceneState PlayFeedingAnimation(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);
static enum PoffinCutsceneState WaitForPoffinToBeFed(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);
static enum PoffinCutsceneState PlayPokemonCry(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);
static enum PoffinCutsceneState WaitForPokemonCry(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);
static enum PoffinCutsceneState MoveMonBackToHome(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);
static enum PoffinCutsceneState WaitForMonToFinishMoving(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);
static enum PoffinCutsceneState PrintFeedMessage(PoffinCutscene *app);
static enum PoffinCutsceneState WaitForMessageClose(PoffinCutscene *app);

static void Task_SetPoffinSizeInitial(SysTask *task, void *taskData);
static void Task_UpdatePoffinSize(SysTask *task, void *taskData);
static void Task_SetPoffinPositionInitial(SysTask *task, void *taskData);
static void Task_UpdatePoffinPosition(SysTask *task, void *taskData);

static void Task_SetMonSizeInitial(SysTask *task, void *taskData);
static void Task_UpdateMonSizeApproach(SysTask *task, void *taskData);
static void Task_SetMonPositionInitial(SysTask *task, void *taskData);
static void Task_UpdateMonPositionOnApproach(SysTask *task, void *taskData);
static void Task_FinishMonApproach(SysTask *task, void *taskData);

static void Task_SetMonSizeAfterEating(SysTask *task, void *taskData);
static void Task_UpdateMonSizeRetreat(SysTask *task, void *taskData);
static void Task_SetMonPositionAfterEating(SysTask *task, void *taskData);
static void Task_UpdateMonPositionOnRetreat(SysTask *task, void *taskData);
static void Task_FinishMonRetreat(SysTask *task, void *taskData);
static void Task_StartMonLikedPoffinMovement(SysTask *task, void *taskData);
static void Task_UpdateMonPositionForLikedPoffin(SysTask *task, void *taskData);
static void Task_StartMonDislikedPoffinMovement(SysTask *task, void *taskData);
static void Task_UpdateMonPositionForDislikedPoffin(SysTask *task, void *taskData);

VecFx32 DivideVector(VecFx32 *result, VecFx32 *numer, fx32 denom);

BOOL PoffinCutscene_Init(ApplicationManager *appMan, int *state);

BOOL PoffinCutscene_Main(ApplicationManager *appMan, int *state);

BOOL PoffinCutscene_Exit(ApplicationManager *appMan, int *state);

BOOL LoadApp(PoffinCutscene *app);

BOOL UnloadApp(PoffinCutscene *app);

void VblankCallback(void *arg);

void SetGXBanks(void)
{
    GXBanks banks = {
        GX_VRAM_BG_128_C,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_32_H,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_16_G,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_01_AB,
        GX_VRAM_TEXPLTT_0_F
    };

    GXLayers_SetBanks(&banks);
}

void InitBackgrounds(PoffinCutscene *app)
{
    SetGXBanks();

    app->bgConfig = BgConfig_New(app->heapID);

    GraphicsModes graphicsModes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_3D
    };

    SetAllGraphicsModes(&graphicsModes);

    BgTemplate bgTemplates[] = {
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf000,
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xe800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x7800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        },
    };
    u8 bgLayers[] = { BG_LAYER_MAIN_1, BG_LAYER_MAIN_2, BG_LAYER_SUB_0 };

    for (int i = 0; i < 3; i++) {
        int layer = bgLayers[i];
        Bg_InitFromTemplate(app->bgConfig, layer, &bgTemplates[i], BG_TYPE_STATIC);
        Bg_ClearTilemap(app->bgConfig, layer);
        Bg_ClearTilesRange(layer, 32, 0, app->heapID);
    }
}

void FreeBackgrounds(PoffinCutscene *app);

void LoadGraphics(PoffinCutscene *app);

void InitWindow(PoffinCutscene *app);

void FreeWindow(PoffinCutscene *app);

void InitMessages(PoffinCutscene *app);

void FreeMessages(PoffinCutscene *app);

void GetPokemonInfo(PoffinCutscene *app);

void FreeMonsName(PoffinCutscene *app);

void InitSpriteSystem(PoffinCutscene *app);

void FreeSpriteSystem(PoffinCutscene *app);

BOOL FeedPoffinToPokemon(PoffinCutscene *app);

int StartTask(PoffinCutsceneTaskManager *taskMan, int slot, SysTaskFunc taskFunc);

int EndTask(PoffinCutsceneTask *task);

enum PoffinCutsceneState PlayFeedingAnimation(PoffinCutscene *app, PoffinCutsceneTaskManager *man);

enum PoffinCutsceneState WaitForPoffinToBeFed(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);

enum PoffinCutsceneState PlayPokemonCry(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);

enum PoffinCutsceneState WaitForPokemonCry(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);

enum PoffinCutsceneState MoveMonBackToHome(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);

enum PoffinCutsceneState WaitForMonToFinishMoving(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);

enum PoffinCutsceneState PrintFeedMessage(PoffinCutscene *app);

enum PoffinCutsceneState WaitForMessageClose(PoffinCutscene *app);

void Task_SetPoffinSizeInitial(SysTask *task, void *taskData);

void Task_UpdatePoffinSize(SysTask *task, void *taskData);

void Task_SetPoffinPositionInitial(SysTask *task, void *taskData);

void Task_UpdatePoffinPosition(SysTask *task, void *taskData);

void Task_SetMonSizeInitial(SysTask *task, void *taskData);

void Task_UpdateMonSizeApproach(SysTask *task, void *taskData);

void Task_SetMonPositionInitial(SysTask *task, void *taskData);

void Task_UpdateMonPositionOnApproach(SysTask *task, void *taskData);

void Task_FinishMonApproach(SysTask *task, void *taskData);

void Task_SetMonSizeAfterEating(SysTask *task, void *taskData);

void Task_UpdateMonSizeRetreat(SysTask *task, void *taskData);

void Task_SetMonPositionAfterEating(SysTask *task, void *taskData);

void Task_UpdateMonPositionOnRetreat(SysTask *task, void *taskData);

void Task_FinishMonRetreat(SysTask *task, void *taskData);

void Task_StartMonLikedPoffinMovement(SysTask *task, void *taskData);

void Task_UpdateMonPositionForLikedPoffin(SysTask *task, void *taskData);

void Task_StartMonDislikedPoffinMovement(SysTask *task, void *taskData);

void Task_UpdateMonPositionForDislikedPoffin(SysTask *task, void *taskData);

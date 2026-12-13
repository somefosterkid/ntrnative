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

BOOL FeedPoffinToPokemon(PoffinCutscene *app);
void VblankCallback(void *arg);
BOOL LoadApp(PoffinCutscene *app);
BOOL UnloadApp(PoffinCutscene *app);
void InitBackgrounds(PoffinCutscene *app);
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

enum PoffinCutsceneState PlayFeedingAnimation(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);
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

VecFx32 DivideVector(VecFx32 *result, VecFx32 *numer, fx32 denom);

BOOL PoffinCutscene_Init(ApplicationManager *appMan, int *state);

BOOL PoffinCutscene_Main(ApplicationManager *appMan, int *state);

BOOL PoffinCutscene_Exit(ApplicationManager *appMan, int *state);

BOOL LoadApp(PoffinCutscene *app);

BOOL UnloadApp(PoffinCutscene *app);

void VblankCallback(void *arg);

void SetGXBanks(void);

void InitBackgrounds(PoffinCutscene *app);

void FreeBackgrounds(PoffinCutscene *app);

void LoadGraphics(PoffinCutscene *app);

void InitWindow(PoffinCutscene *app);

void FreeWindow(PoffinCutscene *app);

void InitMessages(PoffinCutscene *app);

void FreeMessages(PoffinCutscene *app);

void GetPokemonInfo(PoffinCutscene *app);

void FreeMonsName(PoffinCutscene *app);

void InitSpriteSystem(PoffinCutscene *app);

void FreeSpriteSystem(PoffinCutscene *app)
{
    PoffinSprite_Free(app->poffinSpriteMan, app->poffinSprite);
    PoffinSpriteManager_Free(app->poffinSpriteMan);
    SpriteSystem_Free(app->spriteSys);
    VramTransfer_Free();
}

BOOL FeedPoffinToPokemon(PoffinCutscene *app)
{
    switch (app->subState) {
    case STATE_FEED_POFFIN:
        app->subState = PlayFeedingAnimation(app, &app->taskMan);
        break;
    case STATE_WAIT_FEED:
        app->subState = WaitForPoffinToBeFed(app, &app->taskMan);
        break;
    case STATE_PLAY_CRY:
        app->subState = PlayPokemonCry(app, &app->taskMan);
        break;
    case STATE_WAIT_CRY:
        app->subState = WaitForPokemonCry(app, &app->taskMan);
        break;
    case STATE_MOVE_MON_BACK:
        app->subState = MoveMonBackToHome(app, &app->taskMan);
        break;
    case STATE_WAIT_MOVE_MON_BACK:
        app->subState = WaitForMonToFinishMoving(app, &app->taskMan);
        break;
    case STATE_PRINT_MESSAGE:
        app->subState = PrintFeedMessage(app);
        break;
    case STATE_WAIT_MESSAGE_CLOSE:
        app->subState = WaitForMessageClose(app);
        break;
    case STATE_CLOSE_APP:
    default:
        app->subState = STATE_FEED_POFFIN;
        return TRUE;
    }

    return FALSE;
}

int StartTask(PoffinCutsceneTaskManager *taskMan, int slot, SysTaskFunc taskFunc)
{
    PoffinCutsceneTask *task = &taskMan->tasks[slot];

    MI_CpuClear8(task, sizeof(PoffinCutsceneTask));

    task->taskMan = taskMan;
    task->task = SysTask_Start(taskFunc, task, 0);

    taskMan->runningTasks++;
    return taskMan->runningTasks;
}

int EndTask(PoffinCutsceneTask *task)
{
    SysTask_Done(task->task);
    task->taskMan->runningTasks--;

    MI_CpuClear8(task, sizeof(PoffinCutsceneTask));
    return 0;
}

enum PoffinCutsceneState PlayFeedingAnimation(PoffinCutscene *app, PoffinCutsceneTaskManager *man)
{
    VecFx32 poffinPosChange;

    MI_CpuClear8(man, sizeof(PoffinCutsceneTaskManager));

    man->poffinSprite = app->poffinSprite->sprite->sprite;
    man->monSprite = app->monSprite.sprite;
    man->poffinPreference = app->mon.poffinPreference;
    man->unused = 24;
    man->poffinSpriteState.startPos.x = FX32_CONST(128);
    man->poffinSpriteState.startPos.y = FX32_CONST(192 + 32);
    man->poffinSpriteState.endPos.x = FX32_CONST(128);
    man->poffinSpriteState.endPos.y = FX32_CONST(96);
    man->poffinSpriteState.startSize.x = POFFIN_SPRITE_START_SIZE;
    man->poffinSpriteState.startSize.y = POFFIN_SPRITE_START_SIZE;
    man->poffinSpriteState.endSize.x = POFFIN_SPRITE_END_SIZE;
    man->poffinSpriteState.endSize.y = POFFIN_SPRITE_END_SIZE;
    man->poffinSpriteState.unused4 = 24;
    man->poffinSpriteState.unused3 = 0;

    Sprite_SetPosition(man->poffinSprite, &man->poffinSpriteState.startPos);
    VEC_Subtract(&man->poffinSpriteState.startPos, &man->poffinSpriteState.endPos, &poffinPosChange);
    DivideVector(&man->poffinSpriteState.sizeStep, &poffinPosChange, FX32_CONST(24));

    Sprite_SetAffineOverwriteMode(man->poffinSprite, AFFINE_OVERWRITE_MODE_NORMAL);
    Sprite_SetAffineScale(man->poffinSprite, &man->poffinSpriteState.startSize);

    StartTask(man, 0, Task_SetPoffinSizeInitial);
    StartTask(man, 1, Task_SetPoffinPositionInitial);
    StartTask(man, 2, Task_SetMonSizeInitial);
    StartTask(man, 3, Task_SetMonPositionInitial);

    return STATE_WAIT_FEED;
}

enum PoffinCutsceneState WaitForPoffinToBeFed(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan)
{
    if (taskMan->runningTasks) {
        return STATE_WAIT_FEED;
    }

    return STATE_PLAY_CRY;
}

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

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

void FreeSpriteSystem(PoffinCutscene *app);

BOOL FeedPoffinToPokemon(PoffinCutscene *app);

int StartTask(PoffinCutsceneTaskManager *taskMan, int slot, SysTaskFunc taskFunc);

int EndTask(PoffinCutsceneTask *task);

enum PoffinCutsceneState PlayFeedingAnimation(PoffinCutscene *app, PoffinCutsceneTaskManager *man);

enum PoffinCutsceneState WaitForPoffinToBeFed(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);

enum PoffinCutsceneState PlayPokemonCry(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan);

enum PoffinCutsceneState WaitForPokemonCry(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan)
{
    if (Sound_IsPokemonCryPlaying()) {
        return STATE_WAIT_CRY;
    }

    Sound_StopPokemonCries(0);
    return STATE_MOVE_MON_BACK;
}

enum PoffinCutsceneState MoveMonBackToHome(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan)
{
    MI_CpuClear8(&taskMan->monSpriteState, sizeof(SpriteData));
    StartTask(taskMan, 0, Task_SetMonSizeAfterEating);
    StartTask(taskMan, 1, Task_SetMonPositionAfterEating);

    return STATE_WAIT_MOVE_MON_BACK;
}

enum PoffinCutsceneState WaitForMonToFinishMoving(PoffinCutscene *app, PoffinCutsceneTaskManager *taskMan)
{
    if (taskMan->runningTasks) {
        return STATE_WAIT_MOVE_MON_BACK;
    }

    return STATE_PRINT_MESSAGE;
}

enum PoffinCutsceneState PrintFeedMessage(PoffinCutscene *app)
{
    Window_DrawMessageBoxWithScrollCursor(&app->window, TRUE, 1, 14);
    Window_FillTilemap(&app->window, PIXEL_FILL(15));
    String_Clear(app->messages.buffer);
    StringTemplate_SetString(app->messages.template, 0, app->mon.name, 2, 1, GAME_LANGUAGE);
    StringTemplate_Format(app->messages.template, app->messages.buffer, app->messages.strings[app->mon.poffinPreference]);

    app->printerID = Text_AddPrinterWithParamsAndColor(&app->window, FONT_MESSAGE, app->messages.buffer, 0, 0, app->data->textDelay, TEXT_COLOR(1, 2, 15), NULL);
    app->messageClearDelay = 0;

    return STATE_WAIT_MESSAGE_CLOSE;
}

enum PoffinCutsceneState WaitForMessageClose(PoffinCutscene *app)
{
    if (Text_IsPrinterActive(app->printerID)) {
        return STATE_WAIT_MESSAGE_CLOSE;
    }

    if ((gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) == 0 && app->messageClearDelay++ < 90) {
        return STATE_WAIT_MESSAGE_CLOSE;
    }

    Window_EraseMessageBox(&app->window, TRUE);
    Window_ClearAndCopyToVRAM(&app->window);

    return STATE_CLOSE_APP;
}

void Task_SetPoffinSizeInitial(SysTask *task, void *taskData)
{
    PoffinCutsceneTask *pTask = taskData;
    PoffinCutsceneTaskManager *taskMan = pTask->taskMan;
    SpriteData *data = &taskMan->poffinSpriteState;
    VecFx32 totalSizeChange;

    pTask->remainingCycles = 24;

    data->startSize.x = POFFIN_SPRITE_START_SIZE;
    data->startSize.y = POFFIN_SPRITE_START_SIZE;
    data->endSize.x = POFFIN_SPRITE_END_SIZE;
    data->endSize.y = POFFIN_SPRITE_END_SIZE;

    VEC_Subtract(&data->startSize, &data->endSize, &totalSizeChange);

    DivideVector(&data->sizeStep, &totalSizeChange, FX32_CONST(pTask->remainingCycles));
    Sprite_SetDrawFlag(taskMan->poffinSprite, TRUE);
    Sprite_SetAffineOverwriteMode(taskMan->poffinSprite, AFFINE_OVERWRITE_MODE_NORMAL);
    Sprite_SetAffineScale(taskMan->poffinSprite, &data->startSize);
    SysTask_SetCallback(task, Task_UpdatePoffinSize);
}

void Task_UpdatePoffinSize(SysTask *task, void *taskData)
{
    PoffinCutsceneTask *pTask = taskData;
    PoffinCutsceneTaskManager *taskMan = pTask->taskMan;
    SpriteData *data = &taskMan->poffinSpriteState;
    VecFx32 scale = { 0, 0, 0 };

    scale.x = data->startSize.x - FX_Mul(data->sizeStep.x, pTask->elapsedCycles);
    scale.y = data->startSize.y - FX_Mul(data->sizeStep.y, pTask->elapsedCycles);

    Sprite_SetAffineScale(taskMan->poffinSprite, &scale);

    pTask->elapsedCycles += FX32_ONE;
    pTask->remainingCycles--;

    if (pTask->remainingCycles == 0) {
        Sprite_SetDrawFlag(taskMan->poffinSprite, FALSE);
        EndTask(pTask);
    }
}

void Task_SetPoffinPositionInitial(SysTask *task, void *taskData)
{
    PoffinCutsceneTask *pTask = taskData;
    PoffinCutsceneTaskManager *taskMan = pTask->taskMan;
    SpriteData *data = &taskMan->poffinSpriteState;
    VecFx32 totalPosChange = { 0, 0, 0 };

    pTask->remainingCycles = 24;

    data->startPos.x = FX32_CONST(128);
    data->startPos.y = FX32_CONST(192 + 32);
    data->endPos.x = FX32_CONST(128);
    data->endPos.y = FX32_CONST(96);

    VEC_Subtract(&data->endPos, &data->startPos, &totalPosChange);
    DivideVector(&data->posChangeStep, &totalPosChange, FX32_CONST(pTask->remainingCycles));

    data->sineStep = FX_Div(FX32_CONST(180), FX32_CONST(pTask->remainingCycles));
    data->unused = FX_Div(FX32_CONST(1), FX32_CONST(pTask->remainingCycles));

    Sprite_SetPosition(taskMan->poffinSprite, &data->startPos);
    SysTask_SetCallback(task, Task_UpdatePoffinPosition);
}

void Task_UpdatePoffinPosition(SysTask *task, void *taskData)
{
    PoffinCutsceneTask *pTask = taskData;
    PoffinCutsceneTaskManager *taskMan = pTask->taskMan;
    SpriteData *data = &taskMan->poffinSpriteState;
    VecFx32 newPos;

    newPos.x = data->startPos.x + FX_Mul(data->posChangeStep.x, pTask->elapsedCycles);
    newPos.y = data->startPos.y + FX_Mul(data->posChangeStep.y, pTask->elapsedCycles);

    fx32 sineFactor = FX_Mul(data->sineStep, pTask->elapsedCycles);
    sineFactor = FX_Mul(CalcSineDegrees_Wraparound(sineFactor >> 12), FX32_CONST(-64));
    newPos.y += FX_Mul(sineFactor, FX32_ONE);

    Sprite_SetPosition(taskMan->poffinSprite, &newPos);

    pTask->elapsedCycles += FX32_ONE;
    pTask->remainingCycles--;

    if (pTask->remainingCycles == 0) {
        EndTask(pTask);
    }
}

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

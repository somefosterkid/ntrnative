#include "overlay005/fishing.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/ov5_021DFB54.h"
#include "overlay005/ov5_021F5A10.h"
#include "overlay006/wild_encounters.h"

#include "bg_window.h"
#include "encounter.h"
#include "field_battle_data_transfer.h"
#include "field_message.h"
#include "field_task.h"
#include "game_records.h"
#include "heap.h"
#include "map_object.h"
#include "math_util.h"
#include "message.h"
#include "overworld_anim_manager.h"
#include "party.h"
#include "player_avatar.h"
#include "pokemon.h"
#include "render_window.h"
#include "save_player.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "tv_segment.h"
#include "unk_020655F4.h"

#include "res/text/bank/common_strings.h"

enum FishingActions {
    FUNC_FishingTask_Start,
    FUNC_FishingTask_PreparePlayerAvatar,
    FUNC_FishingTask_CastRod,
    FUNC_FishingTask_SetFishWait,
    FUNC_FishingTask_WaitForFish,
    FUNC_FishingTask_CheckForReelInFish,
    FUNC_FishingTask_CaughtFish,
    FUNC_FishingTask_ReelFishIn,
    FUNC_FishingTask_WaitCloseFishingMessage,
    FUNC_FishingTask_SetCaughtFish,
    FUNC_FishingTask_ReeledInEarly,
    FUNC_FishingTask_FishGotAway,
    FUNC_FishingTask_SetNoFishWait,
    FUNC_FishingTask_WaitForNoFish,
    FUNC_FishingTask_WaitCloseMessage,
    FUNC_FishingTask_PutRodAway,
    FUNC_FishingTask_DelayBeforeFishFishing,
    FUNC_FishingTask_FinishFishing
};

typedef struct {
    int state;
    u32 fishingRodItemID;
    BOOL isFishEncountered;
    enum EncounterFishingRodType rodType;
    FieldBattleDTO *fishEncounterDTO;
    SysTask *sysTask;
} FishingContext;

typedef struct {
    BOOL isFishEncountered;
    BOOL doneFishing;
    BOOL caughtFish;
    enum FishingActions fishingTask;
    int counter;
    int fishDelayCounter;
    int fishHookedCounter;
    enum EncounterFishingRodType rodType;
    FieldSystem *fieldSystem;
    OverworldAnimManager *unk_24;
    u8 printerID;
    String *formattedFishingMessage;
    String *fishingMessage;
    StringTemplate *strTemplate;
    Window window;
    MessageLoader *messageLoader;
} FishingTask;

void GoFish(SysTask *task, void *fishingTaskParam);
void *FishingTask_New(u32 fishingTaskSize);
BOOL TryPressA(void);
int TryPressAOrB(void);
void FishingTask_Init(FishingTask *fishingTask);
void FishingTask_Free(FishingTask *fishingTask);
void ShowFishingWindow(FishingTask *fishingTask);
void PrintFishingMessage(FishingTask *fishingTask, u32 messageID);
int TryCloseFishingMessage(FishingTask *fishingTask);
u16 ConvertRodTypeToRodItem(enum EncounterFishingRodType rodType);
BOOL IsDoneFishing(SysTask *task);
int HasCaughtFish(SysTask *task);

extern BOOL (*const sFishingActions[])(FishingTask *, PlayerAvatar *, MapObject *);
extern const int sRodTypeHookTimingWindow[];

void *FishingContext_Init(FieldSystem *fieldSystem, enum HeapID heapID, enum EncounterFishingRodType rodType);

BOOL FieldTask_Fishing(FieldTask *taskMan);

SysTask *StartFishingTask(FieldSystem *fieldSystem, enum EncounterFishingRodType rodType, BOOL isFishEncountered)
{
    SysTask *task;
    FishingTask *fishingTask = FishingTask_New(sizeof(FishingTask));

    fishingTask->fieldSystem = fieldSystem;
    fishingTask->rodType = rodType;
    fishingTask->isFishEncountered = isFishEncountered;

    task = SysTask_Start(GoFish, fishingTask, 128);

    return task;
}

BOOL IsDoneFishing(SysTask *task)
{
    FishingTask *fishingTask = SysTask_GetParam(task);
    return fishingTask->doneFishing;
}

BOOL HasCaughtFish(SysTask *task)
{
    FishingTask *fishingTask = SysTask_GetParam(task);
    return fishingTask->caughtFish;
}

void FishingSysTask_Free(SysTask *task)
{
    FishingTask *fishingTask = SysTask_GetParam(task);

    Heap_Free(fishingTask);
    SysTask_Done(task);
}

void GoFish(SysTask *task, void *fishingTaskParam);

BOOL FishingTask_Start(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_PreparePlayerAvatar(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_CastRod(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_SetFishWait(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_WaitForFish(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_CheckForReelInFish(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_CaughtFish(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_ReelFishIn(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_WaitCloseFishingMessage(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_SetCaughtFish(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_ReeledInEarly(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_FishGotAway(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_SetNoFishWait(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_WaitForNoFish(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_WaitCloseMessage(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_PutRodAway(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_DelayBeforeFishFishing(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

BOOL FishingTask_FinishFishing(FishingTask *fishingTask, PlayerAvatar *playerAvatar, MapObject *playerMapObject);

extern BOOL (*const sFishingActions[])(FishingTask *, PlayerAvatar *, MapObject *);

void *FishingTask_New(u32 fishingTaskSize);

BOOL TryPressA(void);

int TryPressAOrB(void);

void FishingTask_Init(FishingTask *fishingTask);

void FishingTask_Free(FishingTask *fishingTask);

void ShowFishingWindow(FishingTask *fishingTask);

void PrintFishingMessage(FishingTask *fishingTask, u32 messageID);

int TryCloseFishingMessage(FishingTask *fishingTask);

u16 ConvertRodTypeToRodItem(enum EncounterFishingRodType rodType);

extern const int sRodTypeHookTimingWindow[];

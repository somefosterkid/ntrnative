#include "trainer_case.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"

#include "struct_defs/battle_frontier.h"

#include "field/field_system.h"

#include "badges.h"
#include "battle_frontier_save.h"
#include "charcode_util.h"
#include "field_system.h"
#include "field_task.h"
#include "game_records.h"
#include "heap.h"
#include "play_time.h"
#include "pokedex.h"
#include "save_player.h"
#include "savedata.h"
#include "system_flags.h"
#include "trainer_case_save_data.h"
#include "trainer_info.h"
#include "underground.h"
#include "union_room.h"
#include "unk_0203D1B8.h"
#include "unk_020559DC.h"
#include "vars_flags.h"

#define TRAINER_CASE_MAX_TIMES_LINKED        999999
#define TRAINER_CASE_MAX_LINK_BATTLE_RESULTS 9999
#define TRAINER_CASE_MAX_LINK_TRADES         99999

typedef struct OpenCaseData {
    int state;
    TrainerCase *trainerCase;
} OpenCaseData;

void TrainerCase_SetFields(u8 badgesInteractable, u8 gameVersion, u8 cardLevel, u8 gymLeadersToHide, u8 language, TrainerCase *trainerCase);
void TrainerCase_SetTrainerInfo(u16 id, u8 gender, const u16 *name, u32 money, u32 seenPokemon, BOOL pokedexObtained, u32 score, TrainerCase *trainerCase);
void TrainerCase_SetDates(u8 gameCompleted, const PlayTime *playTime, const RTCDate *adventureStartedDate, const RTCDate *hofDebutDate, const RTCTime *hofDebutTime, u8 param5, TrainerCase *trainerCase);
void TrainerCase_SetLinkDataAndSignature(u32 timesLinked, u32 linkBattleWins, u32 linkBattleLosses, u32 linkTrades, const u8 *signature, TrainerCase *trainerCase);
void TrainerCase_SetBadgeData(TrainerInfo *trainerInfo, FieldSystem *fieldSystem, TrainerCase *trainerCase);
BOOL FieldTask_OpenUnionRoomCaseTask(FieldTask *task);

void TrainerCase_Init(u8 badgesInteractable, u8 liveTimeDisplay, u8 gymLeadersToHide, u8 trainerAppearance, FieldSystem *fieldSystem, TrainerCase *trainerCase);

TrainerCase *TrainerCase_New(u16 heapID);

void TrainerCase_Free(TrainerCase *trainerCase);

u8 TrainerCase_CalculateTrainerCardLevel(FieldSystem *fieldSystem);

void TrainerCase_SetFields(u8 badgesInteractable, u8 gameVersion, u8 cardLevel, u8 gymLeadersToHide, u8 language, TrainerCase *trainerCase)
{
    trainerCase->badgesInteractable = badgesInteractable;
    trainerCase->gameVersion = gameVersion;
    trainerCase->cardLevel = cardLevel;
    trainerCase->language = language;
    trainerCase->gymLeadersToHideUnused = gymLeadersToHide;
}

void TrainerCase_SetTrainerInfo(u16 id, u8 gender, const u16 *name, u32 money, u32 seenPokemon, BOOL pokedexObtained, u32 score, TrainerCase *trainerCase)
{
    trainerCase->trainerId = id;
    trainerCase->gender = gender;

    CharCode_CopyNumChars(trainerCase->name, name, TRAINER_NAME_LEN + 1);

    trainerCase->money = money;
    trainerCase->seenPokemon = seenPokemon;
    trainerCase->pokedexObtained = pokedexObtained;
    trainerCase->score = score;
}

void TrainerCase_SetDates(u8 gameCompleted, const PlayTime *playTime, const RTCDate *adventureStartedDate, const RTCDate *firstCompletionDate, const RTCTime *firstCompletionTime, const u8 liveTimeDisplay, TrainerCase *trainerCase)
{
    trainerCase->playTimeHours = PlayTime_GetHours(playTime);
    trainerCase->playTimeMinutes = PlayTime_GetMinutes(playTime);
    trainerCase->adventureStartedYear = adventureStartedDate->year;
    trainerCase->adventureStartedMonth = adventureStartedDate->month;
    trainerCase->adventureStartedDay = adventureStartedDate->day;

    if (gameCompleted) {
        trainerCase->hofDebutYear = firstCompletionDate->year;
        trainerCase->hofDebutMonth = firstCompletionDate->month;
        trainerCase->hofDebutDay = firstCompletionDate->day;
        trainerCase->hofDebutHour = firstCompletionTime->hour;
        trainerCase->hofDebutMinute = firstCompletionTime->minute;
    } else {
        trainerCase->hofDebutYear = 0;
        trainerCase->hofDebutMonth = 0;
        trainerCase->hofDebutDay = 0;
        trainerCase->hofDebutHour = 0;
        trainerCase->hofDebutMinute = 0;
    }

    trainerCase->liveTimeDisplay = liveTimeDisplay;

    if (liveTimeDisplay) {
        trainerCase->playTime = playTime;
    } else {
        trainerCase->playTime = NULL;
    }
}

void TrainerCase_SetLinkDataAndSignature(u32 timesLinked, u32 linkBattleWins, u32 linkBattleLosses, u32 linkTrades, const u8 *signature, TrainerCase *trainerCase)
{
    trainerCase->timesLinked = timesLinked;

    if (trainerCase->timesLinked > TRAINER_CASE_MAX_TIMES_LINKED) {
        trainerCase->timesLinked = TRAINER_CASE_MAX_TIMES_LINKED;
    }

    trainerCase->linkBattleWins = linkBattleWins;
    trainerCase->linkBattleLosses = linkBattleLosses;

    if (trainerCase->linkBattleWins > TRAINER_CASE_MAX_LINK_BATTLE_RESULTS) {
        trainerCase->linkBattleWins = TRAINER_CASE_MAX_LINK_BATTLE_RESULTS;
    }

    if (trainerCase->linkBattleLosses > TRAINER_CASE_MAX_LINK_BATTLE_RESULTS) {
        trainerCase->linkBattleLosses = TRAINER_CASE_MAX_LINK_BATTLE_RESULTS;
    }

    trainerCase->linkTrades = linkTrades;

    if (trainerCase->linkTrades > TRAINER_CASE_MAX_LINK_TRADES) {
        trainerCase->linkTrades = TRAINER_CASE_MAX_LINK_TRADES;
    }

    MI_CpuCopy8(signature, trainerCase->signature, SIGNATURE_WIDTH * SIGNATURE_HEIGHT * TILE_SIZE_1BPP);
}

void TrainerCase_SetBadgeData(TrainerInfo *trainerInfo, FieldSystem *fieldSystem, TrainerCase *trainerCase)
{
    u8 badgeID;
    TrainerCaseSaveData *tcSaveData = SaveData_GetTrainerCaseSaveData(fieldSystem->saveData);
    TrainerCaseSaveDataBadge *badges = TrainerCaseSaveData_GetTrainerCaseSaveDataBadges(tcSaveData);

    for (badgeID = 0; badgeID < MAX_BADGES; badgeID++) {
        if (TrainerInfo_HasBadge(trainerInfo, badgeID)) {
            trainerCase->badges[badgeID].obtained = TRUE;
        } else {
            trainerCase->badges[badgeID].obtained = FALSE;
        }

        trainerCase->badges[badgeID].polish = TrainerCaseSaveDataBadge_GetPolish(badgeID, badges);
    }
}

void TrainerCase_SaveBadgePolish(FieldSystem *fieldSystem, const TrainerCase *trainerCase)
{
    u8 badgeID;
    TrainerCaseSaveData *tcSaveData = SaveData_GetTrainerCaseSaveData(fieldSystem->saveData);
    TrainerCaseSaveDataBadge *badges = TrainerCaseSaveData_GetTrainerCaseSaveDataBadges(tcSaveData);

    for (badgeID = 0; badgeID < MAX_BADGES; badgeID++) {
        TrainerCaseSaveDataBadge_SetPolish(badgeID, trainerCase->badges[badgeID].polish, badges);
    }
}

void TrainerCase_OpenUnionRoomCase(FieldSystem *fieldSystem)
{
    OpenCaseData *data = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(OpenCaseData));

    data->state = 0;
    data->trainerCase = UnionRoom_GetTrainerCase(fieldSystem->unionRoomMan);

    FieldTask_InitCall(fieldSystem->task, FieldTask_OpenUnionRoomCaseTask, data);
}

BOOL FieldTask_OpenUnionRoomCaseTask(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    OpenCaseData *data = FieldTask_GetEnv(task);

    switch (data->state) {
    case 0:
        UnionRoom_SendTrainerCase(fieldSystem->unionRoomMan);
        data->state = 1;
    case 1:
        if (data->trainerCase->unk_66A != 0) {
            data->state = 10;
        }
        break;
    case 10:
        sub_02038680(fieldSystem, data->trainerCase);
        data->state = 11;
        break;
    case 11:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            UnionRoom_FreeTrainerCases(fieldSystem->unionRoomMan);
            Heap_Free(data);
            return TRUE;
        }
        break;
    }

    return FALSE;
}

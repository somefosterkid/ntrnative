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

TrainerCase *TrainerCase_New(u16 heapID)
{
    TrainerCase *trainerCase = Heap_Alloc(heapID, sizeof(TrainerCase));

    memset(trainerCase, 0, sizeof(TrainerCase));
    return trainerCase;
}

void TrainerCase_Free(TrainerCase *trainerCase)
{
    Heap_Free(trainerCase);
}

u8 TrainerCase_CalculateTrainerCardLevel(FieldSystem *fieldSystem);

void TrainerCase_SetFields(u8 badgesInteractable, u8 gameVersion, u8 cardLevel, u8 gymLeadersToHide, u8 language, TrainerCase *trainerCase);

void TrainerCase_SetTrainerInfo(u16 id, u8 gender, const u16 *name, u32 money, u32 seenPokemon, BOOL pokedexObtained, u32 score, TrainerCase *trainerCase);

void TrainerCase_SetDates(u8 gameCompleted, const PlayTime *playTime, const RTCDate *adventureStartedDate, const RTCDate *firstCompletionDate, const RTCTime *firstCompletionTime, const u8 liveTimeDisplay, TrainerCase *trainerCase);

void TrainerCase_SetLinkDataAndSignature(u32 timesLinked, u32 linkBattleWins, u32 linkBattleLosses, u32 linkTrades, const u8 *signature, TrainerCase *trainerCase);

void TrainerCase_SetBadgeData(TrainerInfo *trainerInfo, FieldSystem *fieldSystem, TrainerCase *trainerCase);

void TrainerCase_SaveBadgePolish(FieldSystem *fieldSystem, const TrainerCase *trainerCase);

void TrainerCase_OpenUnionRoomCase(FieldSystem *fieldSystem);

BOOL FieldTask_OpenUnionRoomCaseTask(FieldTask *task);

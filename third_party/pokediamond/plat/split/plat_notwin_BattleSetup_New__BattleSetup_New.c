#include "pch/global_pch.h"
#define Bag_New Save_Bag_New
#define ChatotCry_New Chatot_New
#define Party_New SaveArray_Party_Alloc
#define Pokedex_New Save_Pokedex_New
#define TrainerInfo_New PlayerProfile_New
/* BattleSetup_New: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "chatot_cry.h"
#include "constants/battle.h"
#include "constants/battle/backgrounds.h"
#include "constants/heap.h"
#include "constants/overworld_weather.h"
#include "field_battle_data_transfer.h"
#include "game_options.h"
#include "generated/battle_terrains.h"
#include "generated/time_of_day.h"
#include "heap.h"
#include "inlines.h"
#include "party.h"
#include "pokedex.h"
#include "struct_defs/trainer.h"
#include "trainer_info.h"
#include "tv_segment.h"

#include "field_battle_data_transfer.h"
#include "heap.h"
#include "party.h"
#include "trainer_info.h"
#include "bag.h"
#include "pokedex.h"

FieldBattleDTO *BattleSetup_New(enum HeapID heapID, u32 battleType)
{
    int i;
    FieldBattleDTO *dto = Heap_Alloc(heapID, sizeof(FieldBattleDTO));
    MI_CpuClear8(dto, sizeof(FieldBattleDTO));

    dto->battleType = battleType;
    dto->battleStatusMask = 0;
    dto->resultMask = 0;

    for (i = 0; i < MAX_BATTLERS; i++) {
        dto->trainerIDs[i] = 0;
        MI_CpuClear32(&dto->trainer[i], sizeof(Trainer));
    }

    dto->background = BACKGROUND_PLAIN;
    dto->terrain = TERRAIN_BRIDGE + 1; // D/P TERRAIN_MAX: no Elite Four / Frontier / Distortion terrains
    dto->mapLabelTextID = 0;
    dto->timeOfDay = TIMEOFDAY_MORNING;
    dto->mapEvolutionMethod = 0;
    dto->visitedContestHall = TRUE;
    dto->metBebe = TRUE;
    dto->fieldWeather = OVERWORLD_WEATHER_CLEAR;

    for (i = 0; i < MAX_BATTLERS; i++) {
        dto->parties[i] = Party_New(heapID);
    }

    for (i = 0; i < MAX_BATTLERS; i++) {
        dto->trainerInfo[i] = TrainerInfo_New(heapID);
    }

    for (i = 0; i < MAX_BATTLERS; i++) {
        dto->chatotCries[i] = ChatotCry_New(heapID);
    }

    dto->bag = Bag_New(heapID);
    dto->pokedex = Pokedex_New(heapID);
    dto->options = Options_New(heapID);
    dto->captureAttempt = CaptureAttempt_New(heapID);
    dto->bagCursor = NULL;
    dto->countSafariBalls = 0;
    dto->wiFiHistory = NULL;
    dto->records = NULL;
    dto->journalEntry = NULL;
    dto->rulesetMask = 0;

    MI_CpuClear8(&(dto->battleRecords), sizeof(BattleRecords));
    return dto;
}

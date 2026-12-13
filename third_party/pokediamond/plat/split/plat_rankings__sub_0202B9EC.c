#include "rankings.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"

#include "struct_defs/battle_frontier.h"

#include "battle_frontier_save.h"
#include "charcode_util.h"
#include "game_records.h"
#include "heap.h"
#include "record_mixed_rng.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "trainer_info.h"

#include "res/text/bank/rankings_machine.h"

typedef struct RankingSortBuffer {
    int savedEntryCount;
    int mixedEntryCount;
    int totalEntryCount;
    RankingEntry *sortedEntries[MAX_RANKINGS_ENTRIES * 2 - 1];
    RankingEntry *savedEntries[MAX_RANKINGS_ENTRIES];
    RankingList list;
} RankingSortBuffer;

typedef struct RankingCategoryInfo {
    u8 statCount;
    u8 firstStat;
} RankingCategoryInfo;

extern const RankingCategoryInfo sRankingCategories[RANKING_CATEGORY_MAX];

u8 Rankings_GetCategoryStatCount(int category);

u8 Rankings_GetCategoryFirstStat(int category);

void RankingEntry_Clear(RankingEntry *entry);

BOOL RankingEntry_HasPlayerName(RankingEntry *entry);

int Rankings_SaveSize(void);

void Rankings_Init(Rankings *rankings);

Rankings *SaveData_GetRankings(SaveData *saveData);

void Rankings_RemoveEntry(Rankings *rankings, int listID, u8 entryID);

int RankingsEntries_Size(void);

u32 *GetRecordValues(SaveData *saveData, enum HeapID heapID);

RankingsEntries *SaveData_GetRankingEntries(SaveData *saveData, enum HeapID heapID)
{
    u32 seed, unused;
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(saveData);

    RankingsEntries *rankingsEntries = Heap_AllocAtEnd(heapID, sizeof(RankingsEntries));
    MI_CpuClear8(rankingsEntries, sizeof(RankingsEntries));

    seed = RecordMixedRNG_GetEntrySeed(SaveData_GetRecordMixedRNG(saveData), RECORD_MIXED_RNG_PLAYER_OVERRIDE);
    String *string = TrainerInfo_NameNewString(trainerInfo, heapID);
    u32 *recordValues = GetRecordValues(saveData, heapID);

    for (int i = 0; i < RANKING_STAT_MAX; i++) {
        unused = 0;

        rankingsEntries->entries[i].seed = seed;
        String_ToChars(string, rankingsEntries->entries[i].playerName, TRAINER_NAME_LEN + 1);
        rankingsEntries->entries[i].recordValue = recordValues[i];
    }

    Heap_Free(recordValues);
    String_Free(string);

    return rankingsEntries;
}

void RankingList_ClearEntries(RankingList *list);

BOOL CompareEntriesSeedsAndNames(const RankingEntry *entry0, const RankingEntry *entry1);

BOOL RankingEntryExists(RankingSortBuffer *sortBuffer, const RankingEntry *entry);

void SortRankings(Rankings *rankings, RankingSortBuffer *sortBuffer, u32 seed, u8 statIndex, u8 mode, RankingsEntries **rankingsEntries, u8 playerCount, enum HeapID heapID);

void SortRankingsForStat(Rankings *rankings, u32 seed, u8 statIndex, RankingsEntries **rankingsEntries, u8 playerCount, enum HeapID heapID);

void SaveData_UpdateRankings(SaveData *saveData, int participantIndex, u8 participantCount, const void **rankingData, enum HeapID heapID);

RecordPlayersInfo *Rankings_GetCurrentPlayerInfo(SaveData *saveData, int category, enum HeapID heapID);

RecordPlayersInfo *Rankings_GetConnectedPlayersInfo(Rankings *rankings, int listID, enum HeapID heapID);

void RecordPlayersInfo_Free(RecordPlayersInfo *playersInfo);

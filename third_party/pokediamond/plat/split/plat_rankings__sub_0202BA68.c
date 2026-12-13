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

RankingsEntries *SaveData_GetRankingEntries(SaveData *saveData, enum HeapID heapID);

void RankingList_ClearEntries(RankingList *list)
{
    for (int i = 0; i < MAX_RANKINGS_ENTRIES; i++) {
        RankingEntry_Clear(&list->entries[i]);
    }
}

BOOL CompareEntriesSeedsAndNames(const RankingEntry *entry0, const RankingEntry *entry1)
{
    if (entry0->seed != entry1->seed) {
        return FALSE;
    }

    if (CharCode_Compare(entry0->playerName, entry1->playerName)) {
        return FALSE;
    }

    return TRUE;
}

BOOL RankingEntryExists(RankingSortBuffer *sortBuffer, const RankingEntry *entry)
{
    for (int i = 0; i < sortBuffer->mixedEntryCount; i++) {
        if (CompareEntriesSeedsAndNames(sortBuffer->sortedEntries[i], entry)) {
            return TRUE;
        }
    }

    return FALSE;
}

void SortRankings(Rankings *rankings, RankingSortBuffer *sortBuffer, u32 seed, u8 statIndex, u8 mode, RankingsEntries **rankingsEntries, u8 playerCount, enum HeapID heapID)
{
    int i;
    RankingList *list;

    MI_CpuClear8(sortBuffer, sizeof(RankingSortBuffer));

    if (mode == RANKING_MODE_GLOBAL) {
        list = &(rankings->lists[statIndex]);

        MI_CpuCopy8(list, &(sortBuffer->list), sizeof(RankingList));

        for (i = 0; i < playerCount; i++) {
            sortBuffer->sortedEntries[sortBuffer->mixedEntryCount++] = &(rankingsEntries[i]->entries[statIndex]);
        }

        for (i = 0; i < MAX_RANKINGS_ENTRIES; i++) {
            if (!RankingEntry_HasPlayerName(&(sortBuffer->list.entries[i]))) {
                continue;
            }

            if (RankingEntryExists(sortBuffer, &(sortBuffer->list.entries[i]))) {
                continue;
            }

            sortBuffer->savedEntries[sortBuffer->savedEntryCount++] = &(sortBuffer->list.entries[i]);
        }
    } else {
        list = &(rankings->lists[statIndex + RANKING_STAT_MAX]);
        MI_CpuCopy8(list, &(sortBuffer->list), sizeof(RankingList));

        for (i = 0; i < playerCount; i++) {
            if ((rankingsEntries[i]->entries[statIndex].seed == 0) || (rankingsEntries[i]->entries[statIndex].seed != seed)) {
                continue;
            }

            sortBuffer->sortedEntries[sortBuffer->mixedEntryCount++] = &(rankingsEntries[i]->entries[statIndex]);
        }

        for (i = 0; i < MAX_RANKINGS_ENTRIES; i++) {
            if (!RankingEntry_HasPlayerName(&(sortBuffer->list.entries[i]))) {
                continue;
            }

            if (sortBuffer->list.entries[i].seed != seed) {
                continue;
            }

            if (RankingEntryExists(sortBuffer, &(sortBuffer->list.entries[i]))) {
                continue;
            }

            sortBuffer->savedEntries[sortBuffer->savedEntryCount++] = &(sortBuffer->list.entries[i]);
        }
    }

    sortBuffer->totalEntryCount = sortBuffer->mixedEntryCount + sortBuffer->savedEntryCount;

    for (i = 0; i < sortBuffer->savedEntryCount; i++) {
        sortBuffer->sortedEntries[i + sortBuffer->mixedEntryCount] = sortBuffer->savedEntries[i];
    }

    for (i = 0; i < (sortBuffer->totalEntryCount - 1); i++) {
        for (int j = (sortBuffer->totalEntryCount - 1); j > i; j--) {
            if (sortBuffer->sortedEntries[i]->recordValue >= sortBuffer->sortedEntries[j]->recordValue) {
                continue;
            }

            RankingEntry *tempEntry = sortBuffer->sortedEntries[i];

            sortBuffer->sortedEntries[i] = sortBuffer->sortedEntries[j];
            sortBuffer->sortedEntries[j] = tempEntry;
        }
    }

    RankingList_ClearEntries(list);

    for (i = 0; (i < MAX_RANKINGS_ENTRIES && i < sortBuffer->totalEntryCount); i++) {
        list->entries[i] = *(sortBuffer->sortedEntries[i]);
    }
}

void SortRankingsForStat(Rankings *rankings, u32 seed, u8 statIndex, RankingsEntries **rankingsEntries, u8 playerCount, enum HeapID heapID)
{
    RankingSortBuffer *sortBuffer = Heap_AllocAtEnd(heapID, sizeof(RankingSortBuffer));

    SortRankings(rankings, sortBuffer, seed, statIndex, RANKING_MODE_GLOBAL, rankingsEntries, playerCount, heapID);

    if (seed != 0) {
        SortRankings(rankings, sortBuffer, seed, statIndex, RANKING_MODE_GROUP, rankingsEntries, playerCount, heapID);
    }

    Heap_Free(sortBuffer);
}

void SaveData_UpdateRankings(SaveData *saveData, int participantIndex, u8 participantCount, const void **rankingData, enum HeapID heapID);

RecordPlayersInfo *Rankings_GetCurrentPlayerInfo(SaveData *saveData, int category, enum HeapID heapID);

RecordPlayersInfo *Rankings_GetConnectedPlayersInfo(Rankings *rankings, int listID, enum HeapID heapID);

void RecordPlayersInfo_Free(RecordPlayersInfo *playersInfo);

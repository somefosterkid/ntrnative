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

void RankingList_ClearEntries(RankingList *list);

BOOL CompareEntriesSeedsAndNames(const RankingEntry *entry0, const RankingEntry *entry1);

BOOL RankingEntryExists(RankingSortBuffer *sortBuffer, const RankingEntry *entry);

void SortRankings(Rankings *rankings, RankingSortBuffer *sortBuffer, u32 seed, u8 statIndex, u8 mode, RankingsEntries **rankingsEntries, u8 playerCount, enum HeapID heapID);

void SortRankingsForStat(Rankings *rankings, u32 seed, u8 statIndex, RankingsEntries **rankingsEntries, u8 playerCount, enum HeapID heapID);

void SaveData_UpdateRankings(SaveData *saveData, int participantIndex, u8 participantCount, const void **rankingData, enum HeapID heapID);

RecordPlayersInfo *Rankings_GetCurrentPlayerInfo(SaveData *saveData, int category, enum HeapID heapID);

RecordPlayersInfo *Rankings_GetConnectedPlayersInfo(Rankings *rankings, int listID, enum HeapID heapID);

void RecordPlayersInfo_Free(RecordPlayersInfo *playersInfo);


Rankings *SaveData_GetRankings(SaveData *saveData);

void RankingEntry_Clear(RankingEntry *entry);


#include "constants/dp_game_records.h"

extern const int UNK_020EEAD0[RANKING_STAT_MAX];

u32 *GetRecordValues(SaveData *saveData, enum HeapID heapID)
{
    int i;
    u32 recordValue;
    GameRecords *gameRecords = SaveData_GetGameRecords(saveData);
    u32 *recordValues = Heap_AllocAtEnd(heapID, sizeof(u32) * RANKING_STAT_MAX);

    for (i = 0; i < RANKING_STAT_MAX; i++) {
        switch (i) {
        case RANKING_STAT_BATTLE_TOWER_AVG_WIN_STREAK:
            recordValue = GameRecords_GetRecordValue(gameRecords, RECORD_BATTLE_TOWER_CHALLENGES);

            if (recordValue > 0) {
                recordValue = GameRecords_GetRecordValue(gameRecords, RECORD_BATTLE_TOWER_VICTORIES) / recordValue;
            }

            recordValues[i] = recordValue;
            break;
        case RANKING_STAT_CONTEST_WINS:
            recordValue = GameRecords_GetRecordValue(gameRecords, DP_RECORD_OFFICIAL_CONTEST_WINS);
            recordValue += GameRecords_GetRecordValue(gameRecords, DP_RECORD_LINK_CONTEST_WINS);
            recordValues[i] = recordValue;
            break;
        case RANKING_STAT_CONTEST_ENTRIES:
            recordValue = GameRecords_GetRecordValue(gameRecords, DP_RECORD_SUPER_CONTEST_PARTICIPATIONS);
            recordValue += GameRecords_GetRecordValue(gameRecords, DP_RECORD_LINK_CONTEST_PARTICIPATIONS);

            if (recordValue > 0) {
                recordValue = (recordValues[RANKING_STAT_CONTEST_WINS] * 100) / recordValue;
            }

            recordValues[i] = recordValue;
            break;
        default:
            recordValues[i] = GameRecords_GetRecordValue(gameRecords, UNK_020EEAD0[i]);
        }
    }

    return recordValues;
}

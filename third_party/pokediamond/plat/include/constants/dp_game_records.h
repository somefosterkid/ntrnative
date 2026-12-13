#ifndef POKEPLATINUM_CONSTANTS_DP_GAME_RECORDS_H
#define POKEPLATINUM_CONSTANTS_DP_GAME_RECORDS_H

/* Diamond/Pearl game record IDs (include/constants/game_stats.h) where Platinum's record enum
 * (generated/game_records.h) differs: Platinum inserts records before the contest block, so the
 * D/P contest records sit at 0x3F-0x42 instead of 90-93. D/P-only functions compiled in the
 * Platinum context use these. */

#define DP_RECORD_SUPER_CONTEST_PARTICIPATIONS 63
#define DP_RECORD_LINK_CONTEST_PARTICIPATIONS  64
#define DP_RECORD_OFFICIAL_CONTEST_WINS        65
#define DP_RECORD_LINK_CONTEST_WINS            66

#endif // POKEPLATINUM_CONSTANTS_DP_GAME_RECORDS_H

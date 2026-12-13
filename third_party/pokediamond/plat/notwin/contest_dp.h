#ifndef DP_NOTWIN_CONTEST_DP_H
#define DP_NOTWIN_CONTEST_DP_H

/* D/P game-records ids of the contest counters (arm9 Contest_EndContest: GameStats_Inc 0x3f/0x40/0x41/0x42/0x43). Platinum's
 * generated/game_records.h numbers them 90..94 (include it first). */
#undef RECORD_SUPER_CONTEST_PARTICIPATIONS
#undef RECORD_LINK_CONTEST_PARTICIPATIONS
#undef RECORD_OFFICIAL_CONTEST_WINS
#undef RECORD_LINK_CONTEST_WINS
#undef RECORD_RIBBONS_WON
#define RECORD_SUPER_CONTEST_PARTICIPATIONS 63
#define RECORD_LINK_CONTEST_PARTICIPATIONS  64
#define RECORD_OFFICIAL_CONTEST_WINS        65
#define RECORD_LINK_CONTEST_WINS            66
#define RECORD_RIBBONS_WON                  67

#endif /* DP_NOTWIN_CONTEST_DP_H */

#ifndef DP_NOTWIN_TRAINER_DATA_DP_H
#define DP_NOTWIN_TRAINER_DATA_DP_H

/* h1m: Diamond/Pearl trainer party entries (include/trainer_data.h union TrainerMon). Platinum
 * appended a u16 cbSeal to each entry; D/P has none, so every entry is 2 bytes shorter. */
typedef struct TrainerMonBase_DP {
    u16 ivScale;
    u16 level;
    u16 species;
} TrainerMonBase_DP;

typedef struct TrainerMonWithMoves_DP {
    u16 ivScale;
    u16 level;
    u16 species;
    u16 moves[LEARNED_MOVES_MAX];
} TrainerMonWithMoves_DP;

typedef struct TrainerMonWithItem_DP {
    u16 ivScale;
    u16 level;
    u16 species;
    u16 item;
} TrainerMonWithItem_DP;

typedef struct TrainerMonWithMovesAndItem_DP {
    u16 ivScale;
    u16 level;
    u16 species;
    u16 item;
    u16 moves[LEARNED_MOVES_MAX];
} TrainerMonWithMovesAndItem_DP;

#endif // DP_NOTWIN_TRAINER_DATA_DP_H

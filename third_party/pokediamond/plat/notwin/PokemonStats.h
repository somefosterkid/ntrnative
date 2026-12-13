#ifndef DP_NOTWIN_POKEMON_STATS_H
#define DP_NOTWIN_POKEMON_STATS_H

#include "generated/pokemon_stats.h"

/* The old-stats snapshot battle scripts keep in battleCtx->tmpData (Platinum declares it locally in battle_script.c). */
typedef struct PokemonStats {
    int stat[STAT_MAX];
} PokemonStats;

#endif /* DP_NOTWIN_POKEMON_STATS_H */

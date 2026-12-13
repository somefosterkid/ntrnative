/* D/P Battle Tower party eligibility: the (species, held item) pair list (Platinum battle_tower.c BattleFrontierEligibleMon) */
#ifndef DP_NOTWIN_BATTLETOWER_CHECKIFPARTYISELIGIBLE_H
#define DP_NOTWIN_BATTLETOWER_CHECKIFPARTYISELIGIBLE_H

#include <nitro.h>

typedef struct BattleFrontierEligibleMon {
    u16 species;
    u16 item;
} BattleFrontierEligibleMon;

#endif /* DP_NOTWIN_BATTLETOWER_CHECKIFPARTYISELIGIBLE_H */

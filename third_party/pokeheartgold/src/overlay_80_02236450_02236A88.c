#include "global.h"

#include "constants/heap.h"

#include "field_types_def.h"
#include "overlay_80_02236450.h"
#include "overlay_12_field_battle_dto.h"
#include "overlay_80_frontier_opponent.h"
#include "battle_tower_mode.h"
#include "save_frontier.h"
#include "overlay_80_battle_tower.h"

struct BattleTowerSave;
struct FieldBattleDTO;
struct WifiBattleTowerRecord;
enum PokemonStat {
    STAT_HP = 0,
    STAT_ATTACK = 1,
    STAT_DEFENSE = 2,
    STAT_SPEED = 3,
    STAT_SPECIAL_ATTACK = 4,
    STAT_SPECIAL_DEFENSE = 5,
    STAT_MAX = 6,
};

void ov80_02236ABC(BattleTower *battleTower, BOOL shouldRetire);
u16 ov80_02236AD8(BattleTower *battleTower, const u16 *payload);

u32 ov80_02236A88(u8 challengeMode) {
    switch (challengeMode) {
    case BATTLE_TOWER_MODE_SINGLE:
    case BATTLE_TOWER_MODE_WIFI:
        return (1 << 7) | ((0 << 0) | (1 << 0));
    case BATTLE_TOWER_MODE_DOUBLE:
        return (1 << 7) | ((1 << 1) | (1 << 0));
    case BATTLE_TOWER_MODE_MULTI:
        return (1 << 7) | ((1 << 0) | ((1 << 1) | (1 << 3) | (1 << 6)));
    case BATTLE_TOWER_MODE_LINK_MULTI:
    case BATTLE_TOWER_MODE_6:
        return ((1 << 2) | (1 << 7)) | ((1 << 1) | (1 << 0)) | (1 << 3);
    }

    return (1 << 7) | ((0 << 0) | (1 << 0));
}

void ov80_02236ABC(BattleTower *battleTower, BOOL shouldRetire) {
    battleTower->isRetiring = shouldRetire;
    battleTower->commPayload[0] = shouldRetire;
}

u16 ov80_02236AD8(BattleTower *battleTower, const u16 *payload) {
    if (battleTower->isRetiring || payload[0]) {
        return 1;
    }
    return 0;
}

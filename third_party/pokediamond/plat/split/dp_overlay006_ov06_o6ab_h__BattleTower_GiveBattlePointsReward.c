#include <nitro.h>

#include "struct_defs/battle_tower.h"

#include "generated/battle_tower_modes.h"

#include "overlay005/field_effect_manager.h"

#include "battle_tower_save.h"
#include "field_system.h"
#include "field_task.h"
#include "notwin/ov06_0224CEA4.h"

typedef BOOL (*DPTVCommercialUnlockFunc)(FieldSystem *fieldSystem);

extern const DPTVCommercialUnlockFunc ov06_02251770[11];
extern const u8 ov06_02252338[29];
extern const u8 ov06_02250C5C[];
extern const u8 ov06_02250C48[];

void ov06_02243DB8(FieldTask *task, u32 param1, u32 *winFlag);

BOOL TVCommercial_IsEligible_Never(FieldSystem *fieldSystem);

int TVCommercial_GetUnlockedMessages(FieldSystem *fieldSystem, u8 *messages);

u16 BattleTower_GiveBattlePointsReward(BattleTower *battleTower)
{
    u16 battlePoints = 0;

    if (battleTower->challengeMode == BATTLE_TOWER_MODE_5) {
        return 0;
    }

    if (battleTower->challengeMode == BATTLE_TOWER_MODE_WIFI) {
        battlePoints = ov06_02250C5C[WifiBattleTowerRecord_UpdateRank(battleTower->wifiRecord, 0)];
    } else {
        u16 roomNum = WifiBattleTowerRecord_UpdateRoomNum(battleTower->wifiRecord, battleTower->challengeMode, 0);

        if (battleTower->beatPalmer) {
            battlePoints = 20;
        } else if (roomNum >= 7) {
            battlePoints = 7;
        } else {
            battlePoints = ov06_02250C48[roomNum];
        }
    }

    WifiBattleTowerRecord_UpdateBattlePoints(battleTower->wifiRecord, battlePoints, BATTLE_POINTS_FUNC_ADD);
    return battlePoints;
}

void ov06_0224CEA4(DPFieldEffectQuadModelResources *resources);

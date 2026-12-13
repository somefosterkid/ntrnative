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

int TVCommercial_GetUnlockedMessages(FieldSystem *fieldSystem, u8 *messages)
{
    int i, count;
    BOOL flags[NELEMS(ov06_02251770)];

    for (i = 0; i < NELEMS(ov06_02251770); i++) {
        flags[i] = ov06_02251770[i](fieldSystem);
    }

    for (i = 0, count = 0; i < NELEMS(ov06_02252338); i++) {
        if (flags[ov06_02252338[i]]) {
            messages[count] = i;
            count++;
        }
    }

    return count;
}

u16 BattleTower_GiveBattlePointsReward(BattleTower *battleTower);

void ov06_0224CEA4(DPFieldEffectQuadModelResources *resources);

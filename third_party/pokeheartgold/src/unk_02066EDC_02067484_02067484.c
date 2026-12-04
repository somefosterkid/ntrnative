#include "global.h"

#include "battle/battle_setup.h"
#include "field_system.h"
#include "field_types_def.h"
#include "scrcmd_9.h"
#include "unk_02066EDC.h"

void sub_02067484(FieldSystem *fieldSystem, struct BattleSetupSub_138 *arg1) {
    BattleTower *frontierFieldSystem;

    frontierFieldSystem = fieldSystem->frontierFsys;
    frontierFieldSystem->unk_24 += arg1->unk_0;
    frontierFieldSystem->unk_28 += arg1->unk_4;
    frontierFieldSystem->unk_26 += arg1->unk_8;
}

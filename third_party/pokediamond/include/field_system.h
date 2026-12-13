#ifndef POKEDIAMOND_FIELD_SYSTEM_H
#define POKEDIAMOND_FIELD_SYSTEM_H

#include "global.h"

#include "bg_window.h"
#include "camera.h"
#include "field_types_def.h"
#include "player_avatar.h"
#include "save.h"
#include "task.h"

#include "../layer/location.h"

#include "../layer/field_system.h"
#include "../layer/field_system_sub2.h"

typedef struct UnkStruct_020464D4 {
    u16 unk0[4];
    u8 padding[0x108];
} UnkStruct_020464D4;

/* partial view of Platinum's BattleTower (the full definition is not in the layer yet): FieldSystem.battleTower points at it */
typedef struct BattleTower {
    u8 padding[0x24];
    u16 unk_24;
    u16 unk_26;
    u16 unk_28;
    u8 padding2[0x66];
    UnkStruct_020464D4 unk90[1]; // todo find size
} BattleTower;

#endif // POKEDIAMOND_FIELD_SYSTEM_H

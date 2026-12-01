#include "global.h"

#include "heap.h"
#include "overlay_80_022384D8.h"
#include "sys_task.h"
#include "sys_task_api.h"
#include "overlay_86_frontier_records_app.h"
#include "battle_frontier_stats.h"

struct UnkStruct_ov17_0224DF54_t;
typedef struct {
    u16 unk_00;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08_0 : 1;
    u8 unk_08_1 : 1;
    u8 unk_08_2 : 1;
    u8 : 5;
} UnkStruct_ov17_0224EDE0;
typedef struct UnkStruct_ov17_0224DF54_t UnkStruct_ov17_0224DF54;
typedef struct {
    SysTask *unk_00;
    UnkStruct_ov17_0224DF54 *unk_04;
    UnkStruct_ov17_0224EDE0 unk_08;
    u8 unk_11;
    u8 unk_12;
} UnkStruct_ov17_0224D69C;

void ov80_022385C4(UnkStruct_ov17_0224D69C *param0);

void ov80_022385C4(UnkStruct_ov17_0224D69C *param0) {
    SysTask_Destroy(param0->unk_00);
    Heap_Free(param0);
}

u16 ov80_022385D8(u8 facility) {
    u16 index;

    switch (facility) {
    case FACILITY_FACTORY:
        index = STAT_FACTORY_LATEST_STREAK_50_MULTI_WFC;
        break;
    case FACILITY_FACTORY_OPEN:
        index = STAT_FACTORY_LATEST_STREAK_OPEN_MULTI_WFC;
        break;
    case FACILITY_CASTLE:
        index = STAT_CASTLE_LATEST_STREAK_MULTI_WFC;
        break;
    case FACILITY_HALL:
        index = STAT_HALL_LATEST_STREAK_MULTI_WFC;
        break;
    case FACILITY_ARCADE:
        index = STAT_ARCADE_LATEST_STREAK_MULTI_WFC;
        break;
    case FACILITY_TOWER:
        index = STAT_TOWER_LATEST_STREAK_MODE_6;
        break;
    }

    return index;
}

u16 ov80_02238610(u8 facility) {
    u16 index;

    switch (facility) {
    case FACILITY_FACTORY:
        index = STAT_FACTORY_50_WFC_STREAK_ACTIVE;
        break;
    case FACILITY_FACTORY_OPEN:
        index = STAT_FACTORY_OPEN_WFC_STREAK_ACTIVE;
        break;
    case FACILITY_CASTLE:
        index = STAT_CASTLE_WFC_STREAK_ACTIVE;
        break;
    case FACILITY_HALL:
        index = STAT_HALL_WFC_STREAK_ACTIVE;
        break;
    case FACILITY_ARCADE:
        index = STAT_ARCADE_WFC_STREAK_ACTIVE;
        break;
    case FACILITY_TOWER:
        index = STAT_TOWER_WFC_STREAK_ACTIVE;
        break;
    }

    return index;
}

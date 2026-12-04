#include "global.h"

#include "overlay_80_0222AEF8.h"
#include "save.h"
#include "pokemon_types_def.h"
#include "overlay_12_field_battle_dto.h"
#include "overlay_80_frontier_opponent.h"
#include "unk_02035900.h"
#include "save_frontier.h"
#include "overlay_80_battle_hall.h"

struct BattleHallSave;

struct FieldBattleDTO;

struct Party;

struct Pokemon;


u16 sub_0203769C(void);

BOOL ov80_0222B024(BattleHall *battleHall, u8 param1);

void ov80_0222AF84(int netID, int unused, void *trainerIDs, void *battleHall) {
    int i, dummy;
    BattleHall *battleHall_dupe = battleHall;
    const u16 *trainerIDs_dupe = trainerIDs;

    dummy = 0;
    battleHall_dupe->msgsReceived++;

    if (sub_0203769C() == netID || sub_0203769C() == 0) {
        return;
    }

    for (i = 0; i < (10 * 2); i++) {
        battleHall_dupe->trainerIDs[i] = trainerIDs_dupe[i + dummy];
    }

    dummy += (10 * 2);
}


BOOL ov80_0222AFB8(BattleHall *battleHall);

BOOL ov80_0222AFB8(BattleHall *battleHall) {
    int i, dummy;
    u16 *data;
    int result, dataSize = ((int)(sizeof(battleHall->commBuffer) / sizeof(*(battleHall->commBuffer))));
    data = battleHall->commBuffer;
    dummy = 0;

    for (i = 0; i < (10 * 2); i++) {
        data[i] = battleHall->monIndices[i];
    }

    dummy += (10 * 2);

    if (sub_02037030(36, data, dataSize) == 1) {
        result = 1;
    } else {
        result = 0;
    }

    return result;
}

void ov80_0222AFEC(int netID, int unused, void *monIndices, void *battleHall) {
    int i, dummy;
    BattleHall *battleHall_dupe = battleHall;
    const u16 *monIndices_dupe = monIndices;

    dummy = 0;
    battleHall_dupe->msgsReceived++;

    if (sub_0203769C() == netID || sub_0203769C() == 0) {
        return;
    }

    for (i = 0; i < (10 * 2); i++) {
        battleHall_dupe->monIndices[i] = monIndices_dupe[i];
    }

    dummy += (10 * 2);
}

BOOL ov80_0222B024(BattleHall *battleHall, u8 param1) {
    u16 *data;
    int result, dataSize = ((int)(sizeof(battleHall->commBuffer) / sizeof(*(battleHall->commBuffer))));
    data = battleHall->commBuffer;

    *data = param1;

    if (sub_02037030(37, data, dataSize) == 1) {
        result = 1;
    } else {
        result = 0;
    }

    return result;
}

void ov80_0222B048(int netID, int unused, void *param2, void *battleHall) {
    BattleHall *battleHall_dupe = battleHall;
    const u16 *param2_dupe = param2;

    battleHall_dupe->msgsReceived++;

    if (sub_0203769C() == netID) {
        return;
    }

    battleHall_dupe->unk_D88 = *param2_dupe;
}

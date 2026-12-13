#include "unk_0205FA2C.h"

#include "global.h"

#include "battle_setup.h"
#include "overlay_manager.h"
#include "unk_0202A1E0.h"
#include "unk_020337E8.h"

extern OverlayManagerTemplate gPokemonPartyAppTemplate;
extern OverlayManagerTemplate gPokemonSummaryScreenApp;
extern u32 PokemonSummaryScreen_ShowContestData(struct SaveData *save);
extern void PokemonSummaryScreen_FlagVisiblePages(struct UnkPlayerStruct2_0205FA2C *ptr, const u8 param1[12]);
extern void PokemonSummaryScreen_SetPlayerProfile(struct UnkPlayerStruct2_0205FA2C *ptr, PlayerProfile *player_data);
extern u32 *sub_02038790(struct FieldSystem *fieldSystem, u16 param1, u16 param2);
extern u16 *GetVarPointer(struct FieldSystem *fieldSystem, u16);
extern u16 BattleTower_ReceivePlayerData(struct FieldSystem *fieldSystem, u8 *param1);
extern u16 BattleTower_ReceiveTrainers(struct FieldSystem *fieldSystem, u8 *param1);
extern u16 BattleTower_ReceiveShouldRetire(struct FieldSystem *fieldSystem, u8 *param1);
struct Underground;
extern struct Underground *SaveData_GetUnderground(struct SaveData *save);
extern u32 Underground_IsRoomForGoodsInPC(struct Underground *param0, u32 param1);

const u8 UNK_020F7454[] = {
    0x00,
    0x01,
    0x02,
    0x04,
    0x03,
    0x05,
    0x06,
    0x07,
    0x08,
};

u32 sub_0205FA2C(
    struct UnkCallbackStruct1_0205FA2C *param0, struct FieldSystem *fieldSystem, enum HeapID heapID) {
    struct UnkPlayerStruct1_0205FA2C *ptr = (struct UnkPlayerStruct1_0205FA2C *)Heap_AllocAtEnd(
        heapID, sizeof(struct UnkPlayerStruct1_0205FA2C));

    struct SaveData *save = fieldSystem->saveData;
    MI_CpuFill8(ptr, 0, sizeof(struct UnkPlayerStruct1_0205FA2C));

    ptr->options = Save_PlayerData_GetOptionsAddr(save);

    ptr->player_party = SaveArray_Party_Get(save);

    ptr->bag = Save_Bag_Get(save);

    ptr->unk21 = 0;
    ptr->unk20 = param0->unk08;
    ptr->unk32 = param0->unk0a;
    ptr->unk322 = param0->unk0b;
    ptr->unk33 = param0->unk0c;
    ptr->unk22 = param0->unk0d;

    for (u8 i = 0; i < 6; i++) {
        ptr->unk2c[i] = param0->unk0e[i];
    }

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, ptr);

    *param0->unk14 = ptr;

    return 1;
}

u32 sub_0205FAD8(
    struct UnkCallbackStruct1_0205FA2C *param0, struct FieldSystem *fieldSystem) {
    if (FieldSystem_ApplicationIsRunning(fieldSystem)) {
        return 1;
    }

    struct UnkPlayerStruct1_0205FA2C *ptr = (struct UnkPlayerStruct1_0205FA2C *)*param0->unk14;

    u8 r1 = ptr->unk22;
    if (r1 != 6) {
        if (r1 == 7) {
            param0->unk00 = 0;
            return 4;
        }
    } else {
        param0->unk00 = 1;
        return 4;
    }

    MI_CpuCopy8(ptr->unk2c, param0->unk0e, sizeof(param0->unk0e));

    param0->unk0d = ptr->unk22;
    Heap_Free(ptr);

    *param0->unk14 = NULL;

    return 2;
}

u32 sub_0205FB34(
    struct UnkCallbackStruct1_0205FA2C *param0, struct FieldSystem *fieldSystem, enum HeapID heapID) {
    struct SaveData *save = fieldSystem->saveData;

    struct UnkPlayerStruct2_0205FA2C *ptr = (struct UnkPlayerStruct2_0205FA2C *)Heap_AllocAtEnd(
        heapID, sizeof(struct UnkPlayerStruct2_0205FA2C));
    MI_CpuFill8(ptr, 0, sizeof(struct UnkPlayerStruct2_0205FA2C));

    ptr->options = Save_PlayerData_GetOptionsAddr(save);
    ptr->player_party = SaveArray_Party_Get(save);
    ptr->IsNatDex = SaveArray_IsNatDexEnabled(save);
    ptr->unk2c = PokemonSummaryScreen_ShowContestData(save);

    ptr->unk11 = 1;
    ptr->unk14 = param0->unk0d;

    ptr->party_count = (u8)Party_GetCount(ptr->player_party);

    ptr->unk18 = 0;
    ptr->unk12 = param0->unk09;

    ptr->unk20 = SaveData_GetRibbons(save);

    PokemonSummaryScreen_FlagVisiblePages(ptr, UNK_020F7454);

    PokemonSummaryScreen_SetPlayerProfile(ptr, Save_PlayerData_GetProfile(save));

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonSummaryScreenApp, ptr);

    *param0->unk14 = ptr;

    return 3;
}

u32 sub_0205FBC0(
    struct UnkCallbackStruct1_0205FA2C *param0, struct FieldSystem *fieldSystem) {
    if (FieldSystem_ApplicationIsRunning(fieldSystem)) {
        return 3;
    }

    struct UnkPlayerStruct2_0205FA2C *ptr = (struct UnkPlayerStruct2_0205FA2C *)*param0->unk14;
    param0->unk0d = ptr->unk14;
    Heap_Free(ptr);

    *param0->unk14 = NULL;

    return 0;
}

BOOL sub_0205FBE8(struct FieldTask *taskManager) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    struct UnkCallbackStruct1_0205FA2C *res2 = (struct UnkCallbackStruct1_0205FA2C *)TaskManager_GetEnvironment(taskManager);
    switch (res2->unk04) {
    case 0:
        res2->unk04 = sub_0205FA2C(res2, fieldSystem, HEAP_ID_FIELD);
        break;
    case 1:
        res2->unk04 = sub_0205FAD8(res2, fieldSystem);
        break;
    case 2:
        res2->unk04 = sub_0205FB34(res2, fieldSystem, HEAP_ID_FIELD);
        break;
    case 3:
        res2->unk04 = sub_0205FBC0(res2, fieldSystem);
        break;
    case 4:
        Heap_Free(res2);
        return TRUE;
    }

    return FALSE;
}

void BattleTower_SelectPokemon(struct FieldTask *taskManager,
    void **param1,
    u8 param2,
    u8 param3,
    u8 param4,
    u8 param5,
    u8 param6,
    u8 param7) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);

    struct UnkCallbackStruct1_0205FA2C *ptr = (struct UnkCallbackStruct1_0205FA2C *)Heap_Alloc(
        HEAP_ID_FIELD, sizeof(struct UnkCallbackStruct1_0205FA2C));
    MI_CpuFill8(ptr, 0, sizeof(struct UnkCallbackStruct1_0205FA2C));

    ptr->unk08 = param2;
    ptr->unk09 = param3;
    ptr->unk0a = param4;
    ptr->unk0b = param5;
    ptr->unk0c = param6;
    ptr->unk0d = param7;
    ptr->unk14 = param1;

    TaskManager_Call(fieldSystem->task, &sub_0205FBE8, ptr);
}

u32 sub_0205FC9C(
    struct UnkCallbackStruct2_0205FA2C *param0, struct FieldSystem *fieldSystem) {
    if (sub_0203384C(fieldSystem->saveData)) {

        param0->unk08 = sub_02038790(fieldSystem, param0->unk12, param0->unk14);
        return 1;
    }

    param0->unk00 = 1;
    return 2;
}

u32 sub_0205FCC4(
    struct UnkCallbackStruct2_0205FA2C *param0, struct FieldSystem *fieldSystem) {
    if (FieldSystem_ApplicationIsRunning(fieldSystem)) {
        return 1;
    }

    param0->unk00 = param0->unk08[8];
    Heap_Free(param0->unk08);

    return 2;
}

BOOL sub_0205FCE8(struct FieldTask *taskManager) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    struct UnkCallbackStruct2_0205FA2C *res2 = (struct UnkCallbackStruct2_0205FA2C *)TaskManager_GetEnvironment(taskManager);

    switch (res2->unk04) {
    case 0:
        res2->unk04 = sub_0205FC9C(res2, fieldSystem);
        break;
    case 1:
        res2->unk04 = sub_0205FCC4(res2, fieldSystem);
        break;
    case 2:
        u16 *var = GetVarPointer(fieldSystem, res2->unk10);
        *var = (u16)res2->unk00;
        Heap_Free(res2);

        return TRUE;
    }

    return FALSE;
}

void sub_0205FD38(struct FieldTask *taskManager, u16 param1, u16 param2, u16 param3) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    struct UnkCallbackStruct2_0205FA2C *ptr = (struct UnkCallbackStruct2_0205FA2C *)Heap_Alloc(
        HEAP_ID_FIELD, sizeof(struct UnkCallbackStruct2_0205FA2C));
    MI_CpuFill8(ptr, 0, sizeof(struct UnkCallbackStruct2_0205FA2C));

    ptr->unk12 = param1;
    ptr->unk14 = param3;
    ptr->unk10 = param2;

    TaskManager_Call(fieldSystem->task, &sub_0205FCE8, (u32 *)ptr);
}

BOOL sub_0205FD70(struct FieldTask *taskManager) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    u16 *res2 = (u16 *)TaskManager_GetEnvironment(taskManager);
    u8 *res3 = sub_020316E0(1 - CommSys_CurNetId());
    if (res3 == NULL) {
        return FALSE;
    }

    u16 *var = GetVarPointer(fieldSystem, res2[1]);
    switch (res2[0]) {
    case 0:
        *var = BattleTower_ReceivePlayerData(fieldSystem, res3);
        break;
    case 1:
        *var = BattleTower_ReceiveTrainers(fieldSystem, res3);
        break;
    case 2:
        *var = BattleTower_ReceiveShouldRetire(fieldSystem, res3);
        break;
    }

    Heap_Free(res2);

    return TRUE;
}

void sub_0205FDDC(struct FieldTask *taskManager, u16 param1, u16 param2) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);

    u16 *ptr = Heap_Alloc(HEAP_ID_FIELD, 2 * sizeof(u16));
    MI_CpuFill8(ptr, 0, 2 * sizeof(u16));

    ptr[0] = param1;
    ptr[1] = param2;

    TaskManager_Call(fieldSystem->task, &sub_0205FD70, (u32 *)ptr);
}

u32 sub_0205FE10(struct SaveData *save) {

    u16 res = (u16)GameStats_GetCapped(Save_GameStats_Get(save), 0x35);
    if (res < 20) {
        return 0;
    }

    struct FrontierData *frontierData = Save_FrontierData_Get(save);

    BOOL flagD = (u8)FrontierData_SetFlag(frontierData, 0xd, DATA_GET);
    BOOL flag0 = (u8)FrontierData_SetFlag(frontierData, 0, DATA_GET);
    BOOL flag1 = (u8)FrontierData_SetFlag(frontierData, 1, DATA_GET);

    BOOL flagE = (u8)FrontierData_SetFlag(frontierData, 0xe, DATA_GET);
    BOOL flag2 = (u8)FrontierData_SetFlag(frontierData, 2, DATA_GET);
    BOOL flag3 = (u8)FrontierData_SetFlag(frontierData, 3, DATA_GET);

    if (flagD && flag0 && flag1) {
        return 0;
    }

    struct Underground *res9 = SaveData_GetUnderground(save);
    if (!flagD) {
        if (Underground_IsRoomForGoodsInPC(res9, 0x55) != 0) {
            FrontierData_SetFlag(frontierData, 0xd, DATA_SET);
            return 1;
        }

        if (!flagE) {
            FrontierData_SetFlag(frontierData, 0xe, DATA_SET);
        }

        return 4;
    }

    if (res < 50) {
        return 0;
    }

    if (!flag0) {
        if (Underground_IsRoomForGoodsInPC(res9, 0x56) != 0) {
            FrontierData_SetFlag(frontierData, 0, DATA_SET);
            return 2;
        }

        if (!flag2) {
            FrontierData_SetFlag(frontierData, 2, DATA_SET);
        }

        return 4;
    }

    if (res < 100 || flag1) {
        return 0;
    }

    if (Underground_IsRoomForGoodsInPC(res9, 0x57) != 0) {
        FrontierData_SetFlag(frontierData, 1, DATA_SET);
        return 3;
    }

    if (!flag3) {
        FrontierData_SetFlag(frontierData, 3, DATA_SET);
    }

    return 4;
}

u32 sub_0205FF5C(struct SaveData *save) {
    u16 res = (u16)GameStats_GetCapped(Save_GameStats_Get(save), 0x35);
    if (res < 20) {
        return 0;
    }

    struct FrontierData *frontierData = Save_FrontierData_Get(save);

    BOOL flagD = (u8)FrontierData_SetFlag(frontierData, 0xd, DATA_GET);
    BOOL flag0 = (u8)FrontierData_SetFlag(frontierData, 0, DATA_GET);
    BOOL flag1 = (u8)FrontierData_SetFlag(frontierData, 1, DATA_GET);

    BOOL flagE = (u8)FrontierData_SetFlag(frontierData, 0xe, DATA_GET);
    BOOL flag2 = (u8)FrontierData_SetFlag(frontierData, 2, DATA_GET);
    BOOL flag3 = (u8)FrontierData_SetFlag(frontierData, 3, DATA_GET);

    if (flagD && flag0 && flag1) {
        return 0;
    }

    if (!flagD) {
        if (flagE) {
            return 4;
        }

        return 1;
    }

    if (res < 50) {
        return 0;
    }

    if (!flag0) {
        if (flag2) {
            return 5;
        }

        return 2;
    }

    if (res < 100) {
        return 0;
    }

    if (flag1) {
        return 0;
    }

    if (flag3) {
        return 6;
    }

    return 3;
}

void sub_02060044(FieldSystem *fieldSystem, BattleSetupUnkSub138 *battleSetupSub) {
    BattleTower *unkA8 = fieldSystem->battleTower;
    unkA8->unk_24 += battleSetupSub->unk0;
    unkA8->unk_28 += battleSetupSub->unk4;
    unkA8->unk_26 += battleSetupSub->unk8;
}

u32 sub_02060064(u32 param0) {
    return param0 * 0x02E90EDD + 1;
}

u32 sub_02060070(u32 param0) {
    return param0 * 0x5D588B65 + 1;
}

u32 sub_0206007C(struct SaveData *save) {
    u32 res = sub_02060070(RecordMixedRNG_GetRand(SaveData_GetRecordMixedRNG(save)));

    FrontierData_SetField_0x4(Save_FrontierData_Get(save), res);

    return res;
}

u32 sub_020600A0(struct SaveData *save) {
    struct FrontierData *frontierData = Save_FrontierData_Get(save);

    u32 res2 = sub_02060070(FrontierData_GetField_0x4(frontierData));

    FrontierData_SetField_0x4(frontierData, res2);
    u32 res3 = sub_02060064(res2);

    SaveStruct23_Substruct1_SetField(SaveStruct23_GetSubstruct1(save), FIELD_0x28, &res3);

    return res3;
}

u32 sub_020600DC(struct SaveData *save) {
    struct FrontierData *frontierData = Save_FrontierData_Get(save);

    struct SaveStruct23_Substruct1 *saveStruct23_substruct1 = SaveStruct23_GetSubstruct1(save);

    u32 res3 = sub_02060064(FrontierData_GetField_0x4(frontierData));

    int i = 0;
    int res4 = FrontierData_SetField_0xC(frontierData, (u16)SaveStruct23_Substruct1_GetField(saveStruct23_substruct1, FIELD_0x0_2, 0), DATA_GET) * 0x18;

    for (i = 0; i < res4; i++) {
        res3 = sub_02060064(res3);
    }

    SaveStruct23_Substruct1_SetField(SaveStruct23_GetSubstruct1(save), FIELD_0x28, &res3);

    return res3;
}

BOOL FieldSystem_IsInBattleTowerSalon(u32 **param0) {
    if (param0[7][0] == SPECIES_ARCEUS) {
        return TRUE;
    }

    return FALSE;
}

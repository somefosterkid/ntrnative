#include "overlay006/ov6_022489E4.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_020954F0.h"

#include "overlay006/struct_ov6_02248BE8.h"
#include "overlay006/struct_ov6_02248DD8.h"

#include "chatot_cry.h"
#include "communication_system.h"
#include "contest.h"
#include "heap.h"
#include "pokemon.h"
#include "string_gf.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03[1];
} UnkStruct_ov6_02248A94;

int ov6_02248A94(UnkStruct_ov6_02248A94 *param0[4], int connectionCount, u8 *param2);

void ov6_022489E4(int param0, int param1, void *param2, void *param3);

BOOL ov6_02248A64(Contest *param0);

int ov6_02248A94(UnkStruct_ov6_02248A94 *param0[4], int connectionCount, u8 *param2);

void ov6_02248AC8(int param0, int param1, void *param2, void *param3);

BOOL ov6_02248AF0(Contest *param0, int param1, const Pokemon *param2);

void ov6_02248B30(int param0, int param1, void *param2, void *param3);

BOOL ov6_02248B70(Contest *param0, Pokemon **param1);

void ov6_02248BC0(int param0, int param1, void *param2, void *param3);

BOOL ov6_02248BE8(Contest *param0, int param1, const UnkStruct_ov6_02248BE8 *param2);

void ov6_02248C28(int param0, int param1, void *param2, void *param3);

BOOL ov6_02248C68(Contest *param0, int param1, const UnkStruct_020954F0 *param2);

void ov6_02248CBC(int param0, int param1, void *param2, void *param3);

BOOL ov6_02248CE8(Contest *contest, int param1, const String *trainerNames);

void ov6_02248D38(int param0, int param1, void *param2, void *param3)
{
    Contest *v0 = param3;
    int v1;
    int v2;
    u8 *v3;

    v1 = ChatotCry_SaveSize();
    v3 = param2;
    v2 = v3[v1];

    MI_CpuCopy8(param2, v0->chatotCry[v2], v1);

    v0->unk_568++;
}

BOOL ov6_02248D64(Contest *param0, int param1, void *param2)
{
    u8 *v0;
    int v1;
    int v2;

    v1 = ChatotCry_SaveSize();
    v0 = param0->unk_569;

    if (param2 != NULL) {
        MI_CpuCopy8(param2, v0, v1);
    }

    v0[v1] = param1;

    if (CommSys_SendDataHuge(36, v0, v1 + 1) == 1) {
        v2 = 1;
    } else {
        v2 = 0;
    }

    return v2;
}

void ov6_02248DA0(int param0, int param1, void *param2, void *param3)
{
    Contest *contest = param3;
    int v1;
    int contestantID;
    u8 *v3;
    UnkStruct_ov6_02248DD8 *v4;

    v1 = sizeof(UnkStruct_ov6_02248DD8);
    v4 = param2;
    v3 = param2;
    contestantID = v3[v1];

    contest->unk_00.trainerGenders[contestantID] = v4->trainerGender;
    contest->unk_00.unk_FC[contestantID] = v4->unk_01;
    contest->unk_00.monContestFame[contestantID] = v4->monContestFame;
    contest->unk_00.contestantObjEventGFX[contestantID] = v4->contestantObjEventGFX;
    contest->unk_568++;
}

BOOL ov6_02248DD8(Contest *param0, int param1, const UnkStruct_ov6_02248DD8 *param2)
{
    u8 *v0;
    int v1;
    int v2;

    v1 = sizeof(UnkStruct_ov6_02248DD8);
    v0 = Heap_Alloc(HEAP_ID_20, v1 + 1);
    MI_CpuCopy8(param2, v0, v1);
    v0[v1] = param1;

    if (CommSys_SendData(37, v0, v1 + 1) == 1) {
        v2 = 1;
    } else {
        v2 = 0;
    }

    Heap_Free(v0);
    return v2;
}

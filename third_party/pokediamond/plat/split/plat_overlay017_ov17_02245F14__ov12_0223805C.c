#include "overlay017/ov17_02245F14.h"

#include <nitro.h>
#include <string.h>

#include "overlay017/ov17_022413D8.h"
#include "overlay017/ov17_02243AC4.h"
#include "overlay017/struct_ov17_022444BC.h"
#include "overlay017/struct_ov17_022463C4.h"
#include "overlay017/struct_ov17_02246540.h"
#include "overlay017/struct_ov17_02246F24.h"

#include "contest.h"
#include "move_table.h"
#include "unk_02094EDC.h"

typedef int (*UnkFuncPtr_ov17_02253AF8)(UnkStruct_ov17_02246F24 *, UnkStruct_ov17_02246540 *, int, int, int);

typedef struct {
    UnkFuncPtr_ov17_02253AF8 unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06[2];
} UnkStruct_ov17_02253AF8;

void ov17_02246540(UnkStruct_ov17_02246540 *param0);
int ov17_02246578(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246668(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246774(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_022467CC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246830(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246834(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_0224687C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_022468D4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246918(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246960(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_022469DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_022469FC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246A50(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246AB0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246B74(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246BC0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246C10(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246C4C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246C88(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246CDC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246DA4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246E08(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);
int ov17_02246E68(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

extern __attribute__((aligned(4))) const u8 Unk_ov17_02253AEC[4];

extern const UnkStruct_ov17_02253AF8 Unk_ov17_02253AF8[CONTEST_EFFECT_MAX];

// This seems to be using 30000 as a NULL value
void ov17_02245F14(UnkStruct_ov17_022444BC *param0, int contestMoveEffect, int param2, int param3, int param4, int moveID, int param6)
{
    param0->unk_12 = contestMoveEffect;
    param0->unk_13 = param2;

    if (param3 != 30000) {
        param0->unk_0C.unk_00 = param3;
    }

    if (param4 != 30000) {
        param0->unk_0C.unk_01 = param4;
    }

    if (moveID != 30000) {
        param0->unk_0C.moveID = moveID;
    }

    if (param6 != 30000) {
        param0->unk_0C.unk_04 = param6;
    }
}

void ov17_02245F44(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1)
{
    int contestantID;

    *param1 = param0->unk_220.unk_30;

    ov17_02246540(param1);
    MI_CpuClear8(param1->unk_00, sizeof(UnkStruct_ov17_022444BC) * 4);

    for (contestantID = 0; contestantID < CONTEST_NUM_PARTICIPANTS; contestantID++) {
        ov17_02243120(param0, &param1->unk_00[contestantID].unk_0C, contestantID);

        param1->unk_00[contestantID].unk_03 = param0->unk_220.unk_0E[contestantID];
        param1->unk_00[contestantID].moveID = param0->unk_220.moveIDs[contestantID];
        param1->unk_00[contestantID].contestMoveEffect = MoveTable_LoadParam(param1->unk_00[contestantID].moveID, MOVEATTRIBUTE_CONTEST_EFFECT);
        param1->unk_00[contestantID].unk_09 = ov17_02243AC4(&param0->unk_220, contestantID);
    }
}

void ov17_02245FB4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        param1->unk_00[v0].unk_28_8 = param1->unk_00[v0].unk_28_4;
        param1->unk_00[v0].unk_28_10 = param1->unk_00[v0].unk_28_6;
    }

    for (v0 = 0; v0 < (1 + 2); v0++) {
        param1->unk_B0[v0] = param0->unk_220.unk_22[v0];
        param1->unk_B3[v0] = param0->unk_220.unk_22[v0];
    }
}

void ov17_02246018(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID)
{
    int v0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        param0->unk_220.unk_22[v0] = param1->unk_B3[v0];

        if (param0->unk_220.unk_22[v0] >= (10 * 5)) {
            param0->unk_220.unk_22[v0] = 0;
        }
    }
}

void ov17_02246044(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_220.unk_12[v0] += param1->unk_00[v0].unk_18;
        param0->unk_220.unk_1A[v0] = param1->unk_00[v0].unk_18;
    }

    param0->unk_220.unk_30 = *param1;
}

void ov17_02246090(UnkStruct_ov17_02246540 *param0, int contestantID)
{
    int v0;

    param0->unk_00[contestantID].unk_1A = param0->unk_00[contestantID].unk_18;
    param0->unk_00[contestantID].unk_1E = 0;
    param0->unk_00[contestantID].unk_20 = 0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        param0->unk_B0[v0] = param0->unk_B3[v0];
    }

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_00[v0].unk_14 = 0;
        param0->unk_00[v0].unk_12 = 0;
    }
}

void ov17_022460C8(UnkStruct_ov17_02246540 *param0)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_00[v0].unk_1C = param0->unk_00[v0].unk_18;
    }
}

void ov17_022460DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID);

void ov17_02246138(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID);

void ov17_02246160(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, int param3);

void ov17_02246228(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, int param3);

BOOL ov17_022462A4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, int param3);

BOOL ov17_02246304(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, int param3);

BOOL ov17_02246364(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, int param3);

void ov17_022463C4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, UnkStruct_ov17_022463C4 *param3);

void ov17_02246518(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, UnkStruct_ov17_022463C4 *param3);

void ov17_02246540(UnkStruct_ov17_02246540 *param0);

int ov17_02246578(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246668(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246774(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_022467CC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246830(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246834(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_0224687C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_022468D4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246918(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246960(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_022469DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_022469FC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246A50(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246AB0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246B74(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246BC0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246C10(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246C4C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246C88(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246CDC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246DA4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246E08(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246E68(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

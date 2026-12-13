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
void ov17_02245F14(UnkStruct_ov17_022444BC *param0, int contestMoveEffect, int param2, int param3, int param4, int moveID, int param6);

void ov17_02245F44(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1);

void ov17_02245FB4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID);

void ov17_02246018(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID);

void ov17_02246044(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1);

void ov17_02246090(UnkStruct_ov17_02246540 *param0, int contestantID);

void ov17_022460C8(UnkStruct_ov17_02246540 *param0);

void ov17_022460DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID);

void ov17_02246138(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID);

void ov17_02246160(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, int param3);

void ov17_02246228(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, int param3);

BOOL ov17_022462A4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, int param3);

BOOL ov17_02246304(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, int param3);

BOOL ov17_02246364(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, int param3);

void ov17_022463C4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, UnkStruct_ov17_022463C4 *param3)
{
    int v0, v1, v2;

    ov17_02246090(param1, contestantID);

    param3->actingMessagesID = ACTING_COMPETITION_MESSAGE_NONE;
    param3->actingMessagesID2 = ACTING_COMPETITION_MESSAGE_NONE;

    v1 = param0->unk_220.unk_0E[contestantID];
    v2 = ov17_02243AF0(param0->unk_00->unk_00.contestType, param1->unk_00[contestantID].moveID, v1, param0->unk_00->unk_00.unk_10E);

    if ((v2 > 0) && (param1->unk_00[contestantID].unk_28_1 == 0)) {
        param1->unk_B3[v1] += v2;

        if (param1->unk_B3[v1] >= (10 * 5)) {
            param1->unk_B3[v1] = (10 * 5);
        }
    } else if ((v2 < 0) && (param1->unk_00[contestantID].unk_28_2 == 0) && (param1->unk_B3[v1] > 0)) {
        param1->unk_B3[v1] += v2;

        if (param1->unk_B3[v1] <= 0) {
            param1->unk_B3[v1] = 0;
        }
    } else {
        v2 = 0;
    }

    if (param1->unk_B3[v1] >= (10 * 5)) {
        if (v1 == param0->unk_00->unk_00.unk_10E) {
            param1->unk_00[contestantID].unk_08 = (10 * 8);
        } else {
            param1->unk_00[contestantID].unk_08 = (10 * 5);
        }
    }

    param3->unk_06.unk_04 = param1->unk_00[contestantID].unk_08 / 10;

    if (v2 > 0) {
        param3->actingMessagesID = Contest_GetActingCompetitionMessageGoodMoveType(MoveTable_LoadParam(param1->unk_00[contestantID].moveID, MOVEATTRIBUTE_CONTEST_TYPE));

        switch (param1->unk_B3[v1] / 10) {
        case 2:
            break;
        case 3:
            break;
        case 4:
            param3->actingMessagesID2 = ACTING_COMPETITION_MESSAGE_AUDIENCE_IS_PRETTY_EXCITED;
            break;
        case 5:
            param3->actingMessagesID2 = ACTING_COMPETITION_MESSAGE_AUDIENCE_IS_GOING_WILD;
            break;
        }
    } else if (v2 < 0) {
        param3->actingMessagesID = Contest_GetActingCompetitionMessageBadMoveType(MoveTable_LoadParam(param1->unk_00[contestantID].moveID, MOVEATTRIBUTE_CONTEST_TYPE));

        switch (param1->unk_B3[v1] / 10) {
        case 3:
            break;
        case 2:
            break;
        case 1:
            break;
        case 0:
            if (param1->unk_B0[v1] != 0) {
                (void)0;
            }
            break;
        }
    }

    param1->unk_00[contestantID].unk_18 += param1->unk_00[contestantID].unk_08;
}

void ov17_02246518(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int contestantID, UnkStruct_ov17_022463C4 *param3)
{
    int v0;

    ov17_02246090(param1, contestantID);

    v0 = ov17_02243AE4(param1->unk_00[contestantID].unk_09);
    param1->unk_00[contestantID].unk_18 += v0;
}

void ov17_02246540(UnkStruct_ov17_02246540 *param0)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_A0[v0].moveID = MOVE_NONE;
        param0->unk_A0[v0].contestMoveEffect = param0->unk_00[v0].unk_28_12;
    }
}

int ov17_02246578(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    u8 v0[4];
    int v1, v2, v3;

    v3 = 4;

    for (v1 = 0; v1 < 4; v1++) {
        if (param1->unk_00[v1].unk_28_4 == 0) {
            v0[v1] = 0xff;
        } else {
            if ((param1->unk_00[v1].unk_28_4 == 1) && (param1->unk_00[v1].unk_28_6 == 0)) {
                v3 = v1;
            }

            v0[v1] = param1->unk_00[v1].unk_28_6;
        }
    }

    v0[param3] = 0xff;

    for (v1 = 0; v1 < 4; v1++) {
        for (v2 = 0; v2 < 4; v2++) {
            if (v0[v2] != 0xff) {
                if ((v1 == v0[v2]) && (v0[v2] == param1->unk_00[v2].unk_28_6)) {
                    v0[v2]++;
                    break;
                }
            }
        }

        if (v2 == 4) {
            break;
        }
    }

    for (v1 = 0; v1 < 4; v1++) {
        if (v0[v1] != 0xff) {
            param1->unk_00[v1].unk_28_6 = v0[v1];
        }
    }

    param1->unk_00[param3].unk_28_4 = 1;
    param1->unk_00[param3].unk_28_6 = 0;

    if (v3 != 4) {
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 1, param3, v3, 30000, 30000);
    } else {
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, param3, 30000, 30000, 30000);
    }

    return 1;
}

int ov17_02246668(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    s8 v0, v1;
    u8 v2[4];
    int v3 = 4;

    for (v0 = 0; v0 < 4; v0++) {
        if (param1->unk_00[v0].unk_28_4 == 0) {
            v2[v0] = 0xff;
        } else {
            if ((param1->unk_00[v0].unk_28_4 == 2) && (param1->unk_00[v0].unk_28_6 == 4 - 1)) {
                v3 = v0;
            }

            v2[v0] = param1->unk_00[v0].unk_28_6;
        }
    }

    v2[param3] = 0xff;

    for (v0 = 4 - 1; v0 > -1; v0--) {
        for (v1 = 0; v1 < 4; v1++) {
            if (v2[v1] != 0xff) {
                if ((v0 == v2[v1]) && (v2[v1] == param1->unk_00[v1].unk_28_6)) {
                    v2[v1]--;
                    break;
                }
            }
        }

        if (v1 == 4) {
            break;
        }
    }

    for (v0 = 0; v0 < 4; v0++) {
        if (v2[v0] != 0xff) {
            param1->unk_00[v0].unk_28_6 = v2[v0];
        }
    }

    param1->unk_00[param3].unk_28_4 = 2;
    param1->unk_00[param3].unk_28_6 = 4 - 1;

    if (v3 == 4) {
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, param3, 30000, 30000, 30000);
    } else {
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 1, param3, v3, 30000, 30000);
    }

    return 1;
}

int ov17_02246774(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    int v0;

    param1->unk_00[param3].unk_1E += param1->unk_00[param3].unk_09 * (10 * 2);

    switch (param1->unk_00[param3].unk_09) {
    case 0:
        v0 = 0;
        break;
    case 1:
        v0 = 1;
        break;
    case 2:
        v0 = 2;
        break;
    default:
        v0 = 3;
        break;
    }

    ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, v0, param3, 30000, 30000, 30000);
    return 1;
}

int ov17_022467CC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    int v0;
    int v1;

    v0 = param1->unk_00[param3].unk_03;
    v1 = ov17_02243AF0(param0->unk_00->unk_00.contestType, param1->unk_00[param3].moveID, v0, param0->unk_00->unk_00.unk_10E);

    if ((v1 > 0) && (param1->unk_00[param3].unk_28_1 == 0)) {
        param1->unk_00[param3].unk_1E += (10 * 2);
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, param3, 30000, param1->unk_00[param3].moveID, 30000);
        return 1;
    }

    return 0;
}

int ov17_02246830(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    return 1;
}

int ov17_02246834(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    if (param1->unk_00[param3].unk_09 == 0) {
        param1->unk_00[param3].unk_1E += (10 * 3);
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, param3, 30000, 30000, 30000);
    } else {
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 1, param3, 30000, 30000, 30000);
    }

    return 1;
}

int ov17_0224687C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    if (param1->unk_00[param3].moveID != param0->unk_220.unk_26[param3]) {
        param1->unk_A0[param3].moveID = param1->unk_00[param3].moveID;
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, param3, 30000, 30000, 30000);
        return 1;
    }

    return 0;
}

int ov17_022468D4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    int v0 = param1->unk_00[param3].unk_03;
    int v1 = param1->unk_B0[v0];
    param1->unk_00[param3].unk_1E += v1;
    ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, 30000, 30000, 30000, v1 / 10);

    return 1;
}

int ov17_02246918(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    if (param1->unk_00[param3].unk_09 == 4 - 1) {
        param1->unk_00[param3].unk_1E += (10 * 15);
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, param3, 30000, 30000, 30000);
    } else {
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 1, param3, 30000, 30000, 30000);
    }

    return 1;
}

int ov17_02246960(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    int v0;

    if (param1->unk_00[param3].unk_28_2 == 1) {
        return 0;
    }

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param1->unk_B3[v0] != 0) {
            break;
        }
    }

    if (v0 == (1 + 2)) {
        return 0;
    }

    param1->unk_00[param3].unk_28_3 = 1;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param1->unk_B3[v0] > 0) {
            param1->unk_B3[v0] += (-10 * 1);
        }
    }

    ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, 30000, 30000, 30000, 30000);
    return 1;
}

int ov17_022469DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    param1->unk_00[param3].unk_28_12 = param1->unk_00[param3].contestMoveEffect;
    return 1;
}

int ov17_022469FC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    int v0;

    for (v0 = param4; v0 < 4; v0++) {
        param1->unk_00[param0->unk_220.unk_01[v0]].unk_28_1 = 1;
    }

    ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, 30000, 30000, 30000, 30000);
    return 1;
}

int ov17_02246A50(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    int v0;

    if (param4 == 0) {
        return 0;
    }

    v0 = param0->unk_220.unk_01[param4 - 1];

    if (param1->unk_00[v0].unk_08 == 0) {
        return 0;
    }

    param1->unk_00[param3].unk_1E += param1->unk_00[v0].unk_08;
    ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, param3, v0, 30000, 30000);
    return 1;
}

int ov17_02246AB0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    s8 v0, v1;
    u8 v2[4];
    u8 v3[4];
    u8 v4, v5;

    for (v0 = 0; v0 < 4; v0++) {
        v2[v0] = v0;
        v3[v0] = v0;
    }

    for (v0 = 0; v0 < 4; v0++) {
        v4 = Contest_GetRNGNext(param0->unk_00) % (4 - v0);
        v5 = v4;

        for (v1 = 0; v1 < 4; v1++) {
            if (v3[v1] != 0xff) {
                if (v5 == 0) {
                    v2[v1] = v0;
                    v3[v1] = 0xff;
                    break;
                } else {
                    v5--;
                }
            }
        }
    }

    for (v0 = 0; v0 < 4; v0++) {
        param1->unk_00[v0].unk_28_4 = 3;
        param1->unk_00[v0].unk_28_6 = v2[v0];
    }

    ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, 30000, 30000, 30000, 30000);
    return 1;
}

int ov17_02246B74(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4)
{
    if (param4 == 4 - 1) {
        param1->unk_00[param3].unk_1E += param1->unk_00[param3].unk_18;
        ov17_02245F14(&param1->unk_00[param3], param1->unk_00[param3].contestMoveEffect, 0, 30000, 30000, 30000, param1->unk_00[param3].unk_18 / 10);
        return 1;
    }

    return 0;
}

int ov17_02246BC0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246C10(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246C4C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246C88(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246CDC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246DA4(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246E08(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

int ov17_02246E68(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246540 *param1, int param2, int param3, int param4);

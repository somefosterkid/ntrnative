#include "overlay017/ov17_02246ECC.h"

#include <nitro.h>
#include <string.h>

#include "overlay017/ov17_022413D8.h"
#include "overlay017/struct_ov17_0223BE58.h"
#include "overlay017/struct_ov17_02246F24.h"
#include "overlay017/struct_ov17_022472F8.h"

#include "contest.h"
#include "heap.h"
#include "move_table.h"
#include "pokemon.h"
#include "unk_02094EDC.h"

typedef struct {
    u16 moveID;
    s16 unk_02;
    s16 unk_04[3];
    u8 moveContestEffect;
    u8 moveContestType;
} UnkStruct_ov17_02246F9C_sub1;

typedef struct {
    UnkStruct_ov17_02246F9C_sub1 unk_00[4];
    u8 unk_30;
} UnkStruct_ov17_02246F9C;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    s8 unk_03;
    s16 unk_04[4];
} UnkStruct_ov17_02253C30;

void ov17_02246F24(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246F9C *param1, int param2);
void ov17_02246F9C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246F9C *param1, int contestantID, u16 *destMoveID, u8 *param4);
int ov17_022472F8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247308(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247320(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247338(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247350(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247368(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247380(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247398(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_022473B0(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_022473C8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_022473E0(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_022473F8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247424(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247454(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247474(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247490(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_022474D8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247520(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247538(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247550(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_0224757C(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_022475A8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_022475D4(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247600(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_0224762C(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247658(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_02247684(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
int ov17_022476B0(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);

extern int (*const Unk_ov17_02253BBC[29])(UnkStruct_ov17_022472F8 *, int, UnkStruct_ov17_02246F9C *, u8 *, int);

extern const UnkStruct_ov17_02253C30 Unk_ov17_02253C30[165];

void ov17_02246ECC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BE58 *param1);

void ov17_02246F24(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246F9C *param1, int contestantID);

void ov17_02246F9C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246F9C *param1, int contestantID, u16 *destMoveID, u8 *param4);

int ov17_022472F8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    if (param0->unk_00 == 4) {
        return 1;
    }

    return 0;
}

int ov17_02247308(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    if (param0->unk_30.unk_A0[param1].contestMoveEffect != CONTEST_EFFECT_NONE) {
        return 1;
    }

    return 0;
}

int ov17_02247320(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_BASIC) {
            return 1;
        }
    }

    return 0;
}

int ov17_02247338(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_ALL_SAME_JUDGE) {
            return 1;
        }
    }

    return 0;
}

int ov17_02247350(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_STEAL_VOLTAGE) {
            return 1;
        }
    }

    return 0;
}

int ov17_02247368(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_DOUBLE_FINAL_ACT) {
            return 1;
        }
    }

    return 0;
}

int ov17_02247380(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_FIRST_PERFORMANCE_ADVANTAGE) {
            return 1;
        }
    }

    return 0;
}

int ov17_02247398(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_FINAL_PERFORMANCE_ADVANTAGE) {
            return 1;
        }
    }

    return 0;
}

int ov17_022473B0(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_NO_VOLTAGE_DOWN) {
            return 1;
        }
    }

    return 0;
}

int ov17_022473C8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_TWO_VOLTAGE_IN_A_ROW_ADVANTAGE) {
            return 1;
        }
    }

    return 0;
}

int ov17_022473E0(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_HIGH_SCORE_LATER_TURN) {
            return 1;
        }
    }

    return 0;
}

int ov17_022473F8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1;

    v0 = param0->unk_12[param1];

    for (v1 = 0; v1 < 4; v1++) {
        if (v0 > param0->unk_12[v1]) {
            break;
        }
    }

    if (v1 == 4) {
        return 1;
    }

    return 0;
}

int ov17_02247424(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1;

    if (param0->unk_00 == 4) {
        v0 = param0->unk_12[param1];

        for (v1 = 0; v1 < 4; v1++) {
            if (v0 > param0->unk_12[v1]) {
                break;
            }
        }

        if (v1 == 4) {
            return 1;
        }
    }

    return 0;
}

int ov17_02247454(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if ((param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_2_HEARTS_WHEN_VOLTAGE_UP) && (param2->unk_00[v0].moveContestType == contestType)) {
            return 1;
        }
    }

    return 0;
}

int ov17_02247474(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestType == contestType) {
            return 1;
        }
    }

    return 0;
}

int ov17_02247490(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestType == contestType) {
            break;
        }
    }

    if (v0 == 4) {
        return 0;
    }

    v1 = 0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] == 10 * 4) {
            param3[v0] = 1;
            v1++;
        }
    }

    if (v1 > 0) {
        return 1;
    }

    return 0;
}

int ov17_022474D8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestType == contestType) {
            break;
        }
    }

    if (v0 == 4) {
        return 0;
    }

    v1 = 0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] == 10 * 3) {
            v1++;
            param3[v0] = 1;
        }
    }

    if (v1 > 0) {
        return 1;
    }

    return 0;
}

int ov17_02247520(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_VOLTAGE) {
            return 1;
        }
    }

    return 0;
}

int ov17_02247538(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestEffect == CONTEST_EFFECT_SUPPRESS_VOLTAGE) {
            return 1;
        }
    }

    return 0;
}

int ov17_02247550(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] == 10 * 4) {
            v1++;
            param3[v0] = 1;
        }
    }

    if (v1 > 0) {
        return 1;
    }

    return 0;
}

int ov17_0224757C(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] == 10 * 3) {
            v1++;
            param3[v0] = 1;
        }
    }

    if (v1 > 0) {
        return 1;
    }

    return 0;
}

int ov17_022475A8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] <= 10 * 1) {
            v1++;
            param3[v0] = 1;
        }
    }

    if (v1 > 0) {
        return 1;
    }

    return 0;
}

int ov17_022475D4(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] < 10 * 2) {
            return 0;
        }
    }

    for (v0 = 0; v0 < (1 + 2); v0++) {
        param3[v0] = 1;
    }

    return 1;
}

int ov17_02247600(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] > 10 * 2) {
            return 0;
        }
    }

    for (v0 = 0; v0 < (1 + 2); v0++) {
        param3[v0] = 1;
    }

    return 1;
}

int ov17_0224762C(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] <= 10 * 2) {
            param3[v0] = 1;
            v1++;
        }
    }

    if (v1 == 1) {
        return 1;
    }

    return 0;
}

int ov17_02247658(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] == 10 * 4) {
            param3[v0] = 1;
            v1++;
        }
    }

    if (v1 == 2) {
        return 1;
    }

    return 0;
}

int ov17_02247684(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] == 0) {
            param3[v0] = 1;
            v1++;
        }
    }

    if (v1 == 1) {
        return 1;
    }

    return 0;
}

int ov17_022476B0(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType)
{
    int v0, v1;

    for (v0 = 0; v0 < 4; v0++) {
        if (param2->unk_00[v0].moveContestType == contestType) {
            break;
        }
    }

    if (v0 == 4) {
        return 0;
    }

    v1 = 0;

    for (v0 = 0; v0 < (1 + 2); v0++) {
        if (param0->unk_22[v0] == 10 * 4) {
            param3[v0] = 1;
            v1++;
        }
    }

    if (v1 > 0) {
        return 1;
    }

    return 0;
}

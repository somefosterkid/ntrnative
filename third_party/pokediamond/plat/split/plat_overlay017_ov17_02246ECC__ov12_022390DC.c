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

static void ov17_02246F24(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246F9C *param1, int param2);
void ov17_02246F9C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246F9C *param1, int contestantID, u16 *destMoveID, u8 *param4);
static int ov17_022472F8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247308(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247320(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247338(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247350(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247368(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247380(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247398(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_022473B0(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_022473C8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_022473E0(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_022473F8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247424(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247454(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247474(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247490(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_022474D8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247520(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247538(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247550(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_0224757C(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_022475A8(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_022475D4(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247600(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_0224762C(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247658(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_02247684(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);
static int ov17_022476B0(UnkStruct_ov17_022472F8 *param0, int param1, UnkStruct_ov17_02246F9C *param2, u8 *param3, int contestType);

extern int (*const Unk_ov17_02253BBC[29])(UnkStruct_ov17_022472F8 *, int, UnkStruct_ov17_02246F9C *, u8 *, int);

extern const UnkStruct_ov17_02253C30 Unk_ov17_02253C30[165];

void ov17_02246ECC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BE58 *param1);

void ov17_02246F24(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246F9C *param1, int contestantID);

void ov17_02246F9C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_02246F9C *param1, int contestantID, u16 *destMoveID, u8 *param4)
{
    int v0, v1, v2, v3, v4;
    UnkStruct_ov17_022472F8 *v5;
    int v6;
    u8 v7[1 + 2];

    v5 = &param0->unk_220;

    for (v1 = 0; v1 < 4; v1++) {
        if (v5->unk_01[v1] == contestantID) {
            break;
        }
    }

    v0 = v1;
    v0++;

    for (v1 = 0; v1 < 165; v1++) {
        if (Unk_ov17_02253C30[v1].unk_00 == v0) {
            for (v4 = 0; v4 < (1 + 2); v4++) {
                v7[v4] = 0;
            }

            v2 = Unk_ov17_02253BBC[Unk_ov17_02253C30[v1].unk_01](v5, contestantID, param1, v7, param0->unk_00->unk_00.contestType);

            if (v2 == 1) {
                switch (Unk_ov17_02253C30[v1].unk_03) {
                case 0:
                    for (v4 = 0; v4 < (1 + 2); v4++) {
                        v7[v4] = 0;
                    }
                    break;
                case 2:
                case 3:
                    for (v4 = 0; v4 < (1 + 2); v4++) {
                        v7[v4] ^= 1;
                    }

                    break;
                }

                v6 = Unk_ov17_02253C30[v1].unk_04[param0->unk_00->unk_00.unk_FC[contestantID]];

                if (param0->unk_00->unk_00.unk_FC[contestantID] != 0) {
                    v6 += Unk_ov17_02253C30[v1].unk_04[0];
                }

                switch (Unk_ov17_02253C30[v1].unk_02) {
                case 240:
                    for (v3 = 0; v3 < 4; v3++) {
                        if (param0->unk_00->unk_00.contestType == param1->unk_00[v3].moveContestType) {
                            param1->unk_00[v3].unk_02 += v6;

                            for (v4 = 0; v4 < (1 + 2); v4++) {
                                if (v7[v4] == 1) {
                                    param1->unk_00[v3].unk_04[v4] += v6;
                                }
                            }
                        }
                    }
                    break;
                case 241:
                    for (v3 = 0; v3 < 4; v3++) {
                        if (sub_02095734(param1->unk_00[v3].moveContestEffect) >= 10 * 2) {
                            param1->unk_00[v3].unk_02 += v6;

                            for (v4 = 0; v4 < (1 + 2); v4++) {
                                if (v7[v4] == 1) {
                                    param1->unk_00[v3].unk_04[v4] += v6;
                                }
                            }
                        }
                    }
                    break;
                default:
                    for (v3 = 0; v3 < 4; v3++) {
                        if (Unk_ov17_02253C30[v1].unk_02 == param1->unk_00[v3].moveContestEffect) {
                            param1->unk_00[v3].unk_02 += v6;

                            for (v4 = 0; v4 < (1 + 2); v4++) {
                                if (v7[v4] == 1) {
                                    param1->unk_00[v3].unk_04[v4] += v6;
                                }
                            }
                        }
                    }
                    break;
                }
            }
        }
    }

    {
        u16 v8[4], v9[(1 + 2)];
        int v10, v11, v12, v13, v14, v15;

        for (v1 = 0; v1 < 4; v1++) {
            v8[v1] = Contest_GetRNGNext(param0->unk_00);
        }

        for (v1 = 0; v1 < (1 + 2); v1++) {
            v9[v1] = Contest_GetRNGNext(param0->unk_00);
        }

        for (v10 = 0; param1->unk_00[v10].moveID == MOVE_NONE; v10++) {
            (void)0;
        }

        v11 = v10;
        v13 = param1->unk_00[v10].unk_02;

        for (v1 = v10 + 1; v1 < 4; v1++) {
            if (param1->unk_00[v1].moveID != MOVE_NONE) {
                v12 = param1->unk_00[v1].unk_02;

                if ((v12 > v13) || ((v12 == v13) && (v8[v1] > v8[v11]))) {
                    v11 = v1;
                    v13 = v12;
                }
            }
        }

        v15 = v11;

        if (param0->unk_00->isLinkContest == FALSE) {
            int v16, v17, v18, v19;

            v16 = 0;

            for (v17 = 0; v17 < (1 + 2); v17++) {
                if (param1->unk_00[v15].unk_04[v17] == 0) {
                    v16++;
                }
            }

            if (v16 == (1 + 2)) {
                const u8 v20[] = {
                    230,
                    128,
                    51,
                    0,
                };

                v18 = Contest_GetRNGNext(param0->unk_00) & 0xff;

                if (v18 < v20[param0->unk_00->unk_00.contestRank]) {
                    v19 = param0->unk_220.unk_0E[param0->unk_00->unk_00.playerContestantID];
                    param1->unk_00[v15].unk_04[v19] -= 100;
                }
            }
        }

        v11 = 0;
        v13 = param1->unk_00[v15].unk_04[0];

        for (v1 = 1; v1 < (1 + 2); v1++) {
            v12 = param1->unk_00[v15].unk_04[v1];

            if ((v12 > v13) || ((v12 == v13) && (v9[v1] > v9[v11]))) {
                v11 = v1;
                v13 = v12;
            }
        }

        v14 = v11;

        *destMoveID = param1->unk_00[v15].moveID;
        *param4 = v14;

        GF_ASSERT((*destMoveID) != MOVE_NONE);
        GF_ASSERT((*param4) < (1 + 2));
    }
}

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

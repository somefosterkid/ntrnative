/* ov12_0223F5CC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "sys_task_manager.h"

#include "../notwin/ov12_0223F5CC.h"

void ov12_0223D068(DpAppealUnk14 *param0, int param1);
void ov12_0223DC0C(DpAppealMain *param0);
void ov12_022407D4(DpAppealMain *param0, DpAppealSlot *param1, u32 param2, u32 param3);
void ov12_0223E448(DpAppealUnk210 *param0);
void ov12_0223E750(DpAppealMain *param0, int param1);
void ov12_0223E868(DpAppealMain *param0);
void ov12_0223E488(DpAppealMain *param0, int param1, DpAppealMsg *param2);
s64 ov12_0223E590(DpAppealMain *param0, const DpAppealMove *param1, int param2);
void ov12_0223E528(DpAppealMain *param0);
void ov12_0223E8B4(DpAppealMain *param0, int param1);
void ov12_0223EC88(DpAppealMain *param0, int param1, int param2);
void ov12_0223C438(DpAppealUnk14 *param0, u32 param1, u32 param2);
void ov12_0223E3DC(DpAppealUnk210 *param0, u32 param1, u32 param2);
void ov12_0223FDA0(DpAppealMain *param0);
void ov12_0224079C(DpAppealSlot *param0);
void ov12_0223C640(DpAppealUnk14 *param0);
void ov12_0223ECD0(DpAppealMain *param0);
int ov12_0223FA74(DpAppealCursor *param0, int *param1, int param2, int param3);
void ov12_0223FCAC(int param0, int param1, u32 param2, u32 param3, const u8 *param4, DpAppealEffect *param5, const u8 *param6, int param7, int param8, int param9);
void ov12_0223F56C(DpAppealGauge *param0, const DpAppealEffect *param1);
void ov12_02240B08(int param0, DpAppealMain *param1, DpAppealSlot *param2, u32 param3, u32 param4, u32 param5, const DpAppealMove *param6, DpAppealGauge *param7);
void ov12_0223E7D4(DpAppealMain *param0, u32 param1);
void ov12_0223E43C(DpAppealUnk210 *param0);
void ov12_0223E898(DpAppealMain *param0);
int ov12_0223B92C(DpAppealUnk1130 *param0);
void ov12_0223C1F4(DpAppealUnk1130 *param0, int param1, int param2);
void ov12_02240FB0(void *param0, void *param1, void *param2, int param3);
void ov12_0223F558(DpAppealGauge *param0);
void SysTask_Destroy(SysTask *task);

void ov12_0223F5CC(SysTask *param0, void *param1)
{
    DpAppealTaskData *v0 = param1;
    int v1, v2, v3;
    u32 v4;
    int v5;

    if (v0->unk_00->unk_00->playerContestantID == v0->unk_18.unk_00) {
        v2 = 0;
    } else {
        v2 = 1;
    }

    v4 = v0->unk_00->unk_1138 - v0->unk_00->unk_1140;

    if (v4 < (v0->unk_18.unk_0C >> 1)) {
        v5 = 0;
    } else {
        v5 = 1;
    }

    switch (v0->unk_10) {
    case 0:
        ov12_0223D068(&v0->unk_00->unk_14, 0);
        ov12_0223DC0C(v0->unk_00);
        ov12_022407D4(v0->unk_00, &v0->unk_5C[v0->unk_18.unk_00], v0->unk_18.unk_0C, v0->unk_18.unk_08);
        ov12_0223E448(v0->unk_00->unk_210);
        ov12_0223E750(v0->unk_00, 0);
        ov12_0223E868(v0->unk_00);

        {
            DpAppealMsg v6;

            v6.unk_04 = v0->unk_18.unk_24.unk_05;

            if (v2 == 0) {
                ov12_0223E488(v0->unk_00, 4, &v6);
            } else {
                ov12_0223E488(v0->unk_00, 5, &v6);
            }
        }

        v0->unk_10++;
        break;
    case 1:
        if (ov12_0223E590(v0->unk_00, &v0->unk_18.unk_24, v0->unk_18.unk_01) <= 0) {
            ov12_0223E528(v0->unk_00);

            v0->unk_00->unk_1140 = v0->unk_00->unk_1138 + ov12_0223E590(v0->unk_00, &v0->unk_18.unk_24, v0->unk_18.unk_01);

            if (v2 == 0) {
                ov12_0223E8B4(v0->unk_00, v2);
                v0->unk_11++;
            }

            ov12_0223EC88(v0->unk_00, v0->unk_18.unk_00, 0);
            v0->unk_10++;
        }
        break;
    case 2: {
        DpAppealEffect v8;
        int v9;

        ov12_0223C438(&v0->unk_00->unk_14, v0->unk_00->unk_1138 - v0->unk_00->unk_1140, v0->unk_18.unk_0C);
        ov12_0223E3DC(v0->unk_00->unk_210, v0->unk_00->unk_1138 - v0->unk_00->unk_1140, v0->unk_18.unk_0C);

        if (v4 >= v0->unk_18.unk_0C) {
            v0->unk_16++;
            v0->unk_00->unk_1140 = v0->unk_00->unk_1138;
            v0->unk_11 = 0;
            v0->unk_12 = 0;

            ov12_0223FDA0(v0->unk_00);

            v0->unk_17 = 0;

            for (int contestantID = v0->unk_00->unk_00->connectionCount; contestantID < 4; contestantID++) {
                ov12_0224079C(&v0->unk_5C[contestantID]);
            }

            ov12_0223C640(&v0->unk_00->unk_14);
            ov12_0223DC0C(v0->unk_00);
            ov12_022407D4(v0->unk_00, &v0->unk_5C[v0->unk_18.unk_00], v0->unk_18.unk_0C, v0->unk_18.unk_08);
            ov12_0223E750(v0->unk_00, 0);

            if (v0->unk_16 >= v0->unk_18.unk_24.unk_04) {
                ov12_0223ECD0(v0->unk_00);
                ov12_0223D068(&v0->unk_00->unk_14, 2);
                v0->unk_10++;
                break;
            } else {
                ov12_0223EC88(v0->unk_00, v0->unk_18.unk_00, 0);

                if (v2 == 0) {
                    if (v0->unk_11 == 0) {
                        ov12_0223E8B4(v0->unk_00, v2);
                        v0->unk_11++;
                    }
                }
            }
            break;
        }

        v3 = v0->unk_00->unk_ACC;

        if (v4 < (v0->unk_18.unk_0C >> 1)) {
            v9 = 0;
        } else {
            v9 = 1;
        }

        if (v2 == 0) {
            if ((v9 == 0) && (v0->unk_17 < v0->unk_18.unk_24.unk_05) && (v4 < v0->unk_18.unk_0C / 2 - (v0->unk_18.unk_08 / 2 / 2) / 10000)) {
                ov12_0223FA74(&v0->unk_54, &v1, 0, 0);
            } else {
                ov12_0223FA74(&v0->unk_54, &v1, 1, 1);
            }

            if (v1 != 0xffffffff) {
                ov12_0223FCAC(v0->unk_00->unk_00->playerContestantID, v1, v4, v0->unk_18.unk_08, v0->unk_18.unk_24.unk_08, &v8, NULL, v3, v0->unk_17, v0->unk_18.unk_24.unk_05);
                ov12_0223F56C(v0->unk_14C[v0->unk_00->unk_00->playerContestantID], &v8);
                v0->unk_17++;
            }
        } else {
            if ((v9 == 1) && (v0->unk_17 < v0->unk_18.unk_24.unk_05) && (v4 < v0->unk_18.unk_0C - (v0->unk_18.unk_08 / 2 / 2) / 10000)) {
                ov12_0223FA74(&v0->unk_54, &v1, 0, 0);

                if (v0->unk_11 == 0) {
                    ov12_0223E8B4(v0->unk_00, v2);
                    v0->unk_11++;
                }
            } else {
                ov12_0223FA74(&v0->unk_54, &v1, 1, 1);
            }

            if (v1 != 0xffffffff) {
                ov12_0223FCAC(v0->unk_00->unk_00->playerContestantID, v1, v4, v0->unk_18.unk_08, v0->unk_18.unk_24.unk_08, &v8, v0->unk_00->unk_1B98, v3, v0->unk_17, v0->unk_18.unk_24.unk_05);
                ov12_0223F56C(v0->unk_14C[v0->unk_00->unk_00->playerContestantID], &v8);
                v0->unk_17++;
            }
        }

        for (int contestantID = v0->unk_00->unk_00->connectionCount; contestantID < 4; contestantID++) {
            ov12_02240B08(v5, v0->unk_00, &v0->unk_5C[contestantID], v4, v0->unk_18.unk_0C, v0->unk_18.unk_08, &v0->unk_18.unk_24, v0->unk_14C[contestantID]);
        }

        if ((v5 == 1) && (v0->unk_12 == 0)) {
            ov12_0223EC88(v0->unk_00, v0->unk_18.unk_00, 1);
            v0->unk_12++;
        }

        if (v5 == 1) {
            ov12_0223E7D4(v0->unk_00, v4);
        }
    } break;
    case 3:
        if (ov12_0223FA74(&v0->unk_54, &v1, 1, 0) == 1) {
            ov12_0223C640(&v0->unk_00->unk_14);
            ov12_0223C438(&v0->unk_00->unk_14, 0, v0->unk_18.unk_0C);
            ov12_0223E43C(v0->unk_00->unk_210);
            ov12_0223D068(&v0->unk_00->unk_14, 2);
            ov12_0223E750(v0->unk_00, 0);
            ov12_0223E898(v0->unk_00);

            if (ov12_0223B92C(v0->unk_00->unk_1130) != 0) {
                ov12_0223C1F4(v0->unk_00->unk_1130, 0, 6);
            }

            v0->unk_10++;
        }
        break;
    default: {
        int v11;

        ov12_02240FB0(v0->unk_0C, v0->unk_04, NULL, 0);

        for (v11 = 0; v11 < 4; v11++) {
            ov12_0223F558(v0->unk_14C[v11]);
        }

        Heap_Free(v0);
        SysTask_Destroy(param0);
    } break;
    }
}

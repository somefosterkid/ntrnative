#include <nitro.h>
#include "../notwin/ov12_02230A98.h"
#include "../notwin/ov12_02233A8C.h"
#include "../notwin/ov12_02242D3C.h"

typedef struct UnkStruct_ov12_02241BFC {
    u16 unk_00;
} UnkStruct_ov12_02241BFC;

void GF_AssertFail(void);
void ov12_022436D0(UnkStruct_ov12_02242D3C *param0);
int ov12_02241050(void *param0, UnkStruct_ov12_02242D3C *param1, int param2, void *param3);
int ov12_022411F4(void *param0, int param1, int param2, int param3);

/* Platinum ov17_0224FECC (D/P: no link wait in step 1) */
int ov12_02241BFC(UnkStruct_ov12_02242D3C *param0, UnkStruct_ov12_02241BFC *param1)
{
    int v0;

    switch (param1->unk_00) {
    case 0:
        ov12_022436D0(param0);

        int contestantID;

        for (contestantID = 0; contestantID < 4; contestantID++) {
            if (param0->unk_00->unk_128[contestantID].contestPlacement == 0) {
                break;
            }
        }

        if (contestantID == 4) {
            GF_AssertFail();
        }

        param0->unk_436.winningContestantID = contestantID;

        for (v0 = 0; v0 < 4; v0++) {
            param0->unk_436.unk_03[v0] = param0->unk_39C.unk_35[v0];
        }

        for (v0 = 0; v0 < 4; v0++) {
            param0->unk_39C.unk_00[v0] = param0->unk_00->unk_128[v0];
        }

        param1->unk_00++;
    case 1:
        if (ov12_02241050(param0->unk_85C, param0, 1, &param0->unk_39C) == 1) {
            param1->unk_00++;
        }
        break;
    case 2:
        if (ov12_022411F4(param0->unk_85C, param0->unk_00->unk_127, param0->unk_00->unk_123, param0->unk_00->unk_11C) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

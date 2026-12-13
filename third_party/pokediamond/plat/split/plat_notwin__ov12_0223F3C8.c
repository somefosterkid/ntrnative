#include "../notwin/ov12_02230A98.h"

void ov12_02240FB0(void *param0, const void *param1, void *param2, int param3);

void ov12_0223F3C8(void *param0, void *param1, const void *param2, void *param3)
{
    UnkStruct_ov12_02230A98 *v0 = param1;
    UnkStruct_ov12_02230A98_3 *v1 = param3;
    int v2;

    v0->unk_1BF0 = 1;

    for (v2 = 0; v2 < 4; v2++) {
        v0->unk_00->unk_172[v2] = v1->unk_00[v2];
    }

    ov12_02240FB0(param0, param2, NULL, 0);
}

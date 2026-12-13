#include <nitro.h>
#include "../notwin/ov12_022403BC.h"

int ov12_0223D588(UnkStruct_ov12_02230A98 *param0);
void ov12_0223DCE8(UnkStruct_ov12_02230A98 *param0, int param1, int param2);
int ov12_0223DDB0(UnkStruct_ov12_02230A98 *param0, int param1);
int ov12_0223DDE4(UnkStruct_ov12_02230A98 *param0, int param1);
void ov12_0223DCC0(UnkStruct_ov12_02230A98 *param0);
void ov12_0223B758(void *param0, int param1, int param2, void *param3);
void ov12_0223C1F4(void *param0, int param1, int param2);
void ov12_02240FB0(void *param0, const void *param1, void *param2, int param3);
void Heap_Free(void *ptr);
void SysTask_Destroy(void *task);

/* Platinum ov17_0224E584 (D/P: case 1 also waits for all four second counters) */
void ov12_022403BC(void *param0, void *param1)
{
    UnkStruct_ov12_022403BC *v0 = param1;
    int v1;

    switch (v0->unk_4C) {
    case 0:
        if (ov12_0223D588(v0->unk_00) == 0) {
            break;
        }

        for (v1 = 0; v1 < 4; v1++) {
            ov12_0223DCE8(v0->unk_00, v1, 2);
            ov12_0223DCE8(v0->unk_00, v1, 5);
        }

        v0->unk_4C++;
        break;
    case 1: {
        int v2 = 0, v3 = 0;

        for (v1 = 0; v1 < 4; v1++) {
            if (ov12_0223DDB0(v0->unk_00, v1) == 1) {
                v2++;
            }

            if (ov12_0223DDE4(v0->unk_00, v1) == 1) {
                v3++;
            }
        }

        if (v2 >= 4 && v3 >= 4) {
            ov12_0223DCC0(v0->unk_00);
            v0->unk_4C++;
        }
    } break;
    default:
        ov12_0223B758(v0->unk_00->unk_1130, 0, 1, NULL);
        ov12_0223C1F4(v0->unk_00->unk_1130, 0, 0);
        ov12_02240FB0(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Destroy(param0);
        return;
    }
}

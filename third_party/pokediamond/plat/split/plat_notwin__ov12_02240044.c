#include <nitro.h>
#include "../notwin/ov12_02240044.h"

int ov12_0223C210(int param0);
int ov12_0223C220(int param0);
int ov12_0223C234(int param0);
void ov12_0223D09C(struct PokemonSprite *param0, UnkStruct_ov12_02240044_1 *param1);
void ov17_021DD59C(void *param0, int param1);
void ov17_021DD6CC(void *param0, int param1);
void ov17_021DD620(void *param0, int param1, int param2);
int sub_02068E14(struct Pokemon *param0, int param1);
void SysTask_Destroy(void *task);

/* Platinum ov17_0224E1F4 (D/P: no x clamp while sliding between middle slots) */
void ov12_02240044(void *param0, void *param1)
{
    UnkStruct_ov12_02240044 *v0 = param1;
    int v1, v2, v3, v4, v5, v6;
    int v7;

    switch (v0->unk_2A) {
    case 0:
        v0->unk_10 = v0->unk_08->unk_04 * 0x100;
        v0->unk_14 = v0->unk_08->unk_08 * 0x100;
        v0->unk_18 = v0->unk_08->unk_0C * 0x100;

        {
            v1 = ov12_0223C210(v0->contestantID) * 0x100;
            v2 = ov12_0223C220(v0->contestantID) * 0x100;
            v3 = ov12_0223C234(v0->contestantID) * 0x100;

            if ((v0->unk_0D == 0) || (v0->unk_0D == 4 - 1)) {
                if (v0->unk_0D == 0) {
                    v4 = (0 - 80) * 0x100;
                } else {
                    v4 = (256 + 100) * 0x100;
                }

                v5 = v2;
                v6 = v3;
                v0->unk_1C = (v4 - v1) / (v0->unk_0E / 2);
                v0->unk_20 = (v5 - v2) / (v0->unk_0E / 2);
                v0->unk_24 = (v6 - v3) / (v0->unk_0E / 2);
            } else {
                v4 = ov12_0223C210(v0->unk_0D) * 0x100;
                v5 = ov12_0223C220(v0->unk_0D) * 0x100;
                v6 = ov12_0223C234(v0->unk_0D) * 0x100;
                v0->unk_1C = (v4 - v1) / v0->unk_0E;
                v0->unk_20 = (v5 - v2) / v0->unk_0E;
                v0->unk_24 = (v6 - v3) / v0->unk_0E;
            }
        }

        v0->unk_2A++;
        break;
    case 1:
        v0->unk_10 += v0->unk_1C;
        v0->unk_14 += v0->unk_20;
        v0->unk_18 += v0->unk_24;
        v0->unk_28++;

        if ((v0->unk_0D == 0) || (v0->unk_0D == 4 - 1)) {
            if (v0->unk_28 == (v0->unk_0E / 2)) {
                int v8;

                if (v0->unk_0D == 0) {
                    v0->unk_10 = (0 - 100) * 0x100;
                    ov17_021DD59C(v0->unk_08->unk_00, 1);
                    ov17_021DD6CC(v0->unk_08->unk_00, 100);
                } else {
                    v0->unk_10 = (ov12_0223C210(v0->unk_0D) + 80) * 0x100;
                    ov17_021DD59C(v0->unk_08->unk_00, 0);
                    ov17_021DD6CC(v0->unk_08->unk_00, -100);
                }

                v7 = sub_02068E14(v0->mon, 2);

                v0->unk_14 = (ov12_0223C220(v0->unk_0D) + v7) * 0x100;
                v0->unk_18 = ov12_0223C234(v0->unk_0D) * 0x100;

                v4 = ov12_0223C210(v0->unk_0D) * 0x100;
                v5 = v0->unk_14;
                v6 = v0->unk_18;
                v8 = v0->unk_0E - v0->unk_28 - 1;

                v0->unk_1C = (v4 - v0->unk_10) / v8;
                v0->unk_20 = (v5 - v0->unk_14) / v8;
                v0->unk_24 = (v6 - v0->unk_18) / v8;
            }
        }

        if (v0->unk_28 >= v0->unk_0E) {
            v7 = sub_02068E14(v0->mon, 2);
            v0->unk_10 = ov12_0223C210(v0->unk_0D) * 0x100;
            v0->unk_14 = (ov12_0223C220(v0->unk_0D) + v7) * 0x100;
            v0->unk_18 = ov12_0223C234(v0->unk_0D) * 0x100;
            v0->unk_2A++;
        }

        v0->unk_08->unk_04 = v0->unk_10 / 0x100;
        v0->unk_08->unk_08 = v0->unk_14 / 0x100;
        v0->unk_08->unk_0C = v0->unk_18 / 0x100;

        ov17_021DD620(v0->unk_08->unk_00, v0->unk_08->unk_04, v0->unk_08->unk_08);
        ov12_0223D09C(v0->unk_04, v0->unk_08);
        break;
    default:
        v0->unk_2B = 1;
        SysTask_Destroy(param0);
        return;
    }
}

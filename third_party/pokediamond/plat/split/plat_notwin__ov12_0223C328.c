#include <nitro.h>
#include "bg_window.h"
#include "../notwin/ov12_02230A98.h"

/* Platinum ov17_0224A214 (D/P: fixed 32-tile gauge, no layout param) */
void ov12_0223C328(UnkStruct_ov12_02230A98_6 *param0, int param1)
{
    int v0, v1, v2;

    if (param1 > 256) {
        param1 = 256;
    }

    v1 = param1 / 8;
    v2 = param1 % 8;

    {
        u16 *v6;

        v6 = Bg_GetTilemapBuffer(param0->unk_60, 3);
        v6 = &v6[32 * 0x13];

        for (v0 = 0; v0 < v1; v0++) {
            if (v0 % 8 == 0) {
                v6[v0] = (0x200c + 8);
            } else {
                v6[v0] = (v0 & 1) ? (0x202c + 8) : (0x204c + 8);
            }
        }

        if (v0 < 32) {
            if (v0 % 8 == 0) {
                v6[v0] = 0x200c + v2;
            } else {
                v6[v0] = ((v0 & 1) ? 0x202c : 0x204c) + v2;
            }

            v0++;
        }

        for (; v0 < 32; v0++) {
            if (v0 % 8 == 0) {
                v6[v0] = 0x200c;
            } else {
                v6[v0] = (v0 & 1) ? 0x202c : 0x204c;
            }
        }
    }

    Bg_ScheduleTilemapTransfer(param0->unk_60, 3);
}

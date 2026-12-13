/* ov56_022138A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "nitro/rtc/common/type.h"

#include "../notwin/ov56_02213624.h"

void ov56_0221375C(UnkStruct_ov56_022138A4 *, u32, u32, int, int, int);

void ov56_022138A4(UnkStruct_ov56_022138A4 *arg0, int arg1) {
    int i;
    int idx;
    u32 a;
    u32 b;

    Bg_GetTilemapBuffer(arg0->unk_C0, 0);
    for (i = 0; i < 5; i++) {
        idx = arg1 + i;
        if (idx >= 0x20) {
            a = 0;
            b = 1;
        } else if (arg0->unk_0C[idx] == 0) {
            a = 0;
            b = 1;
        } else {
            a = arg0->unk_04->entries[arg0->unk_0C[idx] - 1].unk_1B;
            b = arg0->unk_04->entries[arg0->unk_0C[idx] - 1].unk_21;
        }
        ov56_0221375C(arg0, a, b, 3, 5 + i * 3, 0x1B);
    }
    a = arg0->unk_04->head.unk_1B;
    b = arg0->unk_04->head.unk_21;
    if (a == 1) {
        a = 0;
    }
    ov56_0221375C(arg0, a, b, 3, 0x15, 0x1B);
    Bg_CopyTilemapBufferToVRAM(arg0->unk_C0, 0);
}

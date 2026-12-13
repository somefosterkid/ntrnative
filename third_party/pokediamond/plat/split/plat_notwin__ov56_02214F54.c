/* ov56_02214F54: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"

#include "../notwin/ov56_02214F54.h"

void ov56_02216120(void *);
void ov56_02216248(void *);
void ov56_0221617C(void *, int);
BOOL ov56_02213BF4(void *param0);
u32 sub_020021AC(Menu *menu, u32 heapID);
void sub_020331E8(void);

s32 ov56_02214F54(UnkStruct_ov56_02214F54 *arg0, s32 arg1) {
    u32 ret = sub_020021AC(arg0->unk_17C, 0x36);

    if (ov56_02213BF4(arg0) != 0) {
        if (ret == -1U) {
            Menu_DestroyForExit(arg0->unk_17C, 0x36);
        }
        arg0->unk_3B0 = 0x15;
    } else {
        if (ret == -1U) {
            return arg1;
        }
        if (ret == 0) {
            ov56_02216248(arg0);
            ov56_0221617C(arg0, 0x10);
            sub_020331E8();
            arg0->unk_3D8 = -1;
            arg0->unk_3B0 = 0x13;
        } else {
            arg0->unk_3B0 = 0x15;
        }
    }
    ov56_02216120(arg0);
    return arg1;
}

/* ov83_022371C4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov83_022371C4.h"
#include "inlines.h"
#include "nitro/fs/file.h"
#include "nitro/mi/memory.h"

#include "../notwin/ov83_022371C4.h"
#if defined(SDK_PORT) || defined(NONMATCHING)
UnkStruct_ov83_022371C4_2 ov83_0223BB18 __asm__("dp_plat__root_gen4_dp_wt_w11c_build_dpmatch_src_ov83_022371C4_c_ov83_0223BB18") __attribute__((weak));
#else
static UnkStruct_ov83_022371C4_2 ov83_0223BB18;
#endif
extern u32 ov83_0223BB28;
int ov83_022370E8(void *buf, UnkStruct_ov83_022371C4_2 *param1, u32 *param2);
void ov83_02236F98(int sectorIdx, void *buf);
int ov83_02236F68(const void *data, int size);
int ov83_02236FAC(int gbaSectorID);
void *ov83_02236FE4(int gbaSectorID);

int ov83_022371C4(void)
{
    int i;
    UnkStruct_ov83_022371C4_1 *buf;
    u32 mask;
    int size;
    int result;

    result = ov83_022370E8(ov83_0223BB18.unk_08, &ov83_0223BB18, &ov83_0223BB28);
    if (result == 1) {
    } else {
    switch (result) {
    case 0xFF: return 5;
    case 0: return 7;
    case 2: return 6;
    }
    }

    if ((u32)ov83_0223BB18.unk_00 <= 1) {
    mask = 0;
    buf = ov83_0223BB18.unk_08;

    for (i = 0; i < 14; i++) {
        ov83_02236F98(i + ov83_0223BB18.unk_00 * 14, buf);

        if (buf->unk_FF8 == 0x8012025 && buf->unk_FF6 == ov83_02236F68(buf, ov83_02236FAC(buf->unk_FF4))) {
            ov83_0223BB18.unk_10 = buf->unk_FFC;
            mask |= 1 << buf->unk_FF4;
            size = ov83_02236FAC(buf->unk_FF4);
            MIi_CpuCopy32(buf, ov83_02236FE4(buf->unk_FF4), size);

            if (buf->unk_FF4 == 0) {
                ov83_0223BB18.unk_0C = i;
            }
        }
    }

    if (mask == 0x3FFF) {
        return 0;
    }
    return 4;
    }
    return 6;
}

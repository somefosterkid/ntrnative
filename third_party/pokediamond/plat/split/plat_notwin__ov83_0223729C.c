/* ov83_0223729C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "nitro/ctrdg/ARM9/ctrdg_flash.h"
#include "nitro/ctrdg/ARM9/ctrdg_task.h"

#include "../notwin/ov83_022371C4.h"

extern UnkStruct_ov83_022371C4_2 ov83_0223BB18;
extern u32 ov83_0223BB28;
extern UnkStruct_ov83_022371C4_3 ov83_0223B41C;
u16 ov83_022370E8(void *buf, int *param1, u32 *param2);
void ov83_02236F98(int sectorIdx, void *buf);
u16 ov83_02236F68(const void *data, u16 size);
u16 ov83_02236FAC(int gbaSectorID);
void *ov83_02236FE4(int gbaSectorID);
u32 ov83_02237330(struct CTRDGTaskInfo_tag *param0);

void ov83_0223729C(int gbaSectorID)
{
    UnkStruct_ov83_022371C4_1 *buf = ov83_0223BB18.unk_08;

    ov83_0223BB18.unk_14 = 1;

    MI_CpuClear32(buf, 0x1000);
    MI_CpuCopy32(ov83_02236FE4(gbaSectorID), buf->unk_00, ov83_02236FAC(gbaSectorID));

    buf->unk_FFC = ov83_0223BB18.unk_10;
    buf->unk_FF4 = (u16)gbaSectorID;
    buf->unk_FF8 = 0x8012025;
    buf->unk_FF6 = ov83_02236F68(buf->unk_00, ov83_02236FAC(gbaSectorID));

    {
        u8 sector = (u8)(((gbaSectorID + ov83_0223BB18.unk_0C + 1) % 14) + 14 * ov83_0223B41C.unk_04);
        CTRDG_WriteAndVerifyAgbFlashAsync(sector, (u8 *)buf, 4, ov83_02237330);
    }
}

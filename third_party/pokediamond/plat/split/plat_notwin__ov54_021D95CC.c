/* ov54_021D95CC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_information.h"
#include "communication_system.h"
#include "error_handling.h"
#include "savedata/save_table.h"
#include "struct_defs/tv.h"
#include "unk_0202E2CC.h"

#include "../notwin/ov54_021D9570.h"

extern UnkStruct_ov54_021D9780 ov54_021D9780[];
void sub_0202B3F8(TVBroadcast *);

void ov54_021D95CC(void *save, u8 *buf)
{
    UnkStruct_ov54_021D95CC_1 args;
    u32 *ptrs[5];
    u32 size;
    u32 remaining = 0xBB8;
    u32 off;
    u32 i;
    s32 j;
    u8 *p;
    UnkStruct_ov54_021D9780 *tbl;

    args.unk_00 = 0x33;
    args.unk_04 = save;
    off = 0;
    args.unk_0C = CommSys_CurNetId();
    args.unk_08 = 5;
    args.unk_10 = ptrs;
    for (i = 0, tbl = ov54_021D9780; i < 7; i++) {
        size = tbl->unk_00(save);
        if (!(remaining > size)) {
            ErrorHandling_AssertFail();
        }
        p = buf;
        for (j = 0; j < 5; j++) {
            if (CommInfo_TrainerInfo(j)) {
                args.unk_10[j] = (u32 *)(p + off);
            } else {
                args.unk_10[j] = NULL;
            }
            p += 0xBC0;
        }
        tbl->unk_08(&args);
        off += size;
        remaining -= size;
        tbl++;
    }
    {
        TVBroadcast *tv = SaveData_GetTVBroadcast(save);
        sub_0202E2EC(tv);
        sub_0202B3F8(tv);
    }
}

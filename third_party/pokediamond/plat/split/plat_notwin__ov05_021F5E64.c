/* ov05_021F5E64: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "struct_decls/map_object.h"

#include "../notwin/ov05_021F5E64.h"

s32 ov05_021E7AC0(MapObject *, s32, s32);
s32 ov05_021F6098(void);

s32 ov05_021F5E64(UnkStruct_ov05_021F5E64 *arg0, void *arg1, MapObject *arg2) {
    arg0->unk_14 = (s32) (arg0->unk_14 - 1);
    if (ov05_021F6098() == 1) {
        arg0->unk_0C = 0xA;
        return 1;
    }
    if ((s32) arg0->unk_14 > 0) {
        return 0;
    }
    sub_02062A0C(arg2, 2U);
    arg0->unk_24 = ov05_021E7AC0(arg2, 0, 1);
    arg0->unk_0C = 5;
    return 1;
}

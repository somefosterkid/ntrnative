/* ov05_021F071C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "map_object.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021ECE40.h"
#include "struct_decls/map_object.h"

#include "../notwin/ov05_021F0634.h"

s32 ov05_021F19A4(MapObject *, Billboard *);

void ov05_021F071C(MapObject *arg0) {
    Billboard *temp_r5_2;
    UnkStruct_ov05_021F071C *temp_r5;

    temp_r5 = sub_02062AF0(arg0);
    if (ov5_021EDD94(arg0) != 1) {
        temp_r5_2 = temp_r5->unk_08;
        if (temp_r5_2 != NULL) {
            if (ov5_021ECD38(arg0) == 0) {
                Billboard_AdvanceAnim(temp_r5_2, 0x1000);
            }
            ov5_021EDEB4(arg0, temp_r5_2);
            ov05_021F19A4(arg0, temp_r5_2);
        }
    }
}

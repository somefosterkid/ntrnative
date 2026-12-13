/* ov05_021F1A2C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "overlay005/ov5_021F23D0.h"
#include "struct_decls/map_object.h"

void ov05_021F1A2C(MapObject *arg0) {
    s32 *temp_r4;

    temp_r4 = sub_02062ACC(arg0, 4);
    *temp_r4 = ov5_021F2438(arg0);
}

/* BerryPatchGraphics_NewGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "overlay005/berry_patch_effects.h"
#include "struct_decls/map_object.h"

#include "../notwin/sub_0205C3B0.h"

void BerryPatchGraphics_NewGraphics(MapObject *arg0) {
    UnkStruct_sub_0205C3B0 *temp_r0;

    temp_r0 = sub_02062ACC(arg0, 0x18);
    temp_r0->unk_00 = 0xFFFF;
    temp_r0->unk_04 = 0;
    BerryPatchGraphics_NewMoistureEffect(arg0);
}

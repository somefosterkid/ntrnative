/* sub_02034AC8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/fieldmap.h"
#include "error_handling.h"
#include "field/field_system.h"
#include "map_header_data.h"
#include "map_object.h"

void sub_02034AC8(FieldSystem *fieldSystem) {
    MapHeaderData *temp_r0;
    u32 temp_r4;

    temp_r0 = fieldSystem->mapHeaderData;
    temp_r4 = temp_r0->numObjectEvents;
    if (temp_r0 == NULL) {
        ErrorHandling_AssertFail();
    }
    if (temp_r4 != 0) {
        sub_02062068(fieldSystem->mapObjMan, (enum MapHeaderID) fieldSystem->location->mapHeaderID, temp_r4, fieldSystem->mapHeaderData->objectEvents);
    }
}

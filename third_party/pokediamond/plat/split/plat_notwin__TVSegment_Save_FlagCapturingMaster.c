/* TVSegment_Save_FlagCapturingMaster: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"

#include "../notwin/TVSegment_Save_FlagCapturingMaster.h"

void sub_02060D74(FieldSystem *fieldSystem, int arg1, int arg2, void *arg3);

//BODY
void TVSegment_Save_FlagCapturingMaster(FieldSystem *fieldSystem, u16 flagCount)
{
    UnkStack_TVSegment_Save_FlagCapturingMaster segments;
    u16 *segment = &segments.unk_00;

    *segment = flagCount;

    if (flagCount > 1) {
        sub_02060D74(fieldSystem, 3, 9, segment);
    }
}

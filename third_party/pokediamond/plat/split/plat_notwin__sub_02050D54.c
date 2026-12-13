/* sub_02050D54: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "constants/heap.h"
#include "field_comm_manager.h"
#include "heap.h"
#include "underground/manager.h"

#include "../notwin/sub_02050D54.h"

extern UnkStruct_sub_02050D54 *sFieldCommMan;

void sub_02050D54(void) {
    u16 temp_r0;

    temp_r0 = sFieldCommMan->unk_3C;
    if (temp_r0 != 0) {
        sFieldCommMan->unk_3C = (u16) (temp_r0 - 1);
        return;
    }
    UndergroundMan_FreeAllResources();
    CommManager_EndUnderground();
    Heap_Destroy(HEAP_ID_33);
    sFieldCommMan->unk_41 = 0;
    FieldCommManager_Delete();
}

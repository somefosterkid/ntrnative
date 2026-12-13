/* sub_0208A294: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag_context.h"
#include "field/field_system_decl.h"
#include "field_task.h"
#include "heap.h"

#include "../notwin/unk_0208A258.h"

void FieldSystem_LoadFieldOverlay(FieldSystem *fieldSys);

s32 sub_0208A294(FieldSystem *arg0, UnkStruct_sub_0208A294 *arg1) {
    if (FieldSystem_IsRunningApplication(arg0) != 0) {
        return 0x10;
    }
    arg1->unk_240 = BagContext_GetSoldAmount(arg1->unk_04);
    Heap_Free(arg1->unk_04);
    FieldSystem_LoadFieldOverlay(arg0);
    return 0x11;
}

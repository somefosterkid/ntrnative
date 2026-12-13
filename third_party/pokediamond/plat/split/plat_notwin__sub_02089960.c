/* sub_02089960: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "inlines.h"
#include "overlay_manager.h"

#include "../notwin/unk_02089960.h"

#include "overlay_manager.h"
#include "heap.h"

void *OverlayManager_GetField18(ApplicationManager *appMan);

BOOL sub_02089960(ApplicationManager *appMan, int *state)
{
    UnkStruct_sub_02089960 *data;

    Heap_Create(3, 0x58, 0x20000);
    data = ApplicationManager_NewData(appMan, sizeof(UnkStruct_sub_02089960), 0x58);
    memset(data, 0, sizeof(UnkStruct_sub_02089960));
    data->heapID = 0x58;
    data->unk_04 = 0;
    data->unk_34 = ((UnkStruct_sub_02089960_Args *)OverlayManager_GetField18(appMan))->unk_08;

    return TRUE;
}

/* ov56_02212240: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "catching_show.h"
#include "constants/heap.h"
#include "field/field_system_decl.h"
#include "heap.h"
#include "nintendo_wfc/main.h"
#include "overlay_manager.h"

#include "../notwin/ov56_02211F10.h"

s32 ov56_022121C4(void);
s32 ov56_022124E4(void *);

s32 ov56_02212240(ApplicationManager *arg0) {
    FieldSystem *temp_r0_2;
    UnkStruct_ov56_02212240 *temp_r0;
    UnkStruct_ov56_02212240_1 *temp_r4;

    temp_r4 = ApplicationManager_Data(arg0);
    ov56_022121C4();
    temp_r0 = ApplicationManager_Args(arg0);
    temp_r0->unk_04 = (FieldSystem *) temp_r4->unk_3B4;
    temp_r0_2 = temp_r4->unk_3B4;
    if ((temp_r0_2 == (FieldSystem *)8) || (temp_r0_2 == (FieldSystem *)0xA)) {
        CatchingShow_CalcCatchingPoints(temp_r0_2);
    } else {
        temp_r0->unk_08 = NintendoWFC_GetHostFriendIdx();
    }
    ov56_022124E4(temp_r4);
    ApplicationManager_FreeData(arg0);
    Heap_Destroy(HEAP_ID_54);
    return 1;
}

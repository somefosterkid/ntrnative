/* ov42_02254A54: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/poketch/poketch_system.h"

#include "../notwin/ov42_02254A54.h"

s32 ov42_02254A40(void *, s32);
void PoketchSystem_NotifyAppLoaded(PoketchSystem *poketchSys);

s32 ov42_02254A54(UnkStruct_ov42_02254A54 *arg0) {
    u8 temp_r0;

    temp_r0 = arg0->unk_01;
    switch (temp_r0) {                              /* irregular */
    case 0:
        PoketchMarkingMapGraphics_StartTask(arg0->unk_58, 0);
        arg0->unk_01 = (u8) (arg0->unk_01 + 1);
        break;
    case 1:
        if (PoketchMarkingMapGraphics_TaskIsNotActive(arg0->unk_58, 0) != 0) {
            PoketchSystem_NotifyAppLoaded(arg0->unk_5C);
            ov42_02254A40(arg0, 1);
        }
        break;
    }
    return 0;
}

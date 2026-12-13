/* ov49_02254998: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/poketch/poketch_system.h"

#include "../notwin/ov49_02254998.h"

s32 ov49_02254984(void *, s32);
void PoketchSystem_NotifyAppLoaded(PoketchSystem *poketchSys);

s32 ov49_02254998(UnkStruct_ov49_02254998 *arg0) {
    u8 temp_r0;

    temp_r0 = arg0->unk_01;
    switch (temp_r0) {                              /* irregular */
    case 0:
        PoketchPokemonHistoryGraphics_StartTask(arg0->unk_68, 0);
        arg0->unk_01 = (u8) (arg0->unk_01 + 1);
        break;
    case 1:
        if (PoketchPokemonHistoryGraphics_TaskIsNotActive(arg0->unk_68, 0) != 0) {
            PoketchSystem_NotifyAppLoaded(arg0->unk_6C);
            ov49_02254984(arg0, 1);
        }
        break;
    }
    return 0;
}

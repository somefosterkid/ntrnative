/* FieldSystem_SendPoketchEvent: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/poketch/poketch_system.h"

#include "../notwin/ov05_021EFA9C.h"

void FieldSystem_SendPoketchEvent(UnkStruct_ov05_021EFA9C *arg0, enum PoketchEventID arg1, u32 arg2) {
    PoketchSystem *temp_r0;

    temp_r0 = arg0->unk_04->unk_14;
    if (temp_r0 != NULL) {
        PoketchSystem_SendEvent(temp_r0, arg1, arg2);
    }
}

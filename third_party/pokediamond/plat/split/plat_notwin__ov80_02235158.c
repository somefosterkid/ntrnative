/* GTSNetworkHandler_DeleteReceivedPokemonRequest: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/networking.h"

#include "../notwin/ov80_022350F0.h"

s32 GTSNetworkHandler_DeleteReceivedPokemonRequest(UnkStruct_ov80_02235158 *arg0) {
    GTSNetworking_Delete();
    arg0->unk_2C = 0x14;
    return 3;
}

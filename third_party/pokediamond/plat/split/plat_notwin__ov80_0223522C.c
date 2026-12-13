/* GTSNetworkHandler_DeleteDesyncedPokemonRequest: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/networking.h"

#include "../notwin/ov80_0223522C.h"

s32 GTSNetworkHandler_DeleteDesyncedPokemonRequest(UnkStruct_ov80_0223522C *arg0) {
    GTSNetworking_Return();
    arg0->unk_2C = 0x17;
    return 3;
}

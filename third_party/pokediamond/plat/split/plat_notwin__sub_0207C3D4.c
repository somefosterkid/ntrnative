/* PokemonSummaryScreen_FreeSpriteResources: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite_system.h"

#include "../notwin/sub_0207C3D4.h"

void PokemonSummaryScreen_FreeSpriteResources(UnkStruct_sub_0207C3D4 *arg0) {
    SpriteSystem_DestroySpriteManager(arg0->unk_400, arg0->unk_404);
    SpriteSystem_Free(arg0->unk_400);
}

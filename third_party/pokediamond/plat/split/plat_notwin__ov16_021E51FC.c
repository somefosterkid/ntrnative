/* CreateFootprintSprite: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_sort.h"

#include "../notwin/ov16_021E51FC.h"

s32 LoadFootprintResources(s32, s32, s32, s32);
s32 CreateFootprintSpriteFromResources(s32, s32, s32);

void CreateFootprintSprite(s32 arg0, s32 arg1, UnkStruct_ov16_021E51FC *arg2, s32 arg3) {
    LoadFootprintResources(arg0, arg1, arg3, PokedexSort_CurrentSpecies(arg2->unk_04));
    CreateFootprintSpriteFromResources(arg0, arg1, arg3);
}

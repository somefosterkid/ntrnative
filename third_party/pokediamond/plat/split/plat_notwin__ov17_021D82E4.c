/* ov17_021D82E4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "nnsys/gfd/VramManager/gfd_PlttVramMan_Types.h"
#include "nnsys/gfd/VramManager/gfd_TexVramMan_Types.h"
#include "pokemon_sprite.h"

#include "../notwin/ov17_021D81A0.h"

void ov17_021D82E4(UnkStruct_ov17_021D82E4 *arg0, enum HeapID arg1, u32 arg2, u32 arg3) {
    u32 temp_r4;
    u32 temp_r6;

    arg0->unk_20 = PokemonSpriteManager_New(arg1);
    temp_r4 = NNS_GfdDefaultFuncAllocTexVram(arg2, 0, 0U);
    temp_r6 = NNS_GfdDefaultFuncAllocPlttVram(arg3, 0, 1U);
    PokemonSpriteManager_SetCharBaseAddrAndSize(arg0->unk_20, (u32) (temp_r4 << 0x10) >> 0xD, ((u32) (0x7FFF0000 & temp_r4) >> 0x10) * 0x10);
    PokemonSpriteManager_SetPlttBaseAddrAndSize(arg0->unk_20, (u32) (temp_r6 << 0x10) >> 0xD, ((u32) (0xFFFF0000 & temp_r6) >> 0x10) * 8);
    arg0->unk_24 = 1;
}

/* GTSApplication_Trade_StoreTradedPokemon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "party.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"

#include "../notwin/ov80_022361E8.h"

Pokemon *GTSApplication_Trade_GetTradedPokemon(void *, s32);

void GTSApplication_Trade_StoreTradedPokemon(UnkStruct_ov80_02236218 *arg0) {
    s32 sp4;
    s32 sp0;
    Pokemon *temp_r4;

    temp_r4 = GTSApplication_Trade_GetTradedPokemon(arg0, arg0->unk_24);
    if (arg0->unk_CC == 0x12) {
        Pokemon_Copy(temp_r4, Party_GetPokemonBySlotIndex(arg0->unk_00->unk_08, arg0->unk_D0));
        return;
    }
    sp4 = 0;
    sp0 = 0;
    PCBoxes_InitBoxMonAt(arg0->unk_00->unk_0C, arg0->unk_CC, (u32) arg0->unk_D0);
    PCBoxes_TryGetNextAvailableSpace(arg0->unk_00->unk_0C, &sp4, &sp0);
    PCBoxes_TryStoreBoxMonInBox(arg0->unk_00->unk_0C, (u32) sp4, Pokemon_GetBoxPokemon(temp_r4));
}

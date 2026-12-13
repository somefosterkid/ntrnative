/* TradeReceivePhase_New: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "cutscenes/trade_sequence/main.h"
#include "heap.h"
#include "pokemon_sprite.h"
#include "string_gf.h"

#include "../notwin/ov81_0223C530.h"

void *TradeReceivePhase_New(TradeSequenceData *arg0) {
    UnkStruct_ov81_0223C530 *temp_r0;

    temp_r0 = Heap_Alloc(0x3AU, 0x70U);
    if (temp_r0 != NULL) {
        temp_r0->unk_00 = arg0;
        temp_r0->unk_04 = 0;
        temp_r0->unk_44 = TradeSequence_GetBgConfig(arg0);
        temp_r0->unk_10 = PokemonSpriteManager_New(HEAP_ID_58);
        temp_r0->unk_14 = 0;
        temp_r0->unk_58 = String_Init(0x12CU, 0x3AU);
        temp_r0->unk_5C = String_Init(0x12CU, 0x3AU);
        temp_r0->unk_68 = 0;
        temp_r0->unk_6C = 0;
        temp_r0->unk_60 = 0;
    }
    return temp_r0;
}

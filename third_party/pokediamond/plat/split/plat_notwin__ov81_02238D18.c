/* TradeSendPhase_New: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "cutscenes/trade_sequence/main.h"
#include "heap.h"
#include "pokemon_sprite.h"
#include "string_gf.h"

#include "../notwin/ov81_02238D0C.h"

void *TradeSendPhase_New(TradeSequenceData *arg0) {
    UnkStruct_ov81_02238D18 *temp_r0;

    temp_r0 = Heap_Alloc(0x3AU, 0x6CU);
    if (temp_r0 != NULL) {
        temp_r0->unk_00 = arg0;
        temp_r0->unk_04 = 0;
        temp_r0->unk_40 = TradeSequence_GetBgConfig(arg0);
        temp_r0->unk_0C = PokemonSpriteManager_New(HEAP_ID_58);
        temp_r0->unk_10 = 0;
        temp_r0->unk_54 = String_Init(0x12CU, 0x3AU);
        temp_r0->unk_58 = String_Init(0x12CU, 0x3AU);
        temp_r0->unk_64 = 0;
        temp_r0->unk_68 = 0;
    }
    return temp_r0;
}

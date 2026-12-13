/* TradeReceivePhase_Free: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "heap.h"
#include "pokemon_sprite.h"
#include "string_gf.h"

#include "../notwin/ov81_0223C580.h"

s32 BallOpenState_Free(s32);

s32 TradeReceivePhase_FreeBrightnessAnimState(void);
s32 ov81_0223CC84(void *);

void TradeReceivePhase_Free(UnkStruct_TradeReceivePhase_Free *arg0) {
    PokemonSprite *temp_r0;

    if (arg0 != NULL) {
        TradeReceivePhase_FreeBrightnessAnimState();
        ov81_0223CC84(arg0);
        BallOpenState_Free(arg0->unk_6C);
        String_Free(arg0->unk_58);
        String_Free(arg0->unk_5C);
        if (arg0->unk_60 != 0) {
            Trade3DScene_Free(arg0->unk_60);
        }
        Bg_FreeTilemapBuffer(arg0->unk_44, 1U);
        Window_Remove(&arg0->unk_48);
        temp_r0 = arg0->unk_14;
        if (temp_r0 != NULL) {
            PokemonSprite_Delete(temp_r0);
        }
        PokemonSpriteManager_Free(arg0->unk_10);
        Heap_Free(arg0);
    }
}

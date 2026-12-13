/* TradeSendPhase_Free: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "heap.h"
#include "pokemon_sprite.h"
#include "string_gf.h"

#include "../notwin/ov81_02238D64.h"

s32 BallBounceState_Free(void *);
s32 Trade3DScene_Free(s32);
s32 TradeSendPhase_DeleteBallSprites(void *);
s32 TradeSendPhase_FreeBrightnessAnimState(void);

void TradeSendPhase_Free(UnkStruct_TradeSendPhase_Free *arg0) {
    PokemonSprite *temp_r0;

    if (arg0 != NULL) {
        TradeSendPhase_FreeBrightnessAnimState();
        BallBounceState_Free(arg0);
        TradeSendPhase_DeleteBallSprites(arg0);
        String_Free(arg0->unk_54);
        String_Free(arg0->unk_58);
        Trade3DScene_Free(arg0->unk_5C);
        Bg_FreeTilemapBuffer(arg0->unk_40, 1U);
        Bg_FreeTilemapBuffer(arg0->unk_40, 2U);
        Bg_FreeTilemapBuffer(arg0->unk_40, 6U);
        Window_Remove(&arg0->unk_44);
        temp_r0 = arg0->unk_10;
        if (temp_r0 != NULL) {
            PokemonSprite_Delete(temp_r0);
        }
        PokemonSpriteManager_Free(arg0->unk_0C);
        Heap_Free(arg0);
    }
}

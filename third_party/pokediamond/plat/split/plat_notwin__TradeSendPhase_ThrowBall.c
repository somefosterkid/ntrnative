/* TradeSendPhase_ThrowBall: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov81_022393A4.h"
#include "constants/colors.h"
#include "constants/heap.h"
#include "cutscenes/trade_sequence/3d_scene.h"
#include "generated/fade_types.h"
#include "pokemon_sprite.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"

void BallBounceState_Start(TradeSendPhase *tsPhase);
void BrightnessAnimState_Start(TradeSendPhase *tsPhase, int startValue, int targetValue, int duration);
int TradeSendPhase_GetBounceCount(TradeSendPhase *tsPhase);
BOOL TradeSendPhase_IsBallBounceDone(TradeSendPhase *tsPhase);
BOOL TradeSendPhase_IsBrightnessAnimDone(TradeSendPhase *tsPhase);

int TradeSendPhase_ThrowBall(TradeSendPhase *tsPhase, int *subStepCounter)
{
    switch (*subStepCounter) {
    case 0:
        Sound_PlayEffect(SEQ_SE_DP_KOUKAN01_sseq);
        BrightnessAnimState_Start(tsPhase, 0, 16, 12);
        (*subStepCounter)++;
        break;
    case 1:
        if (TradeSendPhase_IsBrightnessAnimDone(tsPhase)) {
            PokemonSprite_Delete(tsPhase->pokemonSprite);
            Sprite_SetAnim(tsPhase->sprites[1], 0);
            Sprite_SetDrawFlag(tsPhase->sprites[1], TRUE);
            (*subStepCounter)++;
        }
        break;
    case 2:
        if (Sprite_IsAnimated(tsPhase->sprites[1]) == 0) {
            Trade3DModel_SetEnabled(tsPhase->model, 1);
            BrightnessAnimState_Start(tsPhase, 16, 0, 16);
            BallBounceState_Start(tsPhase);
            (*subStepCounter)++;
        }
        break;
    case 3:
        if ((TradeSendPhase_GetBounceCount(tsPhase) >= 2) || (TradeSendPhase_IsBallBounceDone(tsPhase) == 1)) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 24, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
            (*subStepCounter)++;
        }
        break;
    case 4:
        if (IsScreenFadeDone()) {
            if (TradeSendPhase_IsBallBounceDone(tsPhase)) {
                return 1;
            }
        }
        break;
    }

    return 0;
}

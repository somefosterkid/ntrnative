/* TradeReceivePhase_RevealPokemon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum receive_phase.c/main.c + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "cutscenes/trade_sequence/3d_scene.h"
#include "cutscenes/trade_sequence/main.h"
#include "generated/pokemon_sprite_attributes.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sprite.h"
#include "string_gf.h"
#include "struct_defs/daycare.h"
#include "struct_defs/sprite_animation_frame.h"
#include "sys_task_manager.h"

#include "../notwin/ov81_0223C854.h"

void BallOpenState_Start(TradeReceivePhase *trPhase, SysTask **task);
void ov81_0223CCA8(TradeReceivePhase *trPhase, int startValue, int targetValue, int duration);
BOOL TradeReceivePhase_IsBrightnessAnimDone(TradeReceivePhase *trPhase);
void sub_02005578(u16 species);
void sub_02007314(PokemonSprite *sprite, int anim);

int TradeReceivePhase_RevealPokemon(TradeReceivePhase *trPhase, int *subStepCounter)
{
    switch (*subStepCounter) {
    case 0:
        BallOpenState_Start(trPhase, &(trPhase->task1));
        (*subStepCounter)++;
    case 1:
        if (trPhase->task1 == NULL) {
            Sprite_SetAnim(trPhase->sprites[1], 2);
            Sprite_SetDrawFlag(trPhase->sprites[1], TRUE);
            Trade3DModel_SetEnabled(trPhase->model, 0);
            trPhase->timer = 0;
            (*subStepCounter)++;
        }
        break;
    case 2:
        if (++(trPhase->timer) > 10) {
            PokemonSprite_SetAttribute(trPhase->pokemonSprite, MON_SPRITE_HIDE, 0);
            ov81_0223CCA8(trPhase, 16, 0, 12);
            trPhase->subStepCounter++;
        }
        break;
    case 3:
        if (TradeReceivePhase_IsBrightnessAnimDone(trPhase)) {
            if (BoxPokemon_GetValue((BoxPokemon *)TradeSequence_GetReceivingPokemon(trPhase->sequenceData), 0x4c, NULL) == 0) {
                sub_02005578(TradeSequence_GetSendingForm(trPhase->sequenceData));
                sub_02007314(trPhase->pokemonSprite, 1);
            }

            trPhase->timer = 0;
            (*subStepCounter)++;
        }
        break;
    case 4:
        if (++(trPhase->timer) > 30) {
            return 1;
        }
    }

    return 0;
}

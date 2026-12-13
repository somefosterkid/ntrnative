/* TradeSendPhase_ShowPokemonInfo: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov81_022393A4.h"
#include "cutscenes/trade_sequence/main.h"
#include "generated/pokemon_data_params.h"
#include "bg_window.h"
#include "font.h"
#include "message.h"
#include "overlay006/struct_npc_trade_animation_template.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "string_template.h"
#include "struct_defs/daycare.h"
#include "text.h"

u32 sub_02005578(u16 species);

int TradeSendPhase_ShowPokemonInfo(TradeSendPhase *tsPhase, int *subStepCounter)
{
    switch (*subStepCounter) {
    case 0:
        tsPhase->timer = 0;
        (*subStepCounter)++;
        break;
    case 1:
        if (++(tsPhase->timer) > 10) {
            MessageLoader *msgLoader = TradeSequence_GetMsgLoader(tsPhase->sequenceData);
            StringTemplate *template = TradeSequence_GetStrTemplate(tsPhase->sequenceData);
            int msgId, nextStep;

            if (TradeSequence_GetTradeType(tsPhase->sequenceData) == TRADE_TYPE_NORMAL) {
                msgId = 0;
                nextStep = 2;
            } else {
                msgId = 4;
                nextStep = 3;
            }

            MessageLoader_GetString(msgLoader, msgId, tsPhase->string0);
            StringTemplate_Format(template, tsPhase->string1, tsPhase->string0);
            Text_AddPrinterWithParams(&(tsPhase->window), FONT_MESSAGE, tsPhase->string1, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
            Window_DrawMessageBox(&(tsPhase->window), 109, 2);
            Window_CopyToVRAM(&(tsPhase->window));
            tsPhase->timer = 0;
            (*subStepCounter) = nextStep;
        }
        break;
    case 2:
        if (++(tsPhase->timer) > 60) {
            MessageLoader *msgLoader = TradeSequence_GetMsgLoader(tsPhase->sequenceData);
            StringTemplate *template = TradeSequence_GetStrTemplate(tsPhase->sequenceData);

            MessageLoader_GetString(msgLoader, 1, tsPhase->string0);
            StringTemplate_Format(template, tsPhase->string1, tsPhase->string0);

            {
                const BoxPokemon *boxMon = TradeSequence_GetSendingPokemon(tsPhase->sequenceData);

                if (BoxPokemon_GetValue((BoxPokemon *)boxMon, MON_DATA_IS_EGG, NULL) == 0) {

                    PokemonSprite_InitAnim(tsPhase->pokemonSprite, 1);
                    sub_02005578(TradeSequence_GetSendingSpecies(tsPhase->sequenceData));
                }

                Window_FillTilemap(&(tsPhase->window), 0xf);
                Text_AddPrinterWithParams(&(tsPhase->window), FONT_MESSAGE, tsPhase->string1, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
                Window_LoadTiles(&(tsPhase->window));
                tsPhase->timer = 0;
                (*subStepCounter)++;
            }
        }
        break;
    case 3:
        if (++(tsPhase->timer) > 60) {
            Window_EraseMessageBox(&(tsPhase->window), 0);
            tsPhase->timer = 0;
            (*subStepCounter)++;
        }
        break;
    case 4:
        if (++(tsPhase->timer) > 20) {
            return 1;
        }
        break;
    }

    return 0;
}

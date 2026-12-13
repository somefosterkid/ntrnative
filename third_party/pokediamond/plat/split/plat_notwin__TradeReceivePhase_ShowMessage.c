/* TradeReceivePhase_ShowMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum receive_phase.c/main.c + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "cutscenes/trade_sequence/3d_scene.h"
#include "cutscenes/trade_sequence/main.h"
#include "message.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/sprite_animation_frame.h"
#include "sys_task_manager.h"
#include "text.h"

#include "../notwin/ov81_0223C854.h"

MessageLoader *ov81_02238814(TradeSequenceData *sequenceData);
BOOL TradeReceivePhase_IsTimerAndFanfareDone(TradeReceivePhase *trPhase, int timerTarget);
void DrawWindowFrame2(Window *window, u32 tile, u32 palette);

int TradeReceivePhase_ShowMessage(TradeReceivePhase *trPhase, int *subStepCounter)
{
    switch (*subStepCounter) {
    case 0:
        trPhase->timer = 0;
        (*subStepCounter)++;
        break;
    case 1:
        if (++(trPhase->timer) > 10) {
            MessageLoader *msgLoader = ov81_02238814(trPhase->sequenceData);
            StringTemplate *strTemplate = TradeSequence_GetStrTemplate(trPhase->sequenceData);
            int msgId, nextStep;

            if (TradeSequence_GetTradeType(trPhase->sequenceData) == 1) {
                msgId = 2;
                nextStep = 2;
            } else {
                msgId = 5;
                nextStep = 3;
            }

            MessageLoader_GetString(msgLoader, msgId, trPhase->string0);
            StringTemplate_Format(strTemplate, trPhase->string1, trPhase->string0);
            Text_AddPrinterWithParams(&(trPhase->window), 1, trPhase->string1, 0, 0, 0xff, NULL);

            DrawWindowFrame2(&(trPhase->window), 109, 2);
            Window_CopyToVRAM(&(trPhase->window));
            Sound_PlayFanfare(0x484);

            trPhase->timer = 0;
            trPhase->fanfarePlaying = 1;
            (*subStepCounter) = nextStep;
        }
        break;
    case 2:
        if (TradeReceivePhase_IsTimerAndFanfareDone(trPhase, 60)) {
            MessageLoader *msgLoader = ov81_02238814(trPhase->sequenceData);
            StringTemplate *strTemplate = TradeSequence_GetStrTemplate(trPhase->sequenceData);

            MessageLoader_GetString(msgLoader, 3, trPhase->string0);
            StringTemplate_Format(strTemplate, trPhase->string1, trPhase->string0);
            Window_FillTilemap(&(trPhase->window), 0xf);
            Text_AddPrinterWithParams(&(trPhase->window), 1, trPhase->string1, 0, 0, 0xff, NULL);
            Window_LoadTiles(&(trPhase->window));
            trPhase->timer = 0;
            (*subStepCounter)++;
        }
        break;
    case 3:
        if (TradeReceivePhase_IsTimerAndFanfareDone(trPhase, 60)) {
            Window_EraseMessageBox(&(trPhase->window), 0);
            trPhase->timer = 0;
            (*subStepCounter)++;
        }
        break;
    case 4:
        if (++(trPhase->timer) > 10) {
            StartScreenFade(3, 0, 0, 0, 16, 1, 0x3a);
            (*subStepCounter)++;
        }
        break;
    case 5:
        if (IsScreenFadeDone()) {
            return 1;
        }
        break;
    }

    return 0;
}

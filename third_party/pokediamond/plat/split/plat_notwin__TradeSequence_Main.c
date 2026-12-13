/* TradeSequence_Main: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum trade_sequence + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/trade_sequence/main.h"
#include "overlay_manager.h"

#include "../notwin/ov81_02238064.h"

extern TradePhaseTableEntry ov81_0223CF84[];
void DeferredFree_Flush(void);

int TradeSequence_Main(ApplicationManager *appMan, int *state)
{
    TradeSequenceData *sequenceData = ApplicationManager_Data(appMan);

    if ((u32)sequenceData->currentPhase < 7) {
        if (ov81_0223CF84[sequenceData->currentPhase].tradeTypeFlags & sequenceData->animationTemplate->tradeType) {
            if (sequenceData->currentPhaseData == NULL) {
                sequenceData->currentPhaseData = ov81_0223CF84[sequenceData->currentPhase].New(sequenceData);
            }

            if (ov81_0223CF84[sequenceData->currentPhase].Run(sequenceData->currentPhaseData, state)) {
                ov81_0223CF84[sequenceData->currentPhase].Free(sequenceData->currentPhaseData);
                sequenceData->currentPhaseData = NULL;

                sequenceData->currentPhase++;
                (*state) = 0;
            }
        } else {
            sequenceData->currentPhase++;
            (*state) = 0;
        }

        DeferredFree_Flush();

        return 0;
    } else {
        return 1;
    }
}

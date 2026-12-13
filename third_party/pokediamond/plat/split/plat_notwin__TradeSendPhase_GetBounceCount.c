/* TradeSendPhase_GetBounceCount: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov81_022393A4.h"
#include "../notwin/ov81_02239578.h"
#include "sys_task_manager.h"

int TradeSendPhase_GetBounceCount(TradeSendPhase *tsPhase)
{
    if (tsPhase->task1) {
        BallBounceState *bbState = SysTask_GetParam(tsPhase->task1);
        return bbState->bounceCount;
    }

    return 0;
}

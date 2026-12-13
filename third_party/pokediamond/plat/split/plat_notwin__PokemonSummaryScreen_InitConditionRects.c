/* PokemonSummaryScreen_InitConditionRects: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/easy_chat/defs.h"
#include "applications/pokemon_summary_screen/3d_anim.h"
#include "applications/pokemon_summary_screen/main.h"
#include "spider_graph.h"

#include "../notwin/sub_0207F2A0.h"

extern const ConditionRectBoundsTable UNK_020FB60C;

void PokemonSummaryScreen_InitConditionRects(PokemonSummaryScreen *summaryScreen)
{
    if (summaryScreen->page != SUMMARY_PAGE_CONDITION) {
        return;
    }

    summaryScreen->graph.currRects[0].topLeft = UNK_020FB60C.bounds[0][0].min;
    summaryScreen->graph.currRects[0].topRight = UNK_020FB60C.bounds[0][0].min;
    summaryScreen->graph.currRects[0].bottomLeft = UNK_020FB60C.bounds[0][0].min;
    summaryScreen->graph.currRects[0].bottomRight = UNK_020FB60C.bounds[0][0].min;

    summaryScreen->graph.currRects[1].topLeft = UNK_020FB60C.bounds[1][0].min;
    summaryScreen->graph.currRects[1].topRight = UNK_020FB60C.bounds[1][0].min;
    summaryScreen->graph.currRects[1].bottomLeft = UNK_020FB60C.bounds[1][0].min;
    summaryScreen->graph.currRects[1].bottomRight = UNK_020FB60C.bounds[1][0].min;

    summaryScreen->graph.currRects[2].topLeft = UNK_020FB60C.bounds[2][0].min;
    summaryScreen->graph.currRects[2].topRight = UNK_020FB60C.bounds[2][0].min;
    summaryScreen->graph.currRects[2].bottomLeft = UNK_020FB60C.bounds[2][0].min;
    summaryScreen->graph.currRects[2].bottomRight = UNK_020FB60C.bounds[2][0].min;

    summaryScreen->graph.currRects[3].topLeft = UNK_020FB60C.bounds[3][0].min;
    summaryScreen->graph.currRects[3].topRight = UNK_020FB60C.bounds[3][0].min;
    summaryScreen->graph.currRects[3].bottomLeft = UNK_020FB60C.bounds[3][0].min;
    summaryScreen->graph.currRects[3].bottomRight = UNK_020FB60C.bounds[3][0].min;

    PokemonSummaryScreen_InitMaxAndDeltaConditionRects(summaryScreen);
}

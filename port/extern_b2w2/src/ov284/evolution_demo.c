// (Black 2 / White 2) The PC build compiles pokebw2 src/ov284/evolution_demo.c through this file (tools/port_sources.py). Test only
// (port/src/route_test.c, BWPORT_PILOT): the evolution's "Make it forget a move?" question (EVOLUTION_DEMO_WAIT_FORGET_ANSWER,
// Yes opens the summary screen to pick the move) tells the route pilot to answer No with B (gPortRouteYesNo 2: the old moves stay,
// as Gen 4's EvoMenu does); the "stop learning?" question that follows, and every other state, is answered with A. It changes nothing else.
// The DS build never sees this file.
#include <stdio.h>
#include "types.h"
#include "app/ui/yesno_menu.h"   // before the macros: they must not rewrite its prototypes

extern int gPortRouteYesNo;   // port/src/route_test.c: 0 none, 1 answer with A, 2 answer with B

static int PortEvo_Note(int forgetQuestion) {
    if (forgetQuestion && gPortRouteYesNo != 2) {
        fprintf(stderr, "pilot: evolution forget-a-move question: answering No\n");
    }
    gPortRouteYesNo = forgetQuestion ? 2 : 0;
    return 0;
}

#pragma push_macro("TwoChoiceMenu_GetResult")
#pragma push_macro("TwoChoiceMenu_Close")
#pragma push_macro("TwoChoiceMenu_Open")
#define TwoChoiceMenu_Open(m, a, b) (PortEvo_Note(wk->state == EVOLUTION_DEMO_WAIT_FORGET_ANSWER), TwoChoiceMenu_Open(m, a, b))   // before the first key
#define TwoChoiceMenu_GetResult(m) (PortEvo_Note(wk->state == EVOLUTION_DEMO_WAIT_FORGET_ANSWER), TwoChoiceMenu_GetResult(m))
#define TwoChoiceMenu_Close(m) (gPortRouteYesNo = 0, TwoChoiceMenu_Close(m))
#include "../../../../third_party/pokebw2/src/ov284/evolution_demo.c"
#pragma pop_macro("TwoChoiceMenu_GetResult")
#pragma pop_macro("TwoChoiceMenu_Close")
#pragma pop_macro("TwoChoiceMenu_Open")

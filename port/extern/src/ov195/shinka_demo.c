// (Black / White) The PC build compiles src/ov195/shinka_demo.c through this file (tools/port_sources.py). Test only
// (port/src/route_test.c, BWPORT_PILOT): the evolution's "Make it forget a move?" question (SHINKA_DEMO_WAIT_FORGET_ANSWER,
// Yes opens the summary screen to pick the move) tells the route pilot to answer No with B (gPortRouteYesNo 2: the old moves stay,
// as Gen 4's EvoMenu does); the "stop learning?" question that follows, and every other state, is answered with A. It changes nothing else.
// The wrappers are functions defined before the macros: White's build renames the game's symbols (w_rename.h), so a macro body
// must not name them. The DS build never sees this file.
#include <stdio.h>
#include "types.h"
#include "app/ui/yesno_menu.h"   // before the macros: they must not rewrite its prototypes

extern int gPortRouteYesNo;   // port/src/route_test.c: 0 none, 1 answer with A, 2 answer with B

static void PortShinka_Note(int forgetQuestion) {
    if (forgetQuestion && gPortRouteYesNo != 2) {
        fprintf(stderr, "pilot: evolution forget-a-move question: answering No\n");
    }
    gPortRouteYesNo = forgetQuestion ? 2 : 0;
}

static void PortShinka_Open(TwoChoiceMenu *m, StrBuf *a, StrBuf *b, int forgetQuestion) {
    PortShinka_Note(forgetQuestion);   // before the first key
    func_ov067_021b70f4(m, a, b);
}

static u32 PortShinka_Result(TwoChoiceMenu *m, int forgetQuestion) {
    PortShinka_Note(forgetQuestion);
    return func_ov067_021b76b0(m);
}

static void PortShinka_Close(TwoChoiceMenu *m) {
    gPortRouteYesNo = 0;
    func_ov067_021b72dc(m);
}

#pragma push_macro("func_ov067_021b70f4")
#pragma push_macro("func_ov067_021b76b0")
#pragma push_macro("func_ov067_021b72dc")
#define func_ov067_021b70f4(m, a, b) PortShinka_Open(m, a, b, wk->state == SHINKA_DEMO_WAIT_FORGET_ANSWER)
#define func_ov067_021b76b0(m) PortShinka_Result(m, wk->state == SHINKA_DEMO_WAIT_FORGET_ANSWER)
#define func_ov067_021b72dc(m) PortShinka_Close(m)
#include "../../../../src/ov195/shinka_demo.c"
#pragma pop_macro("func_ov067_021b70f4")
#pragma pop_macro("func_ov067_021b76b0")
#pragma pop_macro("func_ov067_021b72dc")

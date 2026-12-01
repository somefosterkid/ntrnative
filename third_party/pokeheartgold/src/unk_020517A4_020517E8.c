#include "global.h"

#include "trainer_data.h"
#include "overlay_manager.h"

s32 BattleSetup_GetTransitionAndMusicParam(void *arg0);

s32 BattleStartGetTransition(s32, BattleSetup *);

s32 BattleSetup_GetWildTransitionEffect(BattleSetup *setup);

struct OverlayManager;
BOOL sub_020517F8(u32 param);

s32 BattleSetup_GetWildTransitionEffect(BattleSetup *setup) {
    return BattleStartGetTransition(BattleSetup_GetTransitionAndMusicParam(setup), setup);
}

BOOL sub_020517F8(u32 param) {
    return 1;
}

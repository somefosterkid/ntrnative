/* BattleAnimSystem_Delete: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "battle_anim/battle_anim_system.h"


BOOL BattleAnimSystem_Delete(BattleAnimSystem *arg0) {
    if (BattleAnimSystem_IsActive(arg0) == 0) {
        return 0;
    }
    Heap_Free(arg0->context);
    Heap_Free(arg0);
    return 1;
}

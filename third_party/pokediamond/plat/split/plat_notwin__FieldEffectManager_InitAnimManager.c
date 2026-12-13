/* FieldEffectManager_InitAnimManager: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "nitro/fx/fx.h"
#include "overlay005/field_effect_manager.h"
#include "overworld_anim_manager.h"

OverworldAnimManager *FieldEffectManager_InitAnimManager(const FieldEffectManager *fieldEffMan, const OverworldAnimManagerFuncs *funcs, const VecFx32 *initialPos, int userInt, const void *userData, int sysTaskPriority)
{
    OverworldAnimManagerList *animManList = fieldEffMan->animManList;
    OverworldAnimManager *animMan = OverworldAnimManagerList_InitManager(animManList, funcs, initialPos, userInt, userData, sysTaskPriority);

    GF_ASSERT(animMan != NULL);
    return animMan;
}

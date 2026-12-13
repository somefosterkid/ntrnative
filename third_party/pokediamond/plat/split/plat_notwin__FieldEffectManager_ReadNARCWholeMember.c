/* FieldEffectManager_ReadNARCWholeMember: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "narc.h"
#include "overlay005/field_effect_manager.h"

void FieldEffectManager_ReadNARCWholeMember(FieldEffectManager *fieldEffMan, u32 memberIndex, void *dest) {
    NARC_ReadWholeMember(fieldEffMan->fldEffNARC, memberIndex, dest);
}

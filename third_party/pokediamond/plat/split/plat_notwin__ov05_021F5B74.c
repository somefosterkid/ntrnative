/* ov05_021F5B74: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay005/field_effect_manager.h"

FieldEffectRenderer *ov05_021F5B74(FieldEffectManager *fieldEffMan, u32 id) {
    FieldEffectRenderer *r;
    u32 n;
    n = fieldEffMan->animManCount;
    r = fieldEffMan->renderers;
 while (n != 0) { if (r->id == id) return r; r++; n--; }
 return NULL;
}

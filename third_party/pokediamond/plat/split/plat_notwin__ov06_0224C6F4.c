/* ov06_0224C6F4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "field/field_system.h"
void ov06_0224C6F4(FieldSystem *fieldSystem, u8 param1) {
    MapPropOneShotAnimationManager_PlayAnimation(fieldSystem->mapPropOneShotAnimMan, param1, 1);
}

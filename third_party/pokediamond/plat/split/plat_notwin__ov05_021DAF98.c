/* FieldSystem_UnloadAnimation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "field/field_system.h"
void FieldSystem_UnloadAnimation(FieldSystem *fieldSystem, u8 doorId) {
    MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, doorId);
}

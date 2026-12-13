/* FieldSystem_SetTemporaryMapChange: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "field/field_system.h"
void FieldSystem_SetTemporaryMapChange(FieldSystem *fieldSystem, BOOL value) {
    fieldSystem->scopeMode = value;
}

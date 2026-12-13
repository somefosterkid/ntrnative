/* PartyGauge_FreeGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite_system.h"

void PartyGauge_FreeGraphics(SpriteManager *arg0) {
    SpriteManager_UnloadCharObjById(arg0, 0x4FB9);
    SpriteManager_UnloadPlttObjById(arg0, 0x4E41);
    SpriteManager_UnloadCellObjById(arg0, 0x4FB3);
    SpriteManager_UnloadAnimObjById(arg0, 0x4FA8);
}

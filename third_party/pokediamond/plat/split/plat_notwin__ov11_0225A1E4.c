/* BattleSubscreen_FreePokeIconResources: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "sprite_system.h"

void BattleSubscreen_FreePokeIconResources(s32 *arg0) {
    SpriteManager *temp_r0;

    temp_r0 = BattleSystem_GetSpriteManager(*arg0);
    SpriteManager_UnloadCharObjById(temp_r0, 0x4E40);
    SpriteManager_UnloadCharObjById(temp_r0, 0x4E41);
    SpriteManager_UnloadCharObjById(temp_r0, 0x4E42);
    SpriteManager_UnloadCellObjById(temp_r0, 0x4E31);
    SpriteManager_UnloadAnimObjById(temp_r0, 0x4E31);
    SpriteManager_UnloadPlttObjById(temp_r0, 0x4E32);
}

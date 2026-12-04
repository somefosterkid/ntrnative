#include "global.h"

#include "battle/battle.h"
#include "battle/battle_system.h"
#include "battle/battle_02265E28.h"
#include "sprite_system.h"

void ov12_02265F68(ManagedSprite **oneShotAnimMan);
void ov12_02265F7C(UnkBattleSystemSub17C *terrain);

void ov12_02265F68(ManagedSprite **oneShotAnimMan) {
    if (*oneShotAnimMan == 0L) {
        return;
    }

    Sprite_DeleteAndFreeResources(*oneShotAnimMan);
    *oneShotAnimMan = 0L;
}

void ov12_02265F7C(UnkBattleSystemSub17C *terrain) {
    SpriteManager *spriteMan;
    int charResourceID, cellResourceID, animResourceID;

    spriteMan = BattleSystem_GetSpriteManager(terrain->battleSystem);

    if (terrain->unk8 == 0) {
        charResourceID = 20013;
        cellResourceID = 20005;
        animResourceID = 20005;
    } else {
        charResourceID = 20014;
        cellResourceID = 20006;
        animResourceID = 20006;
    }

    SpriteManager_UnloadCharObjById(spriteMan, charResourceID);
    SpriteManager_UnloadPlttObjById(spriteMan, 20009);
    SpriteManager_UnloadCellObjById(spriteMan, cellResourceID);
    SpriteManager_UnloadAnimObjById(spriteMan, animResourceID);
}

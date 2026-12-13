/* InitializeCatchTutorialCursor: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "battle/indicator.h"
#include "battle_sub_menus/battle_bag.h"
#include "palette.h"
#include "sprite_system.h"

void Indicator_LoadResources(SpriteSystem *spriteSys, SpriteManager *spriteMan, PaletteData *plttData, u32 charResID, u32 plttResID, u32 cellResID, u32 animResID);

void InitializeCatchTutorialCursor(BattleBag *battleBag) {
    SpriteSystem *spriteSystem = BattleSystem_GetSpriteSystem(battleBag->context->battleSys);

    Indicator_LoadResources(spriteSystem, battleBag->spriteManager, battleBag->palette, 46269, 46269, 46264, 46264);
    battleBag->catchTutorialCursor = Indicator_New(spriteSystem, battleBag->spriteManager, battleBag->context->heapID, 46269, 46269, 46264, 46264, 0, 0);
}

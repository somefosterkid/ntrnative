#include "global.h"

#include "filesystem.h"
#include "party_menu.h"
#include "unk_0200A090.h"
#include "battle_castle_app_sprite_manager.h"

void ov83_02247314(BattleCastleAppSpriteManager *arg0);

void ov83_02247314(BattleCastleAppSpriteManager *arg0) {
    NARC *narc;

    narc = NARC_New(NARC_graphic_plist_gra, HEAP_ID_107);
    arg0->resources[1][0] = AddCharResObjFromOpenNarc(arg0->resourceCollection[0], narc, (s32)sub_0207CA9C(), 0, 1, 1, HEAP_ID_107);
    arg0->resources[1][1] = AddPlttResObjFromNarc(arg0->resourceCollection[1], NARC_graphic_plist_gra, (s32)sub_0207CAA0(), 0, 1, 1, 1, HEAP_ID_107);
    arg0->resources[1][2] = AddCellOrAnimResObjFromOpenNarc(arg0->resourceCollection[2], narc, (s32)sub_0207CAA4(), 0, 1, GF_GFX_RES_TYPE_CELL, HEAP_ID_107);
    arg0->resources[1][3] = AddCellOrAnimResObjFromOpenNarc(arg0->resourceCollection[3], narc, (s32)sub_0207CAA8(), 0, 1, GF_GFX_RES_TYPE_ANIM, HEAP_ID_107);
    NARC_Delete(narc);
}

void ov83_022473BC(BattleCastleAppSpriteManager *arg0);

void ov83_022473BC(BattleCastleAppSpriteManager *arg0) {
    NARC *narc;

    narc = NARC_New(NARC_a_0_0_8, HEAP_ID_107);
    arg0->resources[2][0] = AddCharResObjFromOpenNarc(arg0->resourceCollection[0], narc, 0x4C, 0, 2, 2, HEAP_ID_107);
    arg0->resources[2][1] = AddPlttResObjFromOpenNarc(arg0->resourceCollection[1], narc, 0x4B, 0, 2, 2, 1, HEAP_ID_107);
    arg0->resources[2][2] = AddCellOrAnimResObjFromOpenNarc(arg0->resourceCollection[2], narc, 0x4D, 0, 2, GF_GFX_RES_TYPE_CELL, HEAP_ID_107);
    arg0->resources[2][3] = AddCellOrAnimResObjFromOpenNarc(arg0->resourceCollection[3], narc, 0x4E, 0, 2, GF_GFX_RES_TYPE_ANIM, HEAP_ID_107);
    NARC_Delete(narc);
}

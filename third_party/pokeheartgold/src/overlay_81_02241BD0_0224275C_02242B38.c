#include "global.h"

#include "overlay_81_battle_factory_app.h"
#include "obj_char_transfer.h"
#include "obj_pltt_transfer.h"
#include "sprite.h"
#include "sprite_transfer.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "unk_0200B150.h"

void ov81_02242B38(BattleFactoryAppSpriteManager *spriteMan);

void ov81_02242B38(BattleFactoryAppSpriteManager *spriteMan) {
    u8 i;

    for (i = 0; i < 6; i++) {
        SpriteTransfer_DeleteCharTransferTask(spriteMan->resources[i][0]);
        SpriteTransfer_DeletePlttTransferTask(spriteMan->resources[i][1]);
    }
    for (i = 0; i < 4; i++) {
        Destroy2DGfxResObjMan(spriteMan->resourceCollection[i]);
    }
    SpriteList_Delete(spriteMan->spriteList);
    OamManager_Free();
    ObjCharTransfer_Destroy();
    ObjPlttTransfer_Destroy();
    return;
}

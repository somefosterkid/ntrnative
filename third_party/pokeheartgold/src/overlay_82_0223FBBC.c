#include "global.h"

#include "g2d_renderer.h"
#include "sprite.h"
#include "sprite_transfer.h"
#include "unk_0200A090.h"

#include "obj_char_transfer.h"
#include "obj_pltt_transfer.h"
#include "unk_0200B150.h"
#include "struct_defs/resdat_narc_structs.h"

typedef struct BattleHallAppSpriteManager {
    SpriteList *spriteList;
    G2dRenderer renderer;
    GF_2DGfxResMan *resourceCollection[4];
    SpriteResource *resources[2][4];
} BattleHallAppSpriteManager;

void ov82_0223FBBC(BattleHallAppSpriteManager *spriteMan);

void ov82_0223FBBC(BattleHallAppSpriteManager *spriteMan) {
    for (u8 i = 0; i < 2; i++) {
        SpriteTransfer_DeleteCharTransferTask(spriteMan->resources[i][GF_GFX_RES_TYPE_CHAR]);
        SpriteTransfer_DeletePlttTransferTask(spriteMan->resources[i][GF_GFX_RES_TYPE_PLTT]);
    }

    for (u8 i = 0; i < 4; i++) {
        Destroy2DGfxResObjMan(spriteMan->resourceCollection[i]);
    }

    SpriteList_Delete(spriteMan->spriteList);
    OamManager_Free();
    ObjCharTransfer_Destroy();
    ObjPlttTransfer_Destroy();
}

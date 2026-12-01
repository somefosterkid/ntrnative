#include "global.h"

#include "overlay_108_ov108sprite_manager.h"
#include "sprite.h"
#include "sprite_transfer.h"
#include "unk_0200A090.h"

void ov108_021E8718(Ov108SpriteManager *arg0);

void ov108_021E8718(Ov108SpriteManager *arg0) {
    u32 v0;

    SpriteList_Delete(arg0->spriteList);
    SpriteTransfer_DeleteAllCharTransferTasks(arg0->resList[0]);
    SpriteTransfer_DeleteAllPlttTransferTasks(arg0->resList[1]);
    v0 = 0;
    do {
        Delete2DGfxResObjList(arg0->resList[v0]);
        Destroy2DGfxResObjMan(arg0->resMan[v0]);
        v0 += 1;
    } while (v0 < 4U);
}

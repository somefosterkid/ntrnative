#include "global.h"

#include "overlay_01_unk_struct_ov5_021de47c.h"
#include "sprite.h"
#include "unk_0200A090.h"

void ov01_021F05F4(UnkStruct_ov5_021DE47C *param0);

void ov01_021F05F4(UnkStruct_ov5_021DE47C *param0) {
    int v0;

    SpriteList_Delete(param0->unk_00);

    for (v0 = 0; v0 < 4; v0++) {
        Destroy2DGfxResObjMan(param0->unk_190[v0]);
    }
}

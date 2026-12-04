#include "global.h"
#include "sprite.h"
#include "unk_0200A090.h"

#include "bg_window.h"
#include "filesystem.h"
#include "list_menu.h"
#include "pm_string.h"
#include "touch_hitbox_controller.h"
#include "overlay_49_unk_struct_ov70_0225_e4_ec.h"

struct G3DPipelineBuffers;

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

void SpriteTransfer_DeleteCharTransferTask(SpriteResource *resource);

void SpriteTransfer_DeletePlttTransferTask(SpriteResource *resource);

typedef struct {
    u32 unk_00;
    Window unk_04[5];
    Sprite *unk_54;
    SpriteResource *unk_58[4];
    Sprite *unk_68;
    SpriteResource *unk_6C[4];
    Sprite *unk_7C[12];
    SpriteResource *unk_AC[4];
    SpriteResource *unk_BC[12];
    SpriteResource *unk_EC[4];
    SpriteResource *unk_FC[4];
} UnkStruct_ov70_0225FA84;

void ov49_0225C148(UnkStruct_ov70_0225FA84 *param0, UnkStruct_ov70_0225E4EC *param1);

void ov49_0225C148(UnkStruct_ov70_0225FA84 *param0, UnkStruct_ov70_0225E4EC *param1) {
    Sprite_Delete(param0->unk_54);
    param0->unk_54 = NULL;

    {
        int v0;

        SpriteTransfer_DeleteCharTransferTask(param0->unk_58[0]);
        SpriteTransfer_DeletePlttTransferTask(param0->unk_58[1]);

        for (v0 = 0; v0 < 4; v0++) {
            DestroySingle2DGfxResObj(param1->unk_194[v0], param0->unk_58[v0]);
        }
    }
}

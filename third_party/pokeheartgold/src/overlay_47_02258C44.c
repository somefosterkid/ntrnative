#include "global.h"
#include "sprite.h"
#include "unk_0200A090.h"
#include "g2d_renderer.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "obj_char_transfer.h"
#include "obj_pltt_transfer.h"
#include "pm_string.h"
#include "sys_task.h"
#include "unk_0200B150.h"

struct G3DPipelineBuffers;
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
typedef struct {
    BgConfig *unk_00;
    SpriteList *unk_04;
    G2dRenderer unk_08;
    GF_2DGfxResMan *unk_194[4];
    G3DPipelineBuffers *unk_1A4;
    NARC *unk_1A8;
} UnkStruct_ov69_0225D35C;

void ov47_02258C44(UnkStruct_ov69_0225D35C *param0);

void ov47_02258C44(UnkStruct_ov69_0225D35C *param0) {
    int v0;

    SpriteList_Delete(param0->unk_04);

    for (v0 = 0; v0 < 4; v0++) {
        Destroy2DGfxResObjMan(param0->unk_194[v0]);
    }

    ObjCharTransfer_Destroy();
    ObjPlttTransfer_Destroy();
    OamManager_Free();
}

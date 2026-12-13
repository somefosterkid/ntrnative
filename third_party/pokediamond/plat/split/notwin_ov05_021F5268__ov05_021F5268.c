#include <nitro.h>

#include "easy3d_object.h"
#include "graphics.h"
#include "sys_task.h"

void ov05_021F52AC(SysTask *task, void *param);

// overlay copy of Easy3DModel_Load
void ov05_021F5268(Easy3DModel *model, enum NarcID narcID, u32 memberIndex, enum HeapID heapID)
{
    model->data = LoadMemberFromNARC(narcID, memberIndex, FALSE, heapID, FALSE);
    model->set = NNS_G3dGetMdlSet(model->data);
    // NNS_G3dGetMdlByIdx(model->set, 0) of the D/P-era NitroSystem (no index bounds check)
    model->model = (NNSG3dResMdl *)((u8 *)model->set + ((const NNSG3dResDictMdlSetData *)((const NNSG3dResDictEntryHeader *)((u8 *)&model->set->dict + model->set->dict.ofsEntry))->data)->offset);
    model->texture = NNS_G3dGetTex(model->data);

    if (model->texture) {
        SysTask_ExecuteAfterVBlank(ov05_021F52AC, model, 1024);
    }
}

#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d_object.h"
#include "sys_task.h"

void ov05_021E5208(SysTask *task, void *param);

void ov05_021E5224(FieldEffectManager *fieldEffMan, Easy3DModel *model, u32 memberIndex, BOOL allocAtEnd)
{
    model->data = FieldEffectManager_AllocAndReadNARCWholeMember(fieldEffMan, memberIndex, allocAtEnd);
    model->set = NNS_G3dGetMdlSet(model->data);
    // NNS_G3dGetMdlByIdx(model->set, 0) of the D/P-era NitroSystem (no index bounds check)
    model->model = (NNSG3dResMdl *)((u8 *)model->set + ((const NNSG3dResDictMdlSetData *)((const NNSG3dResDictEntryHeader *)((u8 *)&model->set->dict + model->set->dict.ofsEntry))->data)->offset);
    model->texture = NNS_G3dGetTex(model->data);

    if (model->texture) {
        SysTask_ExecuteAfterVBlank(ov05_021E5208, model, 1024);
    }
}

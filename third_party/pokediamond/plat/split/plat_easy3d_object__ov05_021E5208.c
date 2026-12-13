#include "easy3d_object.h"

#include <nitro.h>
#include <string.h>

#include "easy3d.h"
#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void Easy3DModel_BindTexture(SysTask *task, void *param);
static void Easy3DModel_LoadInternal(Easy3DModel *model);
static void Easy3DAnim_LoadInternal(Easy3DAnim *anim, const Easy3DModel *model, void *data, NNSFndAllocator *allocator);

void Easy3DModel_Load(Easy3DModel *model, enum NarcID narcID, u32 memberIndex, enum HeapID heapID);

void Easy3DModel_LoadFrom(Easy3DModel *model, NARC *narc, u32 memberIndex, u32 heapID);

void Easy3DModel_BindTexture(SysTask *task, void *param)
{
    Easy3DModel *model = param;

    Easy3D_UploadTextureToVRAM(model->texture);
    Easy3D_BindTextureToResource(model->data, model->texture);
    SysTask_Done(task);
}

void Easy3DModel_Release(Easy3DModel *model);

void Easy3DAnim_LoadFrom(Easy3DAnim *anim, const Easy3DModel *model, NARC *narc, u32 memberIndex, enum HeapID heapID, NNSFndAllocator *allocator);

void Easy3DAnim_LoadFromData(Easy3DAnim *anim, const Easy3DModel *model, void *data, NNSFndAllocator *allocator);

void Easy3DAnim_Release(Easy3DAnim *anim, NNSFndAllocator *allocator);

void Easy3DAnim_UpdateLooped(Easy3DAnim *anim, fx32 frameDelta);

BOOL Easy3DAnim_Update(Easy3DAnim *anim, fx32 frameDelta);

void Easy3DAnim_SetFrame(Easy3DAnim *anim, fx32 frame);

fx32 Easy3DAnim_GetFrame(const Easy3DAnim *anim);

fx32 Easy3DAnim_GetFrameCount(const Easy3DAnim *anim);

void Easy3DObject_Init(Easy3DObject *obj, Easy3DModel *model);

void Easy3DObject_AddAnim(Easy3DObject *obj, Easy3DAnim *anim);

void Easy3DObject_RemoveAnim(Easy3DObject *obj, Easy3DAnim *anim);

void Easy3DObject_Draw(Easy3DObject *obj);

void Easy3DObject_DrawRotated(Easy3DObject *obj, const MtxFx33 *rotation);

void Easy3DObject_SetVisible(Easy3DObject *obj, BOOL visible);

BOOL Easy3DObject_IsVisible(const Easy3DObject *obj);

void Easy3DObject_SetPosition(Easy3DObject *obj, fx32 x, fx32 y, fx32 z);

void Easy3DObject_GetPosition(const Easy3DObject *obj, fx32 *outX, fx32 *outY, fx32 *outZ);

void Easy3DObject_SetScale(Easy3DObject *obj, fx32 x, fx32 y, fx32 z);

void Easy3DObject_GetScale(const Easy3DObject *obj, fx32 *outX, fx32 *outY, fx32 *outZ);

void Easy3DObject_SetRotation(Easy3DObject *obj, u16 angle, enum RotationAxis axis);

u16 Easy3DObject_GetRotation(const Easy3DObject *obj, enum RotationAxis axis);

void Easy3DAnim_LoadInternal(Easy3DAnim *anim, const Easy3DModel *model, void *data, NNSFndAllocator *allocator);

void Easy3DModel_LoadInternal(Easy3DModel *model);

/* D/P ripple / swamp ripple field effects (ov06_0224B0D4..ov06_0224B3D8; Platinum's ov5_021F2A7C.c / ov5_021F2BD0.c use the Easy3DAnim API instead) */
#ifndef DP_NOTWIN_OV06_0224B0D4_H
#define DP_NOTWIN_OV06_0224B0D4_H

#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d_object.h"
#include "overworld_anim_manager.h"
#include "sys_task_manager.h"

typedef struct DPFieldEffectAnimResources {
    FieldEffectManager *fieldEffMan;
    Easy3DModel model;
    Easy3DAnim anim;
    NNSFndAllocator allocator;
} DPFieldEffectAnimResources;

typedef struct DPFieldEffectAnimUserData {
    FieldEffectManager *fieldEffMan;
    DPFieldEffectAnimResources *resources;
} DPFieldEffectAnimUserData;

typedef struct DPFieldEffectAnimObject {
    NNSG3dAnmObj *anmObj;
    NNSFndAllocator allocator;
    fx32 frame;
    Easy3DObject obj;
} DPFieldEffectAnimObject;

typedef struct DPFieldEffectAnimContext {
    DPFieldEffectAnimObject *animObj;
    DPFieldEffectAnimUserData userData;
} DPFieldEffectAnimContext;

typedef struct DPFieldEffectModelResources {
    int refCount;
    BOOL loaded;
    BOOL modelReady;
    SysTask *loadTask;
    FieldEffectManager *fieldEffMan;
    NNSG3dRenderObj renderObj;
    NNSG3dResMdl *model;
    void *modelData;
} DPFieldEffectModelResources;

typedef struct DPFieldEffectMultiModelResources {
    FieldEffectManager *fieldEffMan;
    NNSG3dRenderObj renderObj[4];
    NNSG3dResMdl *model[4];
    void *modelData[4];
} DPFieldEffectMultiModelResources;

extern const u32 ov06_02251F18[4];

/* D/P-only ov05 field effect manager helpers (no Platinum counterpart with this signature) */
void ov05_021E5294(FieldEffectManager *fieldEffMan, NNSFndAllocator *allocator);
void ov05_021E5224(FieldEffectManager *fieldEffMan, Easy3DModel *model, u32 memberIndex, BOOL allocAtEnd);
void ov05_021E5260(FieldEffectManager *fieldEffMan, Easy3DAnim *anim, const Easy3DModel *model, NNSFndAllocator *allocator, u32 memberIndex, BOOL allocAtEnd);

void ov05_021E5198(FieldEffectManager *fieldEffMan, NNSG3dRenderObj *renderObj, NNSG3dResMdl **model, void **modelData);
void ov05_021E51EC(FieldEffectManager *fieldEffMan, u32 memberIndex, BOOL allocAtEnd, NNSG3dRenderObj *renderObj, NNSG3dResMdl **model, void **modelData);

#endif /* DP_NOTWIN_OV06_0224B0D4_H */

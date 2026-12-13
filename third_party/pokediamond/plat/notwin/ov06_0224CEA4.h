/* D/P field effect resources holding 4 models (ov06_0224CE5C load / ov06_0224CEA4 free) and other small ov06 no-twin prototypes */
#ifndef DP_NOTWIN_OV06_0224CEA4_H
#define DP_NOTWIN_OV06_0224CEA4_H

#include <nitro.h>
#include <nnsys.h>

#include "overlay005/field_effect_manager.h"

#include "struct_decls/map_object.h"

#include "field_task.h"

#define DP_FIELD_EFFECT_QUAD_MODEL_COUNT 4

typedef struct DPFieldEffectQuadModelResources {
    FieldEffectManager *fieldEffMan;
    NNSG3dRenderObj renderObjs[DP_FIELD_EFFECT_QUAD_MODEL_COUNT];
    NNSG3dResMdl *models[DP_FIELD_EFFECT_QUAD_MODEL_COUNT];
    void *modelData[DP_FIELD_EFFECT_QUAD_MODEL_COUNT];
} DPFieldEffectQuadModelResources;

/* user data / context of the map-object-attached 4-model anim (ov06_02251F28 funcs: Platinum ov5_021F3D90 family) */
typedef struct DPFieldEffectQuadModelAnimData {
    int modelIndex;
    FieldEffectManager *fieldEffMan;
    DPFieldEffectQuadModelResources *resources;
    MapObject *mapObj;
    NNSG3dRenderObj *renderObj;
} DPFieldEffectQuadModelAnimData;

typedef struct DPFieldEffectQuadModelAnimContext {
    int unk_00;
    BOOL hidden;
    int localID;
    int mapID;
    DPFieldEffectQuadModelAnimData userData;
} DPFieldEffectQuadModelAnimContext;

void ov06_0224CEA4(DPFieldEffectQuadModelResources *resources);

/* D/P encounter.c (no Platinum name yet) */
void sub_02046948(FieldTask *task, u32 param1, u32 *winFlag);
void ov06_02243DB8(FieldTask *task, u32 param1, u32 *winFlag);

#endif /* DP_NOTWIN_OV06_0224CEA4_H */

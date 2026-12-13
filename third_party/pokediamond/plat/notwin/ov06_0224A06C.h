/* D/P map-object-attached field effect drawing one of 6 shared models (ov06_0224A06C..ov06_0224A238;
   the model is picked from the map object's graphics ID 0x5B..0x60) */
#ifndef DP_NOTWIN_OV06_0224A06C_H
#define DP_NOTWIN_OV06_0224A06C_H

#include <nitro.h>
#include <nnsys.h>

#include "overlay005/field_effect_manager.h"

#include "map_object.h"

#define DP_FIELD_EFFECT_GFXID_MODEL_COUNT 6

typedef struct DPFieldEffectGfxIDModelResources {
    FieldEffectManager *fieldEffMan;
    NNSG3dRenderObj renderObjs[DP_FIELD_EFFECT_GFXID_MODEL_COUNT];
    NNSG3dResMdl *models[DP_FIELD_EFFECT_GFXID_MODEL_COUNT];
    void *modelData[DP_FIELD_EFFECT_GFXID_MODEL_COUNT];
} DPFieldEffectGfxIDModelResources;

typedef struct DPFieldEffectGfxIDModelUserData {
    int modelIndex;
    FieldEffectManager *fieldEffMan;
    NNSG3dRenderObj renderObj;
    MapObject *mapObj;
} DPFieldEffectGfxIDModelUserData;

typedef struct DPFieldEffectGfxIDModelContext {
    u32 unk_00;
    int localID;
    int mapID;
    DPFieldEffectGfxIDModelUserData userData;
} DPFieldEffectGfxIDModelContext;

void ov06_0224A06C(DPFieldEffectGfxIDModelResources *resources);
void ov06_0224A0B4(DPFieldEffectGfxIDModelResources *resources);
NNSG3dRenderObj ov06_0224A0D0(const DPFieldEffectGfxIDModelResources *resources, int modelIndex);
int ov06_0224A0F0(int graphicsID);
void ov06_0224A130(MapObject *mapObj);

#endif /* DP_NOTWIN_OV06_0224A06C_H */

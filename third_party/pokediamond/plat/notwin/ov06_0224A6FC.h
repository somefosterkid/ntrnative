/* D/P map-object-attached field effect animation (ov06_0224A6FC..ov06_0224A870; follows its map object until stopped) */
#ifndef DP_NOTWIN_OV06_0224A6FC_H
#define DP_NOTWIN_OV06_0224A6FC_H

#include <nitro.h>

#include "notwin/ov06_0224B0D4.h"

#include "map_object.h"

typedef struct DPFieldEffectMapObjAnimUserData {
    FieldEffectManager *fieldEffMan;
    DPFieldEffectAnimResources *resources;
    MapObject *mapObj;
} DPFieldEffectMapObjAnimUserData;

typedef struct DPFieldEffectMapObjAnimContext {
    u32 unk_00;
    int localID;
    int mapID;
    BOOL detached;
    DPFieldEffectMapObjAnimUserData userData;
    DPFieldEffectAnimObject *animObj;
} DPFieldEffectMapObjAnimContext;

typedef struct DPFieldEffectSingleModelResources {
    FieldEffectManager *fieldEffMan;
    NNSG3dRenderObj renderObj;
    NNSG3dResMdl *model;
    void *modelData;
} DPFieldEffectSingleModelResources;

typedef struct DPFieldEffectMapObjModelUserData {
    FieldEffectManager *fieldEffMan;
    DPFieldEffectSingleModelResources *resources;
    MapObject *mapObj;
} DPFieldEffectMapObjModelUserData;

typedef struct DPFieldEffectMapObjModelContext {
    u32 unk_00;
    int localID;
    int mapID;
    DPFieldEffectMapObjModelUserData userData;
} DPFieldEffectMapObjModelContext;

#endif /* DP_NOTWIN_OV06_0224A6FC_H */

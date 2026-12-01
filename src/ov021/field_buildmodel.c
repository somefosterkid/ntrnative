// From pokebw2 (GPL-3.0, https://github.com/fuddlesworth/pokebw2), src/ov036/field_buildmodel.c, ported by tools/port_file.py.
#include "types.h"
#include "constants/arc.h"
#include "constants/sound.h"
#include "field/field.h"
#include "field/field_actor.h"
#include "field/field_g3d_mapper.h"
#include "field/field_map.h"
#include "field/field_prop.h"
#include "field/zone.h"
#include "gfl/arc.h"
#include "gfl/g3d.h"
#include "gfl/heap.h"
#include "gfl/sound.h"
#include "gfl/std.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"
#include "nitro/fx/fx_mtx.h"
#include "system/area_data.h"
#include "system/rtc.h"
#include "field/field_map_chunk.h"

#ifdef SDK_PORT
#include "nitro/os.h"

int PortMapLoad_Sync(void);
int PortMapLoad_CheckOn(void);
void PortMapLoad_LogHeld(const char *game, unsigned frame, const char *what, unsigned id, int x, int z, int kind);
BOOL FieldChunk_PortHoldsProps(FieldChunk *chunk);
void FieldPropSystem_PortLinkHeldProps(FieldChunk *chunk);
void PortMapLoad_LogProps(const char *game, unsigned frame, unsigned n, unsigned hash);
static void PortProps_LogState(FieldPropSystem *system);
#endif

u16 func_ov021_0218bc1c(u32 param_1);
void func_ov021_0218bc40(FieldPropSystem *system, u32 arcId, u32 fileId, void *postFx);

struct FieldPropDoorResInfo {
    u8 pad[4];
    u16 id;
    s16 x;
    s16 y;
    s16 z;
};

// The tables' names are swan's
static const u8 FIELD_PROP_ANM_IDX_FOR_DAY_PART[DAY_PERIOD_COUNT] = { 0, 1, 2, 3, 3 };

static const struct FieldPropAnmController FIELD_PROP_ANMCNT_VTABLES[FIELD_PROP_ANMCNT_COUNT] = {
    { FieldPropAnmController_Static_Init, FieldPropAnmController_Static_Update,
      FieldPropAnmController_Static_ExecCommand },
    { FieldPropAnmController_Ambient_Init, FieldPropAnmController_Ambient_Update,
      FieldPropAnmController_Static_ExecCommand },
    { FieldPropAnmController_Static_Init, FieldPropAnmController_Dynamic_Update,
      FieldPropAnmController_Dynamic_ExecCommand },
    { FieldPropAnmController_RTC_Init, FieldPropAnmController_RTC_Update, FieldPropAnmController_Static_ExecCommand },
};

static const FieldPropDoorSounds DOOR_SOUND_ID_LUT[6] = {
    { 1, { SEQ_SE_FLD_20, SEQ_SE_FLD_21 } },    { 2, { SEQ_SE_FLD_22, SEQ_SE_FLD_22 } },
    { 5, { SEQ_SE_FLD_22, SEQ_SE_FLD_22 } },    { 13, { SEQ_SE_FLD_134, SEQ_SE_FLD_134 } },
    { 14, { SEQ_SE_FLD_138, SEQ_SE_FLD_139 } }, { 15, { SEQ_SE_FLD_22, SEQ_SE_FLD_22 } },
};

FieldPropSystem *FieldPropSystem_Create(HeapID heapId, FieldG3DMapper *mapper, u16 season) {
    FieldPropSystem *system = GFL_HeapAllocate(heapId, sizeof(FieldPropSystem), FALSE, "field_buildmodel.c", 403);
    s32 i;
    u32 j;

    system->heapId = heapId;
    system->mapper = mapper;
    FieldPropRTCState_Init(&system->rtcState, season);
    for (i = 0; i < 7; i++) {
        system->handles[i] = NULL;
    }
    for (j = 0; j < 0x120; j++) {
        FieldChunkPropHolder_Release(system, &system->chunkPropHolders[j]);
    }
    system->resBank.handles = NULL;
    system->resBank.count = 0;
    system->resBank.unk08 = NULL;
    system->resBank.unk0C = 0;
    system->resBank.unk10 = 0;
    system->resBank.unk14 = 0;
    system->resourceCount = 0;
    system->resources = NULL;
    system->resInstanceCount = 0;
    system->resInstances = NULL;
    return system;
}

void func_ov021_0218bc6c(FieldPropSystem *system);
void FieldPropSystem_Free(FieldPropSystem *system) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (system->handles[i] != NULL) {
            FieldPropHandle_Free(system->handles[i]);
        }
    }
    FieldPropSystem_FreeResInstances(system, &system->resBank);
    FieldPropSystem_FreeResources(system);
    FieldPropSystem_FreeResBundle(system);
    func_ov021_0218bc6c(system);
    GFL_HeapFree(system);
}


void FieldPropRTCState_Update(FieldPropRTCState *state);
void FieldPropSystem_UpdateResInstance(FieldPropSystem *system, FieldPropResInstance *instance);


void FieldPropSystem_Update(FieldPropSystem *system) {
    s32 i;
    u32 j;

#ifdef SDK_PORT
    PortProps_LogState(system);
#endif
    FieldPropRTCState_Update(&system->rtcState);
    for (i = 0; i < 7; i++) {
        if (system->handles[i] != NULL) {
            FieldPropSystem_UpdateResInstance(system, &system->handles[i]->instance);
        }
    }
    for (j = 0; j < system->resInstanceCount; j++) {
        FieldPropSystem_UpdateResInstance(system, &system->resInstances[j]);
    }
}

void FieldPropSystem_DrawAllHandles(FieldPropSystem *system) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (system->handles[i] != NULL) {
            FieldPropHandle_Draw(system->handles[i]);
        }
    }
}

void FieldPropSystem_LoadTextures(FieldPropSystem *system, u32 arcId, u32 fileId, void *postFx);
void FieldPropSystem_LoadArea(FieldPropSystem *system, u16 zoneId, AreaData *area, void *postFx) {
    u32 bundleId = func_ov021_0218bc1c(ZoneData_GetAreaID(zoneId));
    u32 defaultResId;
    u32 bundleArcId;
    u32 textureArcId;

    if (AreaData_IsExterior(area)) {
        bundleArcId = 0xe5;
        textureArcId = 0xb0;
        defaultResId = 0x15;
    } else {
        bundleArcId = 0xe6;
        textureArcId = 0xb1;
        defaultResId = 0x14;
    }
    FieldPropSystem_LoadResBundle(system, (u16)bundleArcId, bundleId);
    func_ov021_0218bc40(system, (u16)textureArcId, bundleId, postFx);
    FieldPropSystem_BuildResIDLUT(system, defaultResId);
    FieldPropSystem_InitResources(system, postFx);
    FieldPropSystem_InstantiateResources(system, &system->resBank);
}


void *FieldPropSystem_FindResInfo(FieldPropSystem *system, u32 resId) {
    u32 index = FieldPropSystem_ConvResIDToIndex(system, resId);
    return FieldPropResBundle_GetResInfo(system->resBundle, index);
}

void *FieldPropSystem_GetResInfo(FieldPropSystem *system, u32 index) {
    return FieldPropResBundle_GetResInfo(system->resBundle, index);
}

BOOL FieldPropSystem_CheckCreateDoorReq(FieldPropSystem *system, u32 resId, VecFx32 *position, u32 *resIndex) {
    struct FieldPropDoorResInfo *info;
    s32 x;
    s32 y;
    s32 z;

    info = FieldPropSystem_FindResInfo(system, resId);
    if (info->id == 0xffff) {
        return FALSE;
    }
    *resIndex = FieldPropSystem_ConvResIDToIndex(system, info->id);
    x = info->x << 12;
    z = info->z << 12;
    y = info->y << 12;
    position->x = x;
    position->y = y;
    position->z = z;
    return TRUE;
}

s32 FieldPropSystem_InstantiateProps(FieldPropSystem *system, FieldChunk *chunk, const FieldPropSourceInfo *infos,
                                     s32 count) {
    FieldPropInstance instance;
    s32 i;
    s32 n;
    u16 resId;

    i = 0;
    n = 0;
    while (i < count) {
        FieldPropSystem_InstantiateFromInfo(system, chunk, &infos[i], n);
        resId = infos[i].lowResId + (infos[i].highResId << 8);
        if (FieldPropSystem_CheckCreateDoorReq(system, resId, &instance.pos.position, &instance.resIndex) == TRUE) {
            instance.pos.rotationY = infos[i].unkC;
            n++;
            instance.pos.position.x += infos[i].x;
            instance.pos.position.y += infos[i].y;
            instance.pos.position.z -= infos[i].z;
            FieldPropSystem_LinkPropToChunk(system, chunk, &instance, n);
        }
        n++;
        i++;
    }
    return n;
}

void FieldPropSystem_UnlinkChunk(FieldPropSystem *system, FieldChunk *chunk) {
    FieldPropSystem_ReleaseChunkPropHolders(system, chunk);
}

void FieldPropSystem_InstantiateFromInfo(FieldPropSystem *system, FieldChunk *chunk, const struct FieldPropSourceInfo *info,
                                         u32 propIndex) {
    FieldPropInstance instance;
    u16 resId;
    s32 x, y, z;

    resId = info->lowResId + (info->highResId << 8);
    instance.resIndex = FieldPropSystem_ConvResIDToIndex(system, resId);
    x = info->x;
    z = -info->z;
    y = info->y;
    instance.pos.position.x = x;
    instance.pos.position.y = y;
    instance.pos.position.z = z;
    instance.pos.rotationY = info->unkC;
    FieldPropSystem_LinkPropToChunk(system, chunk, &instance, propIndex);
}

void FieldPropSystem_DeleteHandle(FieldPropSystem *system, FieldPropHandle *handle) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (system->handles[i] == handle) {
            system->handles[i] = NULL;
            return;
        }
    }
}

void FieldPropSystem_RegistHandle(FieldPropSystem *system, FieldPropHandle *handle) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (system->handles[i] == NULL) {
            system->handles[i] = handle;
            return;
        }
    }
}

FieldPropHandle *FieldPropSystem_FindHandleByID(FieldPropSystem *system, u32 id) {
    u16 index;
    u16 marker;

    index = id & 0xffff000f;
    marker = id & 0xfff0;
    if (marker != 0xfff0) {
        return NULL;
    }
    if (index >= 7) {
        return NULL;
    }
    return system->handles[index];
}

u16 FieldPropSystem_GetHandleID(FieldPropSystem *system, FieldPropHandle *handle) {
    s32 i;

    if (handle == NULL) {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        if (system->handles[i] == handle) {
            return 0xfff0 | i;
        }
    }
    return 0;
}

FieldPropResBank *FieldPropSystem_GetResBank(FieldPropSystem *system) {
    return &system->resBank;
}

void FieldPropSystem_LoadResBundle(FieldPropSystem *system, u32 arcId, u32 fileId) {
    ArcTool *arc;

    arc = GFL_ArcSysCreateFileHandle(arcId, HEAPID_TAIL(system->heapId));
    if (GFL_ArcToolGetDataMax(arc) <= fileId) {
        fileId = 0;
    }
    system->resBundle = GFL_ArcToolReadHeapNew(arc, fileId, system->heapId);
    system->resInfoCount = (u32)system->resBundle->countFlags >> 1;
    if (system->resInfoCount > NELEMS(system->resIdToIndex)) {
        system->resInfoCount = 0x80;
    }
    GFL_ArcToolFree(arc);
}

void FieldPropSystem_FreeResBundle(FieldPropSystem *system) {
    GFL_HeapFree(system->resBundle);
    system->resInfoCount = 0;
}


void FieldPropSystem_BuildResIDLUT(FieldPropSystem *system, u32 defaultResId) {
    u8 i;
    u8 defaultIndex;
    s32 j;
    FieldPropResInfo *info;

    MI_CpuFill8(system->resIdToIndex, 0x80, sizeof(system->resIdToIndex));
    for (i = 0; i < system->resInfoCount; i++) {
        info = FieldPropSystem_GetResInfo(system, i);
        system->resIdToIndex[info->resId] = i;
    }
    defaultIndex = system->resIdToIndex[defaultResId];
    for (j = 0; j < (s32)sizeof(system->resIdToIndex); j++) {
        if (system->resIdToIndex[j] == 0x80) {
            system->resIdToIndex[j] = defaultIndex;
        }
    }
}

u32 FieldPropSystem_ConvResIDToIndex(const FieldPropSystem *system, u32 resId) {
    u8 index;

    if (resId >= sizeof(system->resIdToIndex)) {
        resId = 0;
    }
    index = system->resIdToIndex[resId];
    if (index >= 0x80 || index >= system->resInfoCount) {
        index = 0;
    }
    return index;
}

void *FieldPropResBundle_GetResInfo(FieldPropResBundle *bundle, u32 index) {
    return (u8 *)bundle + bundle->offsets[index];
}

void *FieldPropResBundle_GetModelData(FieldPropResBundle *bundle, u32 index) {
    u32 count;

    count = (u32)bundle->countFlags >> 1;
    return (u8 *)bundle + bundle->offsets[count + index];
}

void *FieldPropResAnmHeader_GetAnmData(FieldPropResAnmHeader *header, u32 index) {
    return (u8 *)header + header->animationIds[index];
}


u16 func_ov021_0218bc1c(u32 param_1) {
    if (param_1 >= 0xd2) {
        return param_1 - 0xd2;
    }
    if (param_1 >= 2) {
        return (s32)(param_1 - 2) / 4;
    }
    return 0;
}

BOOL func_ov021_0218d0d8(void *resource, const u8 *lut);
void func_ov021_0218bc40(FieldPropSystem *system, u32 arcId, u32 fileId, void *postFx) {
    system->textureResource = GFL_G3DSysReadArcSysResource(arcId, fileId);
    if (postFx != NULL) {
        func_ov021_0218d0d8(system->textureResource, postFx);
    }
    if (GFL_G3DResUploadAndReleaseTexData(system->textureResource) == FALSE) {
        return;
    }
}

void func_ov021_0218bc6c(FieldPropSystem *system) {
    if (system->textureResource != NULL) {
        GFL_G3DResFreeTexData(system->textureResource);
        GFL_G3DResFree(system->textureResource);
        system->textureResource = NULL;
    }
}




u32 FieldPropResAnmHeader_GetAnmCount(const FieldPropResAnmHeader *header) {
    u32 i = 0;
    u32 count = 0;

    for (; i < 4; i++) {
        if (header->animationIds[i] != 0xffffffff) {
            count++;
        }
    }
    return count;
}

FieldPropResAnmHeader *FieldPropResInfo_GetAnmHeader(FieldPropResInfo *resInfo) {
    return &resInfo->animationHeader;
}

u8 FieldPropResInfo_GetTypeConv(const FieldPropResInfo *resInfo) {
    const u8 lut[16] = { 0, 1, 1, 1, 2, 0, 3, 4, 5, 6, 7, 8, 9, 1, 1, 1 };
    u16 type = resInfo->type;

    if (type >= 16) {
        return 0;
    }
    return lut[type];
}

void FieldPropRTCState_Init(FieldPropRTCState *state, u8 season) {
    state->dayPeriod = 5;
    state->season = season;
    FieldPropRTCState_Update(state);
}

void FieldPropRTCState_Update(FieldPropRTCState *state) {
    state->previousDayPeriod = state->dayPeriod;
    state->dayPeriod = GetRealTimeDayPeriod(state->season);
    state->dayPartChanged = state->dayPeriod != state->previousDayPeriod;
    state->playAnmIndex = FIELD_PROP_ANM_IDX_FOR_DAY_PART[state->dayPeriod];
}

BOOL FieldPropRTCState_HasDayPartChanged(FieldPropRTCState *state) {
    return state->dayPartChanged;
}

u8 FieldPropRTCState_GetPlayAnmIndex(FieldPropRTCState *state) {
    return state->playAnmIndex;
}

void FieldPropSystem_InitResources(FieldPropSystem *system, void *postFx) {
    u32 count = system->resInfoCount;
    u8 i;

    if (count != 0) {
        system->resourceCount = count;
        system->resources = GFL_HeapAllocate(system->heapId, count * sizeof(FieldPropResource), TRUE,
                                             "field_buildmodel.c", 1119);
        for (i = 0; i < system->resourceCount; i++) {
            FieldPropSystem_InitResource(system, &system->resources[i], i, postFx);
        }
    }
}

void FieldPropSystem_FreeResources(FieldPropSystem *system) {
    u32 i;

    if (system->resources != NULL) {
        for (i = 0; i < system->resourceCount; i++) {
            FieldPropResource_Free(&system->resources[i]);
        }
        GFL_HeapFree(system->resources);
        system->resourceCount = 0;
        system->resources = NULL;
    }
}

void FieldPropSystem_InstantiateResources(FieldPropSystem *system, FieldPropResBank *bank) {
    u32 count = system->resInfoCount;
    u32 i;
    FieldPropResInstance *instance;

    if (count != 0) {
        bank->count = count;
        bank->handles = GFL_HeapAllocate(system->heapId, count * sizeof(FieldPropResInstanceHandle), TRUE,
                                         "field_buildmodel.c", 1168);
        system->resInstanceCount = count;
        system->resInstances = GFL_HeapAllocate(system->heapId, count * sizeof(FieldPropResInstance), TRUE,
                                                "field_buildmodel.c", 1172);
        for (i = 0; i < system->resInstanceCount; i++) {
            instance = system->resInstances;
            FieldPropResInstance_Init(system, &instance[i], &system->resources[i]);
            bank->handles[i].actor = instance[i].actor;
            bank->handles[i].unk4 = 0;
        }
    }
}

void FieldPropSystem_FreeResInstances(FieldPropSystem *system, FieldPropResBank *bank) {
    u32 i;

    if (bank->handles != NULL) {
        GFL_HeapFree(bank->handles);
        bank->handles = NULL;
    }
    if (bank->unk08 != NULL) {
        GFL_HeapFree(bank->unk08);
        bank->unk08 = NULL;
    }
    if (system->resInstances != NULL) {
        for (i = 0; i < system->resInstanceCount; i++) {
            FieldPropResInstance_Free(&system->resInstances[i]);
        }
        GFL_HeapFree(system->resInstances);
        system->resInstanceCount = 0;
        system->resInstances = NULL;
    }
}

void FieldPropSystem_InitResource(FieldPropSystem *system, FieldPropResource *resource, u32 index, void *postFx) {
    FieldPropResAnmHeader *header;
    s32 count;
    s32 i;

    resource->info = FieldPropSystem_GetResInfo(system, index);
    resource->model = GFL_HeapAllocate(system->heapId, GFL_G3DResGetAllocSize(), TRUE, "field_buildmodel.c", 1232);
    GFL_G3DResSetup(resource->model, FieldPropResBundle_GetModelData(system->resBundle, index));
    header = FieldPropResInfo_GetAnmHeader(resource->info);
    count = FieldPropResAnmHeader_GetAnmCount(header);
    for (i = 0; i < 4; i++) {
        if (i < count) {
            resource->animations[i] =
                GFL_HeapAllocate(system->heapId, GFL_G3DResGetAllocSize(), TRUE, "field_buildmodel.c", 1243);
            GFL_G3DResSetup(resource->animations[i], FieldPropResAnmHeader_GetAnmData(header, i));
        } else {
            resource->animations[i] = NULL;
        }
    }
}

void FieldPropResource_Free(FieldPropResource *resource) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (resource->animations[i] != NULL) {
            GFL_HeapFree(resource->animations[i]);
            resource->animations[i] = NULL;
        }
    }
    if (resource->model != NULL) {
        GFL_HeapFree(resource->model);
        resource->model = NULL;
    }
}

void FieldPropResInstance_Init(FieldPropSystem *system, FieldPropResInstance *instance, FieldPropResource *resource) {
    FieldPropResAnmHeader *header = FieldPropResInfo_GetAnmHeader(resource->info);
    G3DModel *model = GFL_G3DMdlCreate(resource->model, 0, system->textureResource);
    void *animations[4];
    s32 i;
    FieldPropAnmControllerType type;

    for (i = 0; i < 4; i++) {
        if (resource->animations[i] != NULL) {
            animations[i] = GFL_G3DAnmCreate(model, resource->animations[i], 0);
        } else {
            animations[i] = NULL;
        }
    }
    instance->actor = GFL_G3DActorCreate(model, animations, 4);
    instance->resource = resource;
    type = header->controllerType;
    FIELD_PROP_ANMCNT_VTABLES[type].init(system, instance);
}


void FieldPropAnmController_Static_Init(FieldPropSystem *system, FieldPropResInstance *instance) {
    s32 i;
    u32 state;

    i = 0;
    state = 0;
    for (; i < 4; i++) {
        instance->animationState[i] = state;
    }
}

void FieldPropAnmController_Ambient_Init(FieldPropSystem *system, FieldPropResInstance *instance) {
    FieldPropResAnmHeader *header;
    u32 count;
    s32 i;
    u32 playing;

    header = FieldPropResInfo_GetAnmHeader(instance->resource->info);
    count = header->ambientAnimationCount;
    i = 0;
    playing = 1;
    for (; i < 4 && (u32)i < count; i++) {
        GFL_G3DActorBindAnm(instance->actor, i);
        GFL_G3DActorResetAnmFrame(instance->actor, i);
        instance->animationState[i] = playing;
    }
    for (; i < 4; i++) {
        instance->animationState[i] = 0;
    }
}

void FieldPropAnmController_RTC_Init(FieldPropSystem *system, FieldPropResInstance *instance) {
    u32 animation;
    s32 i;
    u32 stopped;

    FieldPropResInfo_GetAnmHeader(instance->resource->info);
    animation = FieldPropRTCState_GetPlayAnmIndex(&system->rtcState);
    i = 0;
    stopped = 0;
    for (; i < 4; i++) {
        if (i != animation) {
            instance->animationState[i] = stopped;
        } else {
            GFL_G3DActorBindAnm(instance->actor, i);
            GFL_G3DActorResetAnmFrame(instance->actor, i);
            instance->animationState[i] = 1;
        }
    }
}

void FieldPropResInstance_Free(FieldPropResInstance *instance) {
    G3DModel *model;
    void *animation;
    s32 count;
    s32 i;

    if (instance->actor != NULL) {
        count = GFL_G3DActorGetAnmCount(instance->actor);
        for (i = 0; i < count; i++) {
            animation = GFL_G3DActorGetAnm(instance->actor, i);
            if (animation != NULL) {
                GFL_G3DAnmFree(animation);
            }
        }
        model = GFL_G3DActorGetMdl(instance->actor);
        GFL_G3DActorFree(instance->actor);
        instance->actor = NULL;
        instance->resource = NULL;
        GFL_G3DMdlFree(model);
    }
}

void FieldPropSystem_UpdateResInstance(FieldPropSystem *system, FieldPropResInstance *instance) {
    FieldPropResAnmHeader *header;
    u32 type;

    header = FieldPropResInfo_GetAnmHeader(instance->resource->info);
    type = header->controllerType;
    if (instance->actor != NULL) {
        FIELD_PROP_ANMCNT_VTABLES[type].update(system, instance);
    }
}


void FieldPropAnmController_Static_Update(FieldPropSystem *system, FieldPropResInstance *instance) {
}

void FieldPropAnmController_RTC_Update(FieldPropSystem *system, FieldPropResInstance *instance) {
    u32 animation;

    animation = FieldPropRTCState_GetPlayAnmIndex(&system->rtcState);
    if (FieldPropRTCState_HasDayPartChanged(&system->rtcState)) {
        FieldPropResInstance_AnmStopAll(instance);
        GFL_G3DActorBindAnm(instance->actor, animation);
        GFL_G3DActorResetAnmFrame(instance->actor, animation);
        instance->animationState[animation] = 1;
    } else {
        GFL_G3DActorStepAnmFrameLoop(instance->actor, animation, FX32_ONE);
    }
}

void FieldPropAnmController_Ambient_Update(FieldPropSystem *system, FieldPropResInstance *instance) {
    s32 i;

    for (i = 0; i < 4; i++) {
        GFL_G3DActorStepAnmFrameLoop(instance->actor, i, FX32_ONE);
    }
}

void FieldPropAnmController_Dynamic_Update(FieldPropSystem *system, FieldPropResInstance *instance) {
    fx32 step;
    s32 i;

    step = FX32_ONE;
    i = 0;
    for (; i < 4; i++) {
        switch (instance->animationState[i]) {
        case 0:
        case 2:
            break;
        case 3:
            if (!GFL_G3DActorStepAnmFrame(instance->actor, i, step)) {
                instance->animationState[i] = 2;
            }
            break;
        case 4:
            if (!GFL_G3DActorStepAnmFrame(instance->actor, i, -step)) {
                GFL_G3DActorSetAnmFrame(instance->actor, i, 0);
                instance->animationState[i] = 2;
            }
            break;
        case 1:
            GFL_G3DActorStepAnmFrameLoop(instance->actor, i, step);
            break;
        }
    }
}

void FieldPropResInstance_AnmSetPlay(FieldPropResInstance *instance, u32 animation) {
    FieldPropResAnmHeader *header;
    s32 count;
    s32 i;
    u32 offset;
    u32 index;

    header = FieldPropResInfo_GetAnmHeader(instance->resource->info);
    count = header->ambientAnimationCount;
    offset = count * animation;
    i = 0;
    if (count <= 0) {
        return;
    }
    do {
        index = offset + i;
        GFL_G3DActorBindAnm(instance->actor, index);
        GFL_G3DActorResetAnmFrame(instance->actor, index);
        instance->animationState[offset + i] = 3;
        i++;
    } while (i < header->ambientAnimationCount);
}

void FieldPropResInstance_AnmSetPlayLoop(FieldPropResInstance *instance, u32 animation) {
    FieldPropResAnmHeader *header;
    s32 count;
    s32 i;
    u32 offset;
    u32 index;

    header = FieldPropResInfo_GetAnmHeader(instance->resource->info);
    count = header->ambientAnimationCount;
    offset = count * animation;
    i = 0;
    if (count <= 0) {
        return;
    }
    do {
        index = offset + i;
        GFL_G3DActorBindAnm(instance->actor, index);
        GFL_G3DActorResetAnmFrame(instance->actor, index);
        instance->animationState[offset + i] = 1;
        i++;
    } while (i < header->ambientAnimationCount);
}

void FieldPropResInstance_AnmSetPlayInv(FieldPropResInstance *instance, u32 animation) {
    FieldPropResAnmHeader *header;
    s32 count;
    s32 i;
    u32 offset;
    u32 index;
    void *animationObj;
    NNSG3dAnmObj *renderObj;
    fx32 frame;

    header = FieldPropResInfo_GetAnmHeader(instance->resource->info);
    count = header->ambientAnimationCount;
    offset = count * animation;
    i = 0;
    if (count <= 0) {
        return;
    }
    do {
        index = offset + i;
        GFL_G3DActorBindAnm(instance->actor, index);
        animationObj = GFL_G3DActorGetAnm(instance->actor, index);
        renderObj = GFL_G3DAnmGetRenderObj(animationObj);
        frame = NNS_G3dAnmObjGetNumFrame(renderObj);
        GFL_G3DActorSetAnmFrame(instance->actor, index, &frame);
        instance->animationState[offset + i] = 4;
        i++;
    } while (i < header->ambientAnimationCount);
}

void FieldPropResInstance_AnmSetPause(FieldPropResInstance *instance, u32 animation) {
    FieldPropResAnmHeader *header;
    s32 count;
    s32 i;
    u32 offset;

    header = FieldPropResInfo_GetAnmHeader(instance->resource->info);
    count = header->ambientAnimationCount;
    offset = count * animation;
    i = 0;
    if (count <= 0) {
        return;
    }
    do {
        if (instance->animationState[offset + i] != 0) {
            instance->animationState[offset + i] = 2;
        }
        i++;
    } while (i < header->ambientAnimationCount);
}

void FieldPropResInstance_AnmStopAll(FieldPropResInstance *instance) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (instance->animationState[i] != 0) {
            GFL_G3DActorUnbindAnm(instance->actor, i);
            instance->animationState[i] = 0;
        }
    }
}

void FieldPropResInstance_CallAnmCmd(FieldPropResInstance *instance, u32 animation, u32 command) {
    FieldPropResAnmHeader *header;
    u8 index;
    u32 type;

    header = FieldPropResInfo_GetAnmHeader(instance->resource->info);
    type = header->controllerType;
    index = animation;
    if (index >= 4) {
        index = 0;
    }
    FIELD_PROP_ANMCNT_VTABLES[type].command(instance, index, command);
}


void FieldPropAnmController_Dynamic_ExecCommand(FieldPropResInstance *instance, u32 animation, u32 command) {
    switch (command) {
    case 0:
        FieldPropResInstance_AnmStopAll(instance);
        FieldPropResInstance_AnmSetPlay(instance, animation);
        break;
    case 1:
        FieldPropResInstance_AnmStopAll(instance);
        FieldPropResInstance_AnmSetPlayInv(instance, animation);
        break;
    case 2:
        FieldPropResInstance_AnmStopAll(instance);
        FieldPropResInstance_AnmSetPlayLoop(instance, animation);
        break;
    case 3:
        FieldPropResInstance_AnmSetPause(instance, animation);
        break;
    case 4:
        FieldPropResInstance_AnmStopAll(instance);
        break;
    }
}

void FieldPropAnmController_Static_ExecCommand(FieldPropResInstance *instance, u32 animation, u32 command) {
}

BOOL FieldPropResInstance_IsAnmIdle(FieldPropResInstance *instance, u32 animation) {
    u8 index;

    index = animation;
    if (index >= 4) {
        index = 0;
    }
    switch (instance->animationState[index]) {
    case 0:
        return TRUE;
    case 1:
        return FALSE;
    case 2:
        return TRUE;
    case 3:
    case 4:
        return FALSE;
    default:
        break;
    }
    return FALSE;
}

fx32 func_ov021_0218c47c(FieldPropResInstance *instance, u32 animation) {
    fx32 frame;

    GFL_G3DActorGetAnmFrame(instance->actor, animation, &frame);
    return frame;
}


void FieldChunkPropHolder_Release(FieldPropSystem *system, FieldChunkPropHolder *holder) {
    holder->chunk = NULL;
    holder->savedResIndex = 0xffffffff;
    holder->propIndex = 0;
    holder->visible = 0;
    holder->instance = NULL;
}

FieldChunkPropHolder *FieldPropSystem_LinkPropToChunk(FieldPropSystem *system, FieldChunk *chunk,
                                                      FieldPropInstance *instance, u32 propIndex) {
    FieldChunkPropHolder *holder;
    u32 i;

#ifdef SDK_PORT
    // a block loaded at once (field_g3d_map.c, BWPORT_MAPLOAD_SYNC): the prop is drawn from now on and takes its holder
    // in the call the DS would link it (FieldPropSystem_PortLinkHeldProps)
    if (FieldChunk_PortHoldsProps(chunk)) {
        FieldPropSystem_InstantiateProp(chunk, instance, propIndex);
        return NULL;
    }
#endif
    for (i = 0; i < 0x120; i++) {
        holder = &system->chunkPropHolders[i];
        if (holder->chunk != NULL) {
            continue;
        }
        FieldPropSystem_InstantiateProp(chunk, instance, propIndex);
        holder->chunk = chunk;
        holder->savedResIndex = -1;
        holder->propIndex = propIndex;
        holder->visible = TRUE;
        holder->instance = FieldChunk_GetPropInstance(chunk, propIndex);
        return holder;
    }
    return NULL;
}

#ifdef SDK_PORT
// field_g3d_map.c's FieldChunk_CallLoaderUpdate, in the call the DS's setup links a block loaded at once (propHold): its
// props, in the block's instances since the load (LinkPropToChunk above), take holders now as LinkPropToChunk gives them,
// the first free one, in the order the setup linked them: rising prop index (InstantiateProps' n and its doors' n + 1,
// the resort's count + i after them), every slot the load filled (ChangeDatID emptied them all before it). With no
// holder free the DS never instantiated the prop: it goes
void FieldPropSystem_PortLinkHeldProps(FieldChunk *chunk) {
    FieldPropSystem *system = FieldChunkContext_GetPropSystem(chunk->context);
    FieldChunkPropHolder *holder;
    FieldPropInstance *instance;
    u32 i;
    u32 j;

    for (j = 0; j < chunk->propCapacity1; j++) {
        instance = FieldChunk_GetPropInstance(chunk, j);
        if (instance == NULL) {
            continue;
        }
        holder = NULL;
        for (i = 0; i < 0x120; i++) {
            if (system->chunkPropHolders[i].chunk == NULL) {
                holder = &system->chunkPropHolders[i];
                break;
            }
        }
        if (holder == NULL) {
            FieldChunk_ReleasePropInstance(chunk, j);
            continue;
        }
        holder->chunk = chunk;
        holder->savedResIndex = -1;
        holder->propIndex = j;
        holder->visible = TRUE;
        holder->instance = instance;
    }
}

// BWPORT_MAPLOAD_CHECK: a prop a search meets on a block whose props the DS has not linked yet (propHold). SYNC=1: the
// block's props have no holders yet, so the search cannot return it; the "held" line says it would have. SYNC=2 (no
// hold): "early", the search returned a prop the DS's would not have
static void PortProps_LogHeld(FieldPropSystem *system, const FieldPropAreaBounds *bounds, u32 filter) {
    FieldG3DMapper *mapper = system->mapper;
    FieldPropInstance *instance;
    FieldChunk *chunk;
    VecFx32 base;
    fx32 x;
    fx32 z;
    u32 index;
    u32 i;
    u32 j;

    if (!PortMapLoad_CheckOn() || mapper == NULL) {
        return;
    }
    for (i = 0; i < mapper->chunkCapacity; i++) {
        chunk = mapper->chunkHandles[i].chunk;
        if (chunk == NULL || chunk->propHold == 0) {
            continue;
        }
        FieldChunk_GetWorldPos(chunk, &base);
        for (j = 0; j < chunk->propCapacity1; j++) {
            instance = FieldChunk_GetPropInstance(chunk, j);
            if (instance == NULL) {
                continue;
            }
            index = instance->resIndex;
            if (index >= 0x80 || index >= system->resInfoCount) {
                index = 0;
            }
            if (filter != 0 && filter != FieldPropResInfo_GetTypeConv(FieldPropSystem_GetResInfo(system, index))) {
                continue;
            }
            x = base.x + instance->pos.position.x;
            z = base.z + instance->pos.position.z;
            if (bounds->minX <= x && bounds->maxX >= x && bounds->minZ <= z && bounds->maxZ >= z) {
                PortMapLoad_LogHeld("gen5", OS_GetVBlankCount(), "prop", chunk->reqLoadDatID, x >> 16, z >> 16,
                                    PortMapLoad_Sync() == 1 ? 0 : 1);
            }
        }
    }
}

// BWPORT_MAPLOAD_CHECK: a line each frame the prop holders change (PortMapLoad_LogProps: their count and a hash of every
// linked slot's number, block (its handle in the mapper), prop index, kind, place and visibility): what every prop search
// walks, in its order. BWPORT_MAPLOAD_SYNC=0 and 1 must print the same lines (the DS's slots, on the DS's frames)
static void PortProps_LogState(FieldPropSystem *system) {
    static u32 sLast;
    FieldG3DMapper *mapper = system->mapper;
    FieldChunkPropHolder *holder;
    u32 v[7];
    u32 h = 2166136261u;
    u32 n = 0;
    u32 i;
    u32 k;

    if (!PortMapLoad_CheckOn() || mapper == NULL) {
        return;
    }
    for (i = 0; i < 0x120; i++) {
        holder = &system->chunkPropHolders[i];
        if (holder->chunk == NULL) {
            continue;
        }
        for (k = 0; k < mapper->chunkCapacity && mapper->chunkHandles[k].chunk != holder->chunk; k++) {
        }
        v[0] = i;
        v[1] = k;
        v[2] = holder->propIndex;
        v[3] = holder->instance != NULL ? holder->instance->resIndex : 0xfffffffe;
        v[4] = holder->instance != NULL ? (u32)holder->instance->pos.position.x : 0;
        v[5] = holder->instance != NULL ? (u32)holder->instance->pos.position.z : 0;
        v[6] = holder->visible;
        for (k = 0; k < sizeof(v); k++) {
            h = (h ^ ((const u8 *)v)[k]) * 16777619u;
        }
        n++;
    }
    if (h != sLast) {
        sLast = h;
        PortMapLoad_LogProps("gen5", OS_GetVBlankCount(), n, h);
    }
}
#endif

void FieldPropSystem_ReleaseChunkPropHolders(FieldPropSystem *system, FieldChunk *chunk) {
    FieldChunkPropHolder *holders;
    s32 i;

    i = 0;
    holders = system->chunkPropHolders;
    for (; i < 0x120; i++) {
        if (holders[i].chunk == chunk) {
            FieldPropSystem_ReleaseChunkPropHolder(system, &holders[i]);
        }
    }
}

void FieldPropSystem_ReleaseChunkPropHolder(FieldPropSystem *system, FieldChunkPropHolder *holder) {
    FieldChunk_ReleasePropInstance(holder->chunk, holder->propIndex);
    FieldChunkPropHolder_Release(system, holder);
}

u8 FieldChunkPropHolder_GetResIndex(FieldChunkPropHolder *holder) {
    if (holder->instance->resIndex == 0xffffffff) {
        return holder->savedResIndex;
    }
    return holder->instance->resIndex;
}

void FieldChunkPropHolder_SetVisible(FieldChunkPropHolder *holder, BOOL visible) {
    if (visible) {
        holder->instance->resIndex = holder->savedResIndex;
        holder->savedResIndex = 0xffffffff;
        holder->visible = 1;
    } else {
        holder->savedResIndex = holder->instance->resIndex;
        holder->instance->resIndex = 0xffffffff;
        holder->visible = 0;
    }
}

void FieldChunkPropHolder_ChangeResID(FieldPropSystem *system, FieldChunkPropHolder *holder, u32 resId) {
    holder->instance->resIndex = FieldPropSystem_ConvResIDToIndex(system, resId);
}

FieldChunkPropHolder **FieldPropSystem_FindPropsInArea(FieldPropSystem *system, const FieldPropAreaBounds *bounds,
                                                       u32 filter, u32 *count) {
    u32 found = 0;
    FieldChunkPropHolder **props =
        GFL_HeapAllocate(system->heapId, 32 * sizeof(FieldChunkPropHolder *), TRUE, "field_buildmodel.c", 1865);
    u32 i;
    FieldChunkPropHolder *holder;
    VecFx32 position;
    BOOL inside;
    fx32 x;
    fx32 z;

    for (i = 0; i < 0x120; i++) {
        holder = &system->chunkPropHolders[i];
        if (holder->chunk == NULL) {
            continue;
        }
        if (filter != 0 && filter != FieldChunkPropHolder_GetPropType(system, holder)) {
            continue;
        }
        FieldChunk_GetWorldPos(holder->chunk, &position);
        VEC_Add(&holder->instance->pos.position, &position, &position);
        z = position.z;
        x = position.x;
        if (bounds->minX <= x && bounds->maxX >= x && bounds->minZ <= z && bounds->maxZ >= z) {
            inside = TRUE;
        } else {
            inside = FALSE;
        }
        if (inside == TRUE) {
            props[found] = holder;
            found++;
        }
    }
#ifdef SDK_PORT
    PortProps_LogHeld(system, bounds, filter);
#endif
    *count = found;
    return props;
}


FieldChunkPropHolder *FieldPropSystem_FindProp(FieldPropSystem *system, u32 propId, const FieldPropAreaBounds *bounds) {
    u32 count;
    FieldChunkPropHolder **holders;
    FieldChunkPropHolder *holder;

    holders = FieldPropSystem_FindPropsInArea(system, bounds, propId, &count);
    holder = holders[0];
    GFL_HeapFree(holders);
    return holder;
}

FieldChunkPropHolder *FieldPropSystem_FindPropAtPos(FieldPropSystem *system, u32 propId, const VecFx32 *position) {
    FieldPropAreaBounds bounds;

    FieldPropSearchArea_Set(&bounds, position);
    return FieldPropSystem_FindProp(system, propId, &bounds);
}

u8 FieldChunkPropHolder_GetPropType(FieldPropSystem *system, FieldChunkPropHolder *holder) {
    u8 index = FieldChunkPropHolder_GetResIndex(holder);
    if (index >= 0x80 || index >= system->resInfoCount) {
        index = 0;
    }
    return FieldPropResInfo_GetTypeConv(FieldPropSystem_GetResInfo(system, index));
}

void FieldChunkPropHolder_CallAnmCmd(FieldPropSystem *system, FieldChunkPropHolder *holder, u32 animation,
                                     u32 command) {
    u8 index = FieldChunkPropHolder_GetResIndex(holder);
    if (index >= 0x80 || index >= system->resInfoCount) {
        index = 0;
    }
    FieldPropResInstance_CallAnmCmd(&system->resInstances[index], animation, command);
}

void FieldChunkPropHolder_GetPosAbs(FieldChunkPropHolder *holder, VecFx32 *position) {
    VecFx32 chunkPos;
    FieldChunk_GetWorldPos(holder->chunk, &chunkPos);
    VEC_Add(&holder->instance->pos.position, &chunkPos, position);
}

fx32 func_ov021_0218c6f4(FieldPropSystem *system, FieldChunkPropHolder *holder, u32 animation) {
    u8 index = FieldChunkPropHolder_GetResIndex(holder);

    if (index >= 0x80 || index >= system->resInfoCount) {
        index = 0;
    }
    return func_ov021_0218c47c(&system->resInstances[index], animation);
}

FieldPropHandle *FieldPropSystem_CreateHandleFromExisting(FieldPropSystem *system, FieldChunkPropHolder *prop) {
    FieldPropInstance *instance = prop->instance;
    FieldPropHandle *handle = GFL_HeapAllocate(system->heapId, sizeof(FieldPropHandle), FALSE, "field_buildmodel.c", 2025);
    VecFx32 offset;

    handle->system = system;
    handle->holder = prop;
    handle->animation = 0xffff;
    MTX_RotY33_(&handle->transform.rotation, FX_SinIdx(instance->pos.rotationY), FX_CosIdx(instance->pos.rotationY));
    FieldChunk_GetWorldPos(prop->chunk, &handle->transform.translation);
    VEC_Add(&handle->transform.translation, &instance->pos.position, &handle->transform.translation);
    func_ov021_0218dc5c(system->mapper, &offset);
    VEC_Add(&handle->transform.translation, &offset, &handle->transform.translation);
    handle->transform.scale.x = FX32_ONE;
    handle->transform.scale.y = FX32_ONE;
    handle->transform.scale.z = FX32_ONE;
    FieldPropResInstance_Init(system, &handle->instance, &system->resources[instance->resIndex]);
    FieldPropSystem_RegistHandle(system, handle);
    FieldChunkPropHolder_SetVisible(handle->holder, FALSE);
    return handle;
}



FieldPropHandle *FieldPropSystem_CreateHandleAtPos(FieldPropSystem *system, u32 propId, const VecFx32 *position) {
    FieldChunkPropHolder *holder;

    holder = FieldPropSystem_FindPropAtPos(system, propId, position);
    if (holder == NULL) {
        return NULL;
    }
    return FieldPropSystem_CreateHandleFromExisting(system, holder);
}

FieldPropHandle *FieldPropSystem_CreateHandleNew(FieldPropSystem *system, u32 propId, SRTMatrix *transform) {
    FieldPropHandle *handle;
    u32 index;

    handle = GFL_HeapAllocate(system->heapId, sizeof(FieldPropHandle), FALSE, "field_buildmodel.c", 2085);
    handle->system = system;
    handle->holder = NULL;
    handle->animation = 0xffff;
    handle->transform = *transform;
    index = FieldPropSystem_ConvResIDToIndex(system, propId);
    FieldPropResInstance_Init(system, &handle->instance, &system->resources[index]);
    FieldPropSystem_RegistHandle(system, handle);
    return handle;
}

void FieldPropHandle_Free(FieldPropHandle *handle) {
    if (handle != NULL) {
        FieldPropSystem_DeleteHandle(handle->system, handle);
        FieldPropResInstance_Free(&handle->instance);
        if (handle->holder != NULL) {
            FieldChunkPropHolder_SetVisible(handle->holder, TRUE);
        }
        GFL_HeapFree(handle);
    }
}

void FieldPropHandle_CallAnmCmd(FieldPropHandle *handle, u32 animation, u32 command) {
    if (handle != NULL) {
        handle->animation = animation;
        FieldPropResInstance_CallAnmCmd(&handle->instance, animation, command);
    }
}

void FieldPropHandle_CallAnmCmdSilent(FieldPropHandle *handle, u32 command) {
    if (handle != NULL) {
        FieldPropResInstance_CallAnmCmd(&handle->instance, handle->animation, command);
    }
}

BOOL func_ov021_0218c8b0(FieldPropHandle *handle, u32 animation) {
    if (handle == NULL) {
        return TRUE;
    }
    if (FieldPropHandle_IsAnmIdle(handle, animation) == TRUE) {
        FieldPropHandle_CallAnmCmd(handle, animation, 3);
        return TRUE;
    }
    return FALSE;
}


BOOL FieldPropHandle_IsAnmFinished(FieldPropHandle *handle) {
    if (handle == NULL) {
        return TRUE;
    }
    if (FieldPropHandle_IsCurrentAnmIdle(handle) == TRUE) {
        FieldPropHandle_CallAnmCmdSilent(handle, 3);
        return TRUE;
    }
    return FALSE;
}

BOOL FieldPropHandle_IsAnmIdle(FieldPropHandle *handle, u32 animation) {
    if (handle == NULL) {
        return FALSE;
    }
    return FieldPropResInstance_IsAnmIdle(&handle->instance, animation);
}

BOOL FieldPropHandle_IsCurrentAnmIdle(FieldPropHandle *handle) {
    if (handle == NULL) {
        return FALSE;
    }
    return FieldPropResInstance_IsAnmIdle(&handle->instance, handle->animation);
}

u16 FieldPropHandle_GetPropType(FieldPropHandle *handle) {
    if (handle == NULL) {
        return 0;
    }
    return handle->instance.resource->info->type;
}

void FieldPropHandle_Draw(FieldPropHandle *handle) {
    if (handle != NULL) {
        GFL_G3DSysDrawObj(handle->instance.actor, &handle->transform);
    }
}

BOOL FieldPropHandle_GetAnimSoundIDCore(FieldPropHandle *handle, u32 animation, u16 *soundId) {
    u32 type;
    u32 i;

    if (handle == NULL) {
        return FALSE;
    }
    type = FieldPropHandle_GetPropType(handle);
    *soundId = 0;
    if (animation >= 4) {
        return FALSE;
    }
    for (i = 0; i < 6; i++) {
        if (type == DOOR_SOUND_ID_LUT[i].propType) {
            *soundId = DOOR_SOUND_ID_LUT[i].soundIds[animation];
            return TRUE;
        }
    }
    return FALSE;
}

BOOL FieldPropHandle_GetAnimSoundID(FieldPropHandle *handle, u16 *soundId) {
    if (handle == NULL) {
        return FALSE;
    }
    return FieldPropHandle_GetAnimSoundIDCore(handle, handle->animation, soundId);
}

BOOL FieldPropHandle_IsAnimSoundFinished(FieldPropHandle *handle) {
    u16 soundId;

    if (FieldPropHandle_GetAnimSoundID(handle, &soundId) == FALSE) {
        return FALSE;
    }
    return GFL_SndPlayerIsActive(GFL_SndSeqGetPlayerIndex(soundId));
}

void FieldPropSearchArea_Set(FieldPropAreaBounds *bounds, const VecFx32 *position) {
    bounds->minZ = position->z - (3 << 16);
    bounds->maxZ = position->z + (3 << 16);
    bounds->minX = position->x - (2 << 16);
    bounds->maxX = position->x + (2 << 16);
}

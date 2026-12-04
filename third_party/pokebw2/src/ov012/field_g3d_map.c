#include "types.h"
#include "field/field_map.h"
#include "field/field_map_chunk.h"
#include "field/field_prop.h"
#include "gfl/arc.h"
#include "gfl/g3d.h"
#include "gfl/heap.h"
#include "nitro/fx.h"
#include "nitro/gx.h"
#ifdef SDK_PORT
#include "nitro/os.h"
#endif

const VecFx32 FIELD_CHUNK_TRANSLATION_IDENTITY = { 0, 0, 0 };
const VecFx32 FIELD_CHUNK_SCALE_IDENTITY = { FX32_ONE, FX32_ONE, FX32_ONE };
const MtxFx33 FIELD_CHUNK_ROTATION_IDENTITY = { { { FX32_ONE, 0, 0 }, { 0, FX32_ONE, 0 }, { 0, 0, FX32_ONE } } };

FieldChunk *FieldChunk_Create(const FieldChunkConfig *config, HeapID heapId) {
    FieldChunk *chunk = GFL_HeapAllocate(heapId, sizeof(FieldChunk), TRUE, "field_g3d_map.c", 110);
    u32 resourceSize = GFL_G3DResGetAllocSize();

    chunk->propCapacity1 = config->propCapacity1;
    chunk->propCapacity2 = config->propCapacity2;
    chunk->unkA8 = config->unkA8;
    chunk->unkAC = config->unkAC;
    if (chunk->propCapacity1 != 0) {
        chunk->propInstances =
            GFL_HeapAllocate(heapId, sizeof(FieldPropInstance) * config->propCapacity1, TRUE, "field_g3d_map.c", 119);
    }
    if (chunk->propCapacity2 != 0) {
        chunk->propInstances2 =
            GFL_HeapAllocate(heapId, sizeof(FieldPropInstance) * config->propCapacity2, TRUE, "field_g3d_map.c", 122);
    }
    FieldChunk_Reset(chunk);
    chunk->vtable = config->vtable;
    chunk->bufferSize = config->bufferSize;
    chunk->container = GFL_HeapAllocate(heapId, config->bufferSize, TRUE, "field_g3d_map.c", 134);
    if (config->streamerBufSize == 0) {
        chunk->streamerBufSize = 0x800;
    } else {
        chunk->streamerBufSize = config->streamerBufSize;
    }
    chunk->context = config->context;
    chunk->model = &chunk->modelObj;
    chunk->model->resMdl = NULL;
    chunk->arc = NULL;
    chunk->modelRsc = GFL_HeapAllocate(heapId, resourceSize, TRUE, "field_g3d_map.c", 151);
    chunk->texRsc = GFL_HeapAllocate(heapId, resourceSize, TRUE, "field_g3d_map.c", 154);
    chunk->mapTextures = NULL;
    if (config->textureVRAMSize != 0) {
        chunk->textureVRAMSize = config->textureVRAMSize;
        chunk->textureVRAM = NNS_GfdDefaultFuncAllocTexVram(config->textureVRAMSize, FALSE, 0);
        chunk->paletteVRAM = NNS_GfdDefaultFuncAllocPlttVram(0x200, FALSE, 0);
    } else {
        chunk->textureVRAMSize = 0;
        chunk->textureVRAM = 0;
        chunk->paletteVRAM = 0;
    }
    return chunk;
}

void FieldChunk_Free(FieldChunk *chunk) {
    FieldChunk_UnbindArc(chunk);
    if (chunk->textureVRAMSize != 0) {
        NNS_GfdDefaultFuncFreePlttVram(chunk->paletteVRAM);
        NNS_GfdDefaultFuncFreeTexVram(chunk->textureVRAM);
    }
    GFL_HeapFree(chunk->texRsc);
    GFL_HeapFree(chunk->modelRsc);
    GFL_HeapFree(chunk->container);
    if (chunk->propCapacity1 != 0) {
        GFL_HeapFree(chunk->propInstances);
    }
    if (chunk->propCapacity2 != 0) {
        GFL_HeapFree(chunk->propInstances2);
    }
    GFL_HeapFree(chunk);
}

#ifdef SDK_PORT
int PortMapLoad_Sync(void);
int PortMapLoad_DsCalls(unsigned total, unsigned step);
unsigned long long PortMapLoad_Clock(void);
void PortMapLoad_LogLoad(const char *game, unsigned frame, unsigned id, unsigned size, int calls, unsigned long long t0);
void PortMapLoad_LogBuffer(const char *game, unsigned size);
void PortMapLoad_LogLoad5(unsigned frame, unsigned id, unsigned size, int calls, unsigned kind, int propCalls,
                          unsigned long long t0);
void PortMapLoad_LogHeld(const char *game, unsigned frame, const char *what, unsigned id, int x, int z, int kind);
void FieldPropSystem_PortLinkHeldProps(FieldChunk *chunk);
BOOL FieldG3DMapper_PortIsRingChunk(FieldChunk *chunk);

// The block a request is loading at once (FieldChunk_LoadFullSync below), the loader calls that load has made, the one
// that set terrainLoadDone and the one that linked props: the DS's read makes the same calls, so a prop linked n calls
// after the terrain was ready is linked n calls after the DS's terrain call there (the resort's accessor: one later)
static FieldChunk *sPortSyncChunk;
static u16 sPortSyncCall, sPortTerrainCall, sPortPropCall;

// field_buildmodel.c's FieldPropSystem_LinkPropToChunk: TRUE when a prop of the block is to be drawn now and linked in
// the DS's call (BWPORT_MAPLOAD_SYNC=1); it notes the call either way (SYNC=2, the A/B's control, links it now)
BOOL FieldChunk_PortHoldsProps(FieldChunk *chunk) {
    if (FieldG3DMapper_PortIsRingChunk(chunk)) {
        return TRUE;   // a widescreen block of field_g3d_mapper.c's ring: its props are drawn, never linked
    }
    if (chunk != sPortSyncChunk) {
        return FALSE;
    }
    sPortPropCall = sPortSyncCall;
    return PortMapLoad_Sync() == 1;
}
#endif
void FieldChunk_CallLoaderUpdate(FieldChunk *chunk) {
#ifdef SDK_PORT
    // bw-port (port/src/map_load.c, BWPORT_MAPLOAD_SYNC): a block asked for is loaded in this call, by the game's own
    // map-start path (the whole file in one read, then the same setup: model, props, texture animation), so it is drawn
    // from this frame on. The DS reads it 0x800 bytes a call, two calls a frame (about 22 V-blanks for 45 KB: at
    // Run 4x the clear colour showed where its ground belonged). What the logic reads of it, the terrain (tile
    // attributes, heights: map_attr.c, the shaking grass), stays unready for the calls the DS's read would still take:
    // each call here, where the DS's loader would have run, counts one down. Its props are drawn from the load on but
    // take their holders (what FieldPropSystem_FindPropsInArea and every prop search over it walk: doors, scripts, the
    // PC, the Pokemon Center) in the call the DS's setup links them, so a search finds what it found on the DS, in the
    // DS's slot order. BWPORT_MAPLOAD_SYNC=2 (the A/B's control): loaded at once, nothing held; the counts still run,
    // for BWPORT_MAPLOAD_CHECK's "early" lines
    int sync = PortMapLoad_Sync();

    if (chunk->terrainHold != 0) {
        if (chunk->disableStreamer || --chunk->terrainHold == 0) {
            chunk->terrainHold = 0;
            chunk->loader.terrainLoadDone = chunk->terrainDone;
        }
    }
    if (chunk->propHold != 0) {
        if (chunk->disableStreamer || --chunk->propHold == 0) {
            chunk->propHold = 0;
            if (sync == 1) {
                FieldPropSystem_PortLinkHeldProps(chunk);
            }
        }
    }
    if (chunk->loader.state == FIELD_CHUNK_LOAD_START && !chunk->disableStreamer && sync
        && chunk->vtable[chunk->vtableIndex].loaderUpdate != NULL) {
        unsigned long long t0 = PortMapLoad_Clock();
        int hold;

        sPortSyncChunk = chunk;
        sPortSyncCall = sPortTerrainCall = sPortPropCall = 0;
        FieldChunk_LoadFullSync(chunk);
        sPortSyncChunk = NULL;
        hold = PortMapLoad_DsCalls(chunk->loader.totalRawLength, chunk->streamerBufSize) - 1;
        chunk->terrainDone = chunk->loader.terrainLoadDone;
        chunk->terrainHold = hold;
        chunk->propHold = 0;
        if (sPortPropCall != 0) {
            chunk->propHold = hold + (sPortTerrainCall != 0 && sPortPropCall > sPortTerrainCall
                                          ? sPortPropCall - sPortTerrainCall : 0);
        }
        if (sync == 1) {
            chunk->loader.terrainLoadDone = FALSE;
        }
        PortMapLoad_LogLoad5(OS_GetVBlankCount(), chunk->reqLoadDatID, chunk->loader.totalRawLength, hold + 1,
                             chunk->vtable[chunk->vtableIndex].magic, chunk->propHold != 0 ? chunk->propHold + 1 : 0, t0);
        PortMapLoad_LogBuffer("gen5", chunk->bufferSize);
        return;
    }
#endif
    if (chunk->loader.state != 0 && chunk->vtable[chunk->vtableIndex].loaderUpdate != NULL) {
#ifdef SDK_PORT
        if (chunk == sPortSyncChunk) {
            sPortSyncCall++;
        }
#endif
        chunk->vtable[chunk->vtableIndex].loaderUpdate(chunk, chunk->context);
#ifdef SDK_PORT
        if (chunk == sPortSyncChunk && sPortTerrainCall == 0 && chunk->loader.terrainLoadDone) {
            sPortTerrainCall = sPortSyncCall;
        }
#endif
    }
}

void FieldChunk_LoadFullSync(FieldChunk *chunk) {
    FieldChunkLoader *loader;

    chunk->disableStreamer = TRUE;
    do {
        FieldChunk_CallLoaderUpdate(chunk);
        FieldChunk_GetLoaderHandle(chunk, &loader);
    } while (loader->state != 0);
    chunk->disableStreamer = FALSE;
}

BOOL FieldChunk_Draw(FieldChunk *chunk, G3DCamera *camera) {
    BOOL drawn = FALSE;

    if (FieldChunk_RenderMap(chunk) == TRUE) {
        if (chunk->propResBank != NULL) {
            FieldChunk_RenderProps(chunk, camera);
        }
        drawn = TRUE;
    }
    return drawn;
}

void FieldChunk_BindArc(FieldChunk *chunk, u32 arcId, HeapID heapId) {
    FieldChunk_Reset(chunk);
    FieldChunk_UnbindArc(chunk);
    chunk->model->resMdl = NULL;
    chunk->arc = GFL_ArcSysCreateFileHandle(arcId, heapId);
}

void FieldChunk_UnbindArc(FieldChunk *chunk) {
    if (chunk->arc != NULL) {
        GFL_ArcToolFree(chunk->arc);
        chunk->arc = NULL;
    }
}

void FieldChunk_BindMapTextures(FieldChunk *chunk, G3DResource *textures) {
    chunk->mapTextures = textures;
}

void FieldChunk_UnbindMapTextures(FieldChunk *chunk) {
    chunk->mapTextures = NULL;
}

void FieldChunk_BindPropResInstanceBank(FieldChunk *chunk, FieldPropResBank *bank) {
    chunk->propResBank = bank;
}

void FieldChunk_UnbindPropResInstanceBank(FieldChunk *chunk) {
    chunk->propResBank = NULL;
}

void FieldPropSystem_InstantiateProp(FieldChunk *chunk, FieldPropInstance *instance, u32 propIndex) {
    chunk->propInstances[propIndex].resIndex = instance->resIndex;
    chunk->propInstances[propIndex].pos.position = instance->pos.position;
    chunk->propInstances[propIndex].pos.rotationY = instance->pos.rotationY;
}

void FieldChunk_ReleasePropInstance(FieldChunk *chunk, u32 propIndex) {
    if (propIndex != 0xffffffff && propIndex < chunk->propCapacity1) {
        chunk->propInstances[propIndex].resIndex = 0xffffffff;
        VEC_Set(&chunk->propInstances[propIndex].pos.position, 0, 0, 0);
        chunk->propInstances[propIndex].pos.rotationY = 0;
    }
}

FieldPropInstance *FieldChunk_GetPropInstance(FieldChunk *chunk, u32 propIndex) {
    FieldPropInstance *instance;

    if (propIndex >= chunk->propCapacity1) {
        return NULL;
    }
    instance = &chunk->propInstances[propIndex];
    if (instance->resIndex == 0xffffffff) {
        instance = NULL;
    }
    return instance;
}

void FieldChunk_ChangeDatID(FieldChunk *chunk, u32 datID) {
    u16 magic;
    u32 i;

    FieldChunk_DetachModelResource(chunk->model);
    FieldChunk_UnbindModel(chunk);
    FieldChunk_FreeTexRsc(chunk);
    FieldChunk_ResetProps(chunk);
    chunk->reqLoadDatID = datID;
    GFL_ArcToolReadRange(chunk->arc, datID, 0, sizeof(magic), &magic);
    i = 0;
    while (chunk->vtable[i].magic != 0xffffffff) {
        if (magic == chunk->vtable[i].magic) {
            break;
        }
        i++;
    }
    chunk->vtableIndex = i;
#ifdef SDK_PORT
    chunk->terrainHold = 0;   // the DS drops a read still running here: a hold ends, held props are never linked
    chunk->propHold = 0;
#endif
    chunk->loader.state = 1;
}

void FieldChunk_Disable(FieldChunk *chunk) {
    FieldChunk_DetachModelResource(chunk->model);
    FieldChunk_UnbindModel(chunk);
    FieldChunk_FreeTexRsc(chunk);
    FieldChunk_ResetStreamer(chunk);
    FieldChunk_Reset(chunk);
}

void FieldChunk_SetActive(FieldChunk *chunk, u16 active) {
    chunk->active = active;
}

u16 FieldChunk_IsActive(FieldChunk *chunk) {
    return chunk->active;
}

void FieldChunk_SetWorldPos(FieldChunk *chunk, const VecFx32 *position) {
    chunk->worldPos = *position;
}

void FieldChunk_GetWorldPos(FieldChunk *chunk, VecFx32 *position) {
    *position = chunk->worldPos;
}

void FieldChunk_GetLoaderHandle(FieldChunk *chunk, FieldChunkLoader **handle) {
    *handle = &chunk->loader;
}

void GetChunkRawDataContainer(FieldChunk *chunk, void **container) {
    *container = chunk->container;
}

void FieldChunk_GetDatID(FieldChunk *chunk, u32 *datID) {
    *datID = chunk->reqLoadDatID;
}

void FieldChunk_GetRawDataLength(FieldChunk *chunk, u32 *length) {
    *length = chunk->loader.totalRawLength;
}

void FieldChunk_BindModel(FieldChunk *chunk, void *model) {
    GFL_G3DResBindData(chunk->modelRsc, 1, model);
}

void FieldChunk_UnbindModel(FieldChunk *chunk) {
    GFL_G3DResBindData(chunk->modelRsc, 1, NULL);
}

G3DResource *FieldChunk_GetModelResource(FieldChunk *chunk) {
    return chunk->modelRsc;
}

void FieldChunk_FreeTexRsc(FieldChunk *chunk) {
    GFL_G3DResBindData(chunk->texRsc, 2, NULL);
}

G3DResource *FieldChunk_GetUsedTexRsc(FieldChunk *chunk) {
    return FieldChunk_GetUsedTexRscCore(chunk);
}

void FieldChunk_SetupModel(FieldChunk *chunk) {
    G3DResource *texture = FieldChunk_GetUsedTexRscCore(chunk);
    FieldChunk_LinkMdlTex(chunk->model, chunk->modelRsc, texture);
}

NNSG3dRenderObj *FieldChunk_GetModel(FieldChunk *chunk) {
    return chunk->model;
}

void FieldChunk_ResetStreamer(FieldChunk *chunk) {
    chunk->loader.nowLoadedLength = 0;
    chunk->loader.unk10 = 0;
    chunk->loader.unk18 = 0;
    chunk->loader.unk1c = 0;
    chunk->loader.terrainLoadDone = 0;
#ifdef SDK_PORT
    chunk->terrainHold = 0;
    chunk->propHold = 0;
#endif
}

void FieldChunk_BeginLoad(FieldChunk *chunk, u32 datID) {
    u8 *dest;

    if (chunk->disableStreamer) {
        FieldChunk_LoadAtOnce(chunk, datID);
        return;
    }
    dest = (u8 *)chunk->container + chunk->loader.nowLoadedLength;
    chunk->loader.totalRawLength = GFL_ArcToolGetDataLength(chunk->arc, datID);
    chunk->loader.bufferLoadedLength = 0;
    GFL_ArcToolReadRange(chunk->arc, datID, 0, chunk->streamerBufSize, dest);
    chunk->loader.nowLoadedLength += chunk->streamerBufSize;
    chunk->loader.bufferLoadedLength += chunk->streamerBufSize;
}

BOOL FieldChunk_UpdateStreamLoad(FieldChunk *chunk) {
    u8 *container = chunk->container;
    u32 nowLoaded = chunk->loader.nowLoadedLength;
    u32 bufferLoaded = chunk->loader.bufferLoadedLength;
    u32 remaining;

    if (chunk->loader.totalRawLength <= bufferLoaded) {
        return FALSE;
    }
    remaining = chunk->loader.totalRawLength - bufferLoaded;
    if (remaining > chunk->streamerBufSize) {
        GFL_ArcToolReadRaw(chunk->arc, chunk->streamerBufSize, container + nowLoaded);
        chunk->loader.nowLoadedLength += chunk->streamerBufSize;
        chunk->loader.bufferLoadedLength += chunk->streamerBufSize;
        return TRUE;
    }
    GFL_ArcToolReadRaw(chunk->arc, remaining, container + nowLoaded);
    chunk->loader.nowLoadedLength += remaining;
    return FALSE;
}

BOOL FieldChunk_RenderMap(FieldChunk *chunk) {
    BOOL drawn = FALSE;

    if (chunk->active && chunk->model->resMdl != NULL) {
        NNS_G3dGlbSetBaseTrans(&FIELD_CHUNK_TRANSLATION_IDENTITY);
        NNS_G3dGlbSetBaseRot(&FIELD_CHUNK_ROTATION_IDENTITY);
        NNS_G3dGlbSetBaseScale(&FIELD_CHUNK_SCALE_IDENTITY);
        NNS_G3dGlbFlushP();
        NNS_G3dGeIdentity();
        NNS_G3dGeLoadMtx43(&NNS_G3dGlb.cameraMtx);
        NNS_G3dGeTranslateVec(&chunk->worldPos);
        if (FieldChunk_CheckModelBBox(chunk->model->resMdl) == TRUE) {
            GFL_G3DSysDispatchDraw(chunk->model);
            drawn = TRUE;
        }
    }
    return drawn;
}

void FieldChunk_RenderProps(FieldChunk *chunk, G3DCamera *camera) {
    FieldPropResInstanceHandle *handles = chunk->propResBank->handles;
    u32 count = chunk->propResBank->count;
    s32 i;
    u32 resIndex;
    NNSG3dRenderObj *obj;
    NNSG3dResMdl *mdl;
    fx16 sin;
    fx16 cos;
    MtxFx43 mtx;

    if (count == 0 || handles == NULL) {
        return;
    }
    for (i = 0; i < chunk->propCapacity1; i++) {
        resIndex = chunk->propInstances[i].resIndex;
        if (resIndex == 0xffffffff || resIndex >= count) {
            continue;
        }
        obj = GFL_G3DMdlGetEngineModel(GFL_G3DActorGetMdl(handles[resIndex].actor));
        mdl = obj->resMdl;
        if (mdl == NULL) {
            continue;
        }
        sin = FX_SinIdx(chunk->propInstances[i].pos.rotationY);
        cos = FX_CosIdx(chunk->propInstances[i].pos.rotationY);
        NNS_G3dGeLoadMtx43(&NNS_G3dGlb.cameraMtx);
        VEC_Add(&chunk->worldPos, &chunk->propInstances[i].pos.position, (VecFx32 *)&mtx._30);
        MTX_RotY33_((MtxFx33 *)&mtx, sin, cos);
        NNS_G3dGeMultMtx43(&mtx);
        if (FieldChunk_CheckModelBBox(mdl) == TRUE) {
            GFL_G3DSysDispatchDraw(obj);
        }
    }
}

BOOL FieldChunk_IsTerrainReady(FieldChunk *chunk) {
#ifdef SDK_PORT
    // BWPORT_MAPLOAD_CHECK: a read of a block the DS is still reading ("held": unready, as there; SYNC=2 "early": ready,
    // which the DS was not; SYNC=0 "loading": the DS's own stream)
    if (chunk->terrainHold != 0 || (!chunk->loader.terrainLoadDone && chunk->loader.state != 0)) {
        PortMapLoad_LogHeld("gen5", OS_GetVBlankCount(), "ready", chunk->reqLoadDatID, -1, -1,
                            chunk->terrainHold == 0 ? 2 : chunk->loader.terrainLoadDone ? 1 : 0);
    }
#endif
    if (chunk->loader.terrainLoadDone == FALSE || chunk->vtable[chunk->vtableIndex].getTerrain == NULL) {
        return FALSE;
    }
    return TRUE;
}

void FieldChunk_GetTerrain(MapTerrainSamplerOutput *out, FieldChunk *chunk, const VecFx32 *pos, fx32 size) {
    VecFx32 local;
    fx32 y;
    void (*getTerrain)(MapTerrainSamplerOutput *, const void *, const VecFx32 *, fx32, fx32);

    out->layerCount = 0;
#ifdef SDK_PORT
    if (chunk->terrainHold != 0 || (!chunk->loader.terrainLoadDone && chunk->loader.state != 0)) {
        PortMapLoad_LogHeld("gen5", OS_GetVBlankCount(), "terrain", chunk->reqLoadDatID, pos->x >> 16, pos->z >> 16,
                            chunk->terrainHold == 0 ? 2 : chunk->loader.terrainLoadDone ? 1 : 0);
    }
#endif
    if (chunk->loader.terrainLoadDone) {
        y = chunk->worldPos.y;
        VEC_Subtract(pos, &chunk->worldPos, &local);
        getTerrain = chunk->vtable[chunk->vtableIndex].getTerrain;
        if (getTerrain != NULL) {
            getTerrain(out, chunk->container, &local, size, y);
        }
    }
}

void FieldChunk_GetTerrainBaseLayer(MapTerrainSamplerOutput *out, FieldChunk *chunk, const VecFx32 *pos, fx32 size) {
    VecFx32 local;

    VEC_Subtract(pos, &chunk->worldPos, &local);
    chunk->vtable[chunk->vtableIndex].getTerrainBaseLayer(out, chunk->container, &local, size, chunk->worldPos.y);
}

void FieldChunk_ResetProps(FieldChunk *chunk) {
    s32 i;

    for (i = 0; i < chunk->propCapacity1; i++) {
        chunk->propInstances[i].resIndex = 0xffffffff;
        VEC_Set(&chunk->propInstances[i].pos.position, 0, 0, 0);
        chunk->propInstances[i].pos.rotationY = 0;
    }
    for (i = 0; i < chunk->propCapacity2; i++) {
        chunk->propInstances2[i].resIndex = 0xffffffff;
        VEC_Set(&chunk->propInstances2[i].pos.position, 0, 0, 0);
        chunk->propInstances[i].pos.rotationY = 0;
    }
}

void FieldChunk_Reset(FieldChunk *chunk) {
    chunk->active = FALSE;
    chunk->worldPos.x = 0;
    chunk->worldPos.y = 0;
    chunk->worldPos.z = 0;
    chunk->loader.state = 0;
    chunk->reqLoadDatID = 0;
    FieldChunk_ResetProps(chunk);
}

// The first model of a model set that may be missing. The missing set and the missing entry share one NULL, so this
// isn't a NULL check around NNS_G3dGetMdlByIdx
static inline NNSG3dResMdl *FieldChunk_GetFirstMdl(const NNSG3dResMdlSet *mdlSet) {
    const u32 *ofs;

    if (mdlSet != NULL) {
        ofs = NNS_G3dGetResDataByIdx(&mdlSet->dict, 0);
        if (ofs != NULL) {
            return (NNSG3dResMdl *)((u8 *)mdlSet + *ofs);
        }
    }
    return NULL;
}

void FieldChunk_LinkMdlTex(NNSG3dRenderObj *model, G3DResource *resource, G3DResource *texture) {
    NNSG3dResFileHeader *mdlFile = GFL_G3DResGetResData(resource);
    NNSG3dResFileHeader *texFile = GFL_G3DResGetResData(texture);
    NNSG3dResTex *tex = NULL;
    NNSG3dResMdl *mdl = FieldChunk_GetFirstMdl(NNS_G3dGetMdlSet(mdlFile));

    if (texFile != NULL) {
        tex = NNS_G3dGetTex(texFile);
    }
    if (tex != NULL) {
        NNS_G3dBindMdlTex(mdl, tex);
        NNS_G3dBindMdlPltt(mdl, tex);
    }
    NNS_G3dRenderObjInit(model, mdl);
}

void FieldChunk_DetachModelResource(NNSG3dRenderObj *model) {
    model->resMdl = NULL;
}

BOOL FieldChunk_CheckModelBBox(NNSG3dResMdl *mdl) {
    BOOL result = TRUE;
    NNSG3dResMdlInfo *info = mdl != NULL ? &mdl->info : NULL;
    GXBoxTestParam box;
    VecFx32 scale;

    box.x = info->boxX;
    box.y = info->boxY;
    box.z = info->boxZ;
    box.width = info->boxW;
    box.height = info->boxH;
    box.depth = info->boxD;
    NNS_G3dGePushMtx();
    VEC_Set(&scale, info->boxPosScale, info->boxPosScale, info->boxPosScale);
    NNS_G3dGeScaleVec(&scale);
    if (FieldChunk_CheckBBox(&box) == 0) {
        result = FALSE;
    }
    NNS_G3dGePopMtx(1);
    return result;
}

s32 FieldChunk_CheckBBox(const GXBoxTestParam *box) {
    s32 in = TRUE;

    NNS_G3dGePolygonAttr(GX_LIGHTMASK_0, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 0,
                         GX_POLYGON_ATTR_MISC_FAR_CLIPPING | GX_POLYGON_ATTR_MISC_DISP_1DOT);
    NNS_G3dGeBegin(GX_BEGIN_TRIANGLES);
    NNS_G3dGeEnd();
    NNS_G3dGeBoxTest(box);
    NNS_G3dGeFlushBuffer();
    while (G3X_GetBoxTestResult(&in) != 0) {
    }
    return in;
}

G3DResource *FieldChunk_GetUsedTexRscCore(FieldChunk *chunk) {
    if (GFL_G3DResGetResData(chunk->texRsc) == NULL && chunk->mapTextures != NULL) {
        return chunk->mapTextures;
    }
    return chunk->texRsc;
}

void FieldChunk_LoadAtOnce(FieldChunk *chunk, u32 datID) {
    void *container = chunk->container;
    u32 length = GFL_ArcToolGetDataLength(chunk->arc, datID);

    GFL_ArcToolRead(chunk->arc, datID, container);
    chunk->loader.totalRawLength = length;
    chunk->loader.nowLoadedLength = length;
    chunk->loader.bufferLoadedLength = length;
}

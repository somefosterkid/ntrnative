#include "easy3d.h"

#include <nitro.h>
#include <nnsys.h>
#include <string.h>

#include "constants/graphics.h"

#include "g3d_pipeline.h"
#include "gx_layers.h"
#include "system.h"

void Easy3D_SetupEngine(void);

void Easy3D_LoadModelFromPath(const u8 heapID, const char *path, NNSG3dResMdl **outModel, NNSG3dResFileHeader **outResource);

void Easy3D_LoadModelFromResource(NNSG3dResMdl **outModel, NNSG3dResFileHeader **resource);

void Easy3D_InitRenderObjFromPath(const u8 heapID, const char *path, NNSG3dRenderObj *obj, NNSG3dResMdl **outModel, NNSG3dResFileHeader **outResource);

void Easy3D_InitRenderObjFromResource(NNSG3dRenderObj *renderObj, NNSG3dResMdl **model, NNSG3dResFileHeader **resource);

BOOL Easy3D_IsTextureUploadedToVRAM(NNSG3dResTex *texture);

void Easy3D_DrawRenderObj(NNSG3dRenderObj *renderObj, const VecFx32 *pos, const MtxFx33 *rot, const VecFx32 *scale);

void Easy3D_DrawRenderObjSimple(NNSG3dRenderObj *renderObj, const VecFx32 *pos, const MtxFx33 *rot, const VecFx32 *scale);

extern G3DPipelineBuffers *sPipelineBuffers;

void Easy3D_Init(const u8 heapID);

void Easy3D_SetupEngine(void);

void Easy3D_Shutdown(void);

BOOL Easy3D_BindTextureToResource(void *resource, NNSG3dResTex *texture);

BOOL Easy3D_UploadTextureToVRAM(NNSG3dResTex *texture);


void Easy3D_LoadModelFromResource(NNSG3dResMdl **outModel, NNSG3dResFileHeader **resource)
{
    NNSG3dResTex *texture = NNS_G3dGetTex(*resource);

    if (texture != NULL && Easy3D_IsTextureUploadedToVRAM(texture) == FALSE) {
        DC_FlushRange(*resource, (*resource)->fileSize);
        NNS_G3dResDefaultSetup(*resource);
    }

    // D/P's NitroSystem NNS_G3dGetMdlByIdx does not check the model set / dictionary for NULL
    NNSG3dResMdlSet *modelSet = NNS_G3dGetMdlSet(*resource);
    const NNSG3dResDictEntryHeader *entries = (const NNSG3dResDictEntryHeader *)((u8 *)&modelSet->dict + modelSet->dict.ofsEntry);

    *outModel = (NNSG3dResMdl *)((u8 *)modelSet + *(const u32 *)&entries->data[0]);
}

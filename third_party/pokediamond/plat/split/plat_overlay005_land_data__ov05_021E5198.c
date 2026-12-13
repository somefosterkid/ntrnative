/*TU*/
#include <nitro.h>
#include <nnsys.h>

#include "easy3d.h"
#include "easy3d_object.h"

void ov05_021E5198(void *unused, NNSG3dRenderObj *renderObj, NNSG3dResMdl **outModel, Easy3DModel *model)
{
    NNSG3dResTex *texture = NNS_G3dGetTex(model->data);

    if (texture != NULL && Easy3D_IsTextureUploadedToVRAM(texture) == FALSE) {
        DC_FlushRange(model->data, ((NNSG3dResFileHeader *)model->data)->fileSize);
        GF_ASSERT(NNS_G3dResDefaultSetup(model->data));
    }

    NNSG3dResMdlSet *modelSet = NNS_G3dGetMdlSet(model->data);
    const NNSG3dResDictEntryHeader *entries = (const NNSG3dResDictEntryHeader *)((u8 *)&modelSet->dict + modelSet->dict.ofsEntry);

    *outModel = (NNSG3dResMdl *)((u8 *)modelSet + *(const u32 *)&entries->data[0]);
    GF_ASSERT(outModel);
    NNS_G3dRenderObjInit(renderObj, *outModel);
}

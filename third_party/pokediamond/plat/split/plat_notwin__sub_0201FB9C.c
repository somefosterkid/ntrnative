/* RetrieveBillboardResources: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/binres/res_struct_accessor.h"

void *BillboardResources_GetValue(const BillboardResources *resources, int value);

NNSG3dResMdlSet *RetrieveBillboardResources(const BillboardResources *resources, NNSG3dResMdl **outModel, NNSG3dResTex **outTexture)
{
    void *modelRes = BillboardResources_GetValue(resources, 0);
    NNSG3dResMdlSet *outModelSet = NNS_G3dGetMdlSet(modelRes);
    NNSG3dResDictEntryHeader *hdr = (NNSG3dResDictEntryHeader *)((u8 *)&outModelSet->dict + outModelSet->dict.ofsEntry);

    *outModel = (NNSG3dResMdl *)((u8 *)outModelSet + *(u32 *)hdr->data);

    if (outTexture) {
        *outTexture = NNS_G3dGetTex(modelRes);
    }

    return outModelSet;
}

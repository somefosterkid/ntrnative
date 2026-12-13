/* UpdateMaterialTextureAddresses: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "nnsys/g3d/binres/res_struct.h"

void UpdateMaterialTextureAddresses(NNSG3dResMat *material, const NNSG3dResDictTexToMatIdxData *texToMatDict, u32 textureAddress)
{
    u8 *texMaterials = (u8 *)material + texToMatDict->offset;
    int i;

    for (i = 0; i < texToMatDict->numIdx; i++) {
        const NNSG3dResDictEntryHeader *entries = (const NNSG3dResDictEntryHeader *)((u8 *)&material->dict + material->dict.ofsEntry);
        const NNSG3dResDictMatData *matEntry = (const NNSG3dResDictMatData *)(entries->data + entries->sizeUnit * texMaterials[i]);
        NNSG3dResMatData *materialData = (NNSG3dResMatData *)((u8 *)material + matEntry->offset);
        GF_ASSERT((materialData->texImageParam & NNS_G3D_TEXIMAGE_PARAM_TEX_ADDR_MASK) + textureAddress <= NNS_G3D_TEXIMAGE_PARAM_TEX_ADDR_MASK);
        materialData->texImageParam += textureAddress;
    }
}

/* UpdateModelTextureAddresses: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nnsys/g3d/binres/res_struct.h"

void UpdateMaterialTextureAddresses(NNSG3dResMat *material, const NNSG3dResDictTexToMatIdxData *texToMatDict, u32 textureAddress);

void UpdateModelTextureAddresses(NNSG3dResMdl *model, const NNSG3dResTex *texture, u8 textureIdx)
{
    NNSG3dResMat *material = (NNSG3dResMat *)((u8 *)model + model->ofsMat);
    const NNSG3dResDict *textureDict = (const NNSG3dResDict *)((u8 *)material + material->ofsDictTexToMatList);
    const NNSG3dResDictEntryHeader *texEntries = (const NNSG3dResDictEntryHeader *)((const u8 *)&texture->dict + texture->dict.ofsEntry);
    const NNSG3dResDictTexData *textureData = (const NNSG3dResDictTexData *)(texEntries->data + texEntries->sizeUnit * textureIdx);
    u32 textureAddress = textureData->texImageParam & NNS_G3D_TEXIMAGE_PARAM_TEX_ADDR_MASK;
    int i;

    for (i = 0; i < textureDict->numEntry; ++i) {
        const NNSG3dResDictEntryHeader *entries = (const NNSG3dResDictEntryHeader *)((const u8 *)textureDict + textureDict->ofsEntry);
        const NNSG3dResDictTexToMatIdxData *texToMatDict = (const NNSG3dResDictTexToMatIdxData *)(entries->data + entries->sizeUnit * i);

        if (texToMatDict->flag & 1) {
            UpdateMaterialTextureAddresses(material, texToMatDict, textureAddress);
        }
    }
}

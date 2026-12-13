/* UpdateModelPlttAddresses: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nnsys/g3d/binres/res_struct.h"

void UpdateMaterialPlttAddresses(NNSG3dResMat *material, const NNSG3dResDictPlttToMatIdxData *plttToMatDict, u32 plttAddress);

void UpdateModelPlttAddresses(NNSG3dResMdl *model, const NNSG3dResTex *texture, u8 plttIdx)
{
    NNSG3dResMat *material = (NNSG3dResMat *)((u8 *)model + model->ofsMat);
    const NNSG3dResDict *plttDict = (const NNSG3dResDict *)((u8 *)material + material->ofsDictPlttToMatList);
    const NNSG3dResDict *texPlttDict = (const NNSG3dResDict *)((const u8 *)texture + texture->plttInfo.ofsDict);
    const NNSG3dResDictEntryHeader *plttEntries = (const NNSG3dResDictEntryHeader *)((const u8 *)texPlttDict + texPlttDict->ofsEntry);
    const NNSG3dResDictPlttData *plttData = (const NNSG3dResDictPlttData *)(plttEntries->data + plttEntries->sizeUnit * plttIdx);
    u32 plttAddress = plttData->offset;
    u32 i;

    if (!(plttData->flag & 1)) {
        plttAddress >>= 1;
    }

    for (i = 0; i < plttDict->numEntry; ++i) {
        const NNSG3dResDictEntryHeader *entries = (const NNSG3dResDictEntryHeader *)((const u8 *)plttDict + plttDict->ofsEntry);
        const NNSG3dResDictPlttToMatIdxData *plttToMatDict = (const NNSG3dResDictPlttToMatIdxData *)(entries->data + entries->sizeUnit * i);

        if (plttToMatDict->flag & 1) {
            UpdateMaterialPlttAddresses(material, plttToMatDict, plttAddress);
        }
    }
}

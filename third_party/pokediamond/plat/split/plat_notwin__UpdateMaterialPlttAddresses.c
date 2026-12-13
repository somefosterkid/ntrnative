/* UpdateMaterialPlttAddresses: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "nitro/hw/ARM9/ioreg_G3.h"
#include "nnsys/g3d/binres/res_struct.h"

void UpdateMaterialPlttAddresses(NNSG3dResMat *material, const NNSG3dResDictPlttToMatIdxData *plttToMatDict, u32 plttAddress)
{
    u8 *plttMaterials = (u8 *)material + plttToMatDict->offset;
    u32 i;

    for (i = 0; i < plttToMatDict->numIdx; i++) {
        const NNSG3dResDictEntryHeader *entries = (const NNSG3dResDictEntryHeader *)((u8 *)&material->dict + material->dict.ofsEntry);
        const NNSG3dResDictMatData *matEntry = (const NNSG3dResDictMatData *)(entries->data + entries->sizeUnit * plttMaterials[i]);
        NNSG3dResMatData *materialData = (NNSG3dResMatData *)((u8 *)material + matEntry->offset);
        GF_ASSERT(((materialData->texPlttBase & REG_G3_TEXPLTT_BASE_PLTT_BASE_MASK) + plttAddress) <= REG_G3_TEXPLTT_BASE_PLTT_BASE_MASK);
        materialData->texPlttBase += plttAddress;
    }
}

/* sub_0201C540: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nnsys/g3d/binres/res_struct.h"

void *sub_0201C540(NNSG3dResTex *texture, const u8 index)
{
    NNSG3dResDict *dict = (NNSG3dResDict *)((u8 *)texture + texture->plttInfo.ofsDict);
    NNSG3dResDictEntryHeader *hdr = (NNSG3dResDictEntryHeader *)((u8 *)dict + dict->ofsEntry);
    const NNSG3dResDictPlttData *plttData = (const NNSG3dResDictPlttData *)((u8 *)hdr->data + hdr->sizeUnit * index);

    if (plttData == NULL) {
        return NULL;
    }

    return (void *)((u8 *)texture + texture->plttInfo.ofsPlttData + (plttData->offset << 3));
}

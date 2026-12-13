/* sub_0201B1A8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d.h"
#include "inlines.h"
#include "nitro/os/ARM9/cache.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/binres/res_struct_accessor.h"
#include "nnsys/g3d/util.h"
#include "system.h"

void sub_0201B1A8(const u8 heapID, const char *path, NNSG3dResMdl **outModel, NNSG3dResFileHeader **outResource)
{
    *outResource = ReadFileToHeap(heapID, path);

    NNSG3dResTex *texture = NNS_G3dGetTex(*outResource);

    if (texture != NULL && Easy3D_IsTextureUploadedToVRAM(texture) == FALSE) {
        DC_FlushRange(*outResource, (*outResource)->fileSize);
        NNS_G3dResDefaultSetup(*outResource);
    }

    NNSG3dResMdlSet *mdlSet = NNS_G3dGetMdlSet(*outResource);
    NNSG3dResDictEntryHeader *hdr = (NNSG3dResDictEntryHeader *)((u8 *)&mdlSet->dict + mdlSet->dict.ofsEntry);

    *outModel = (NNSG3dResMdl *)((u8 *)mdlSet + *(u32 *)hdr->data);
}

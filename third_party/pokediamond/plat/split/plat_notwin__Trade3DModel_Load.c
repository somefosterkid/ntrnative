/* Trade3DModel_Load: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum trade_sequence + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "cutscenes/trade_sequence/3d_scene.h"
#include "easy3d.h"
#include "graphics.h"
#include "narc.h"
#include "nitro/os/ARM9/cache.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/binres/res_struct_accessor.h"
#include "nnsys/g3d/kernel.h"

Trade3DModel *Trade3DModel_Load(Trade3DScene *tradeScene, int modelIndex, enum NarcID narcID, u32 memberIndex, fx32 x, fx32 y, fx32 z, BOOL enabled)
{
    Trade3DModel *tradeModel = &tradeScene->models[modelIndex];
    NNSG3dResDictEntryHeader *hdr;
    NNSG3dResDictMdlSetData *mdlData;

    tradeModel->modelData = LoadMemberFromNARC(narcID, memberIndex, 0, 58, 1);
    DC_FlushRange(tradeModel->modelData, NARC_GetMemberSizeByIndexPair(narcID, memberIndex));

    if (tradeModel->modelData) {
        tradeModel->modelSet = NNS_G3dGetMdlSet(tradeModel->modelData);
        hdr = (NNSG3dResDictEntryHeader *)((u8 *)&tradeModel->modelSet->dict + tradeModel->modelSet->dict.ofsEntry);
        mdlData = (NNSG3dResDictMdlSetData *)&hdr->data[0];
        tradeModel->model = (NNSG3dResMdl *)((u8 *)tradeModel->modelSet + mdlData->offset);
        tradeModel->texture = NNS_G3dGetTex(tradeModel->modelData);

        Easy3D_UploadTextureToVRAM(tradeModel->texture);
        Easy3D_BindTextureToResource(tradeModel->modelData, tradeModel->texture);

        NNS_G3dRenderObjInit(&tradeModel->renderObj, tradeModel->model);

        tradeModel->position.x = x;
        tradeModel->position.y = y;
        tradeModel->position.z = z;
        tradeModel->alpha = 31;
        tradeModel->enabled = enabled;
    }

    return tradeModel;
}

#include "global.h"

#include "constants/heap.h"

#include "filesystem.h"
#include "filesystem_files_def.h"
#include "gf_3d_loader.h"
#include "gf_gfx_loader.h"
#include "heap.h"
#include "unk_02023694.h"
#include "billboard.h"
#include "overlay_45_unk_struct_ov66_02234548.h"

void ov45_0222D740(NNSG3dResFileHeader *);

void ov45_022309E8(UnkStruct_ov66_02234958 *, NARC *, u32, enum HeapID);

void ov45_02230AB4(UnkStruct_ov66_02234798 *);

BillboardList *sub_020237EC(const BillboardListParams *params);

extern const u16 ov45_02254C38[2];

extern const UnkStruct_ov66_02258B38 ov45_02254C48[20];

UnkStruct_ov66_02234548 *ov45_02230498(s32 param_1, s32 param_2, enum HeapID param_3, enum HeapID param_4);

UnkStruct_ov66_02234548 *ov45_02230498(s32 param_1, s32 param_2, enum HeapID param_3, enum HeapID param_4) {
    UnkStruct_ov66_02234548 *p;
    NARC *narc;
    NARC *narc_00;
    NNSG3dResFileHeader *header;
    NNSG3dResMdl *pMdl;
    GF_3DGfxRawResObj *obj;
    void *pvVar2;
    BillboardListParams params;
    u32 uVar11;
    s32 iVar12;
    u32 shouldCopyWithoutTex;
    u32 uStack_30;

    p = Heap_Alloc(param_3, sizeof(UnkStruct_ov66_02234548));
    memset(p, 0, sizeof(UnkStruct_ov66_02234548));
    p->unk_10 = Heap_Alloc(param_3, param_1 * sizeof(UnkStruct_ov66_02234798));
    uVar11 = 0;
    p->unk_14 = param_1;
    for (; uVar11 < p->unk_14; uVar11++) {
        ov45_02230AB4(&p->unk_10[uVar11]);
    }
    p->unk_00 = GF2dGfxRawResMan_Create(1, param_3);
    p->unk_04 = GF2dGfxRawResMan_Create(2, param_3);
    p->unk_08 = GF3dGfxRawResMan_Create(0x14, param_3);
    BillboardLists_Create(1, param_3);
    params.maxElements = param_1;
    params.heapID = param_3;
    p->unk_0C = sub_020237EC(&params);
    narc = NARC_New(NARC_data_mmodel_mmodel, param_3);
    narc_00 = NARC_New(NARC_a_2_0_7, param_3);
    header = GfGfxLoader_LoadFromOpenNarc(narc_00, 0x7f, 0, param_4, 0);
    GF2dGfxRawResMan_AllocObj(p->unk_00, header, 0x7f);
    ov45_0222D740(header);
    pMdl = NNS_G3dGetMdlByIdx(NNS_G3dGetMdlSet(header), 0);
    p->unk_2C = NNS_G3dMdlGetMdlLightEnableFlag(pMdl, 0);

    for (iVar12 = 0; iVar12 < 2; iVar12++) {
        pvVar2 = GfGfxLoader_LoadFromOpenNarc(narc, ov45_02254C38[iVar12], 0, param_4, 0);
        GF2dGfxRawResMan_AllocObj(p->unk_04, pvVar2, ov45_02254C38[iVar12]);
    }
    uStack_30 = (u32)(param_2 == 0);
    for (uVar11 = 0; (s32)uVar11 < 0x14; uVar11++) {
        if (uStack_30 != uVar11) {
            shouldCopyWithoutTex = ov45_02254C48[uVar11].unk_02_15 == 0;
            pvVar2 = GfGfxLoader_LoadFromOpenNarc(narc, ov45_02254C48[uVar11].unk_02_0, 0, param_4, 0);
            obj = GF3dGfxRawResMan_AllocObj(p->unk_08, pvVar2, ov45_02254C48[uVar11].unk_02_0, shouldCopyWithoutTex, param_4);
            if (shouldCopyWithoutTex == 1) {
                GF3dGfxRawResObj_AllocVramAndGetKeys(obj);
                GF3dGfxRawResObj_LoadTex(obj);
                GF3dGfxRawResObj_FreeVramAndSecondaryHeader(obj);
            }
        }
    }
    ov45_022309E8(&p->unk_18, narc_00, 0x80, param_4);
    NARC_Delete(narc);
    NARC_Delete(narc_00);
    return p;
}

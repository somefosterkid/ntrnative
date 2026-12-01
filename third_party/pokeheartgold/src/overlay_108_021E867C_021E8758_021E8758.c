#include "global.h"

#include "constants/heap.h"

#include "struct_defs/resdat_narc_structs.h"

#include "error_handling.h"
#include "filesystem_files_def.h"
#include "sprite_transfer.h"
#include "unk_0200A090.h"
#include "overlay_108_ov108sprite_manager.h"

#if !defined(SDK_PORT) && !defined(NONMATCHING)
typedef struct UnkStruct_ov108_021E8758_pvVar5 {
    u8 unk_0[0x4];
    u8 unk_4;
    u8 unk_5[0x147];
    GF_2DGfxResMan *unk_14C;
    u8 unk_150[0xC];
    u32 *unk_15C;
} UnkStruct_ov108_021E8758_pvVar5;
#endif

s32 ov108_021E8758(Ov108SpriteManager *param_1);

s32 ov108_021E8758(Ov108SpriteManager *param_1) {
    SpriteResource *pSVar1;
    BOOL BVar2;
    s32 iVar3;
    s32 iVar6;
    GF_2DGfxResObjList *list;
#if !defined(SDK_PORT) && !defined(NONMATCHING)
    UnkStruct_ov108_021E8758_pvVar5 *pvVar5;
    u32 *puVar7;
#endif

    list = param_1->resList[0];
    iVar6 = 0;
    do {
        pSVar1 = AddCharResObjFromNarc(param_1->resMan[0], NARC_a_1_6_6, iVar6 + 0x12, 0, iVar6 + 0xe000, param_1->vramType, param_1->heapID);
        list->obj[iVar6] = pSVar1;
        if (list->obj[iVar6] == NULL) {
            GF_AssertFail();
        }
        switch (param_1->transferType) {
        case 0:
            SpriteTransfer_CreateCharTransferTask_AllocAtEnd(list->obj[iVar6]);
            break;
        case 1:
            SpriteTransfer_CreateCharTransferTask_UpdateMappingTypeFromHW_AllocAtEnd(list->obj[iVar6]);
            break;
        case 2:
        default:
            SpriteTransfer_CreateCharTransferTask_UpdateMappingTypeFromHW(list->obj[iVar6]);
            break;
        }
        iVar6 = iVar6 + 1;
    } while (iVar6 < 0xc);
#if defined(SDK_PORT) || defined(NONMATCHING)
    iVar3 = 0;
    do {
        list = param_1->resList[2 + iVar3];
        pSVar1 = AddCellOrAnimResObjFromNarc(param_1->resMan[2 + iVar3], NARC_a_1_6_6, iVar3 + 0x10, 0, 0xe000, (GfGfxResType)(iVar3 + GF_GFX_RES_TYPE_CELL), param_1->heapID);
        list->obj[0] = pSVar1;
        if (list->obj[0] == NULL) {
            GF_AssertFail();
        }
        iVar3 = iVar3 + 1;
    } while (iVar3 < 2);
#else
    // DS form: the register allocation needs the walker over the manager (resMan[2 + i] / resList[2 + i] at +0x14C / +0x15C).
    iVar3 = 0;
    pvVar5 = (UnkStruct_ov108_021E8758_pvVar5 *)param_1;
    do {
        puVar7 = pvVar5->unk_15C;
        pSVar1 = AddCellOrAnimResObjFromNarc(pvVar5->unk_14C, NARC_a_1_6_6, iVar3 + 0x10, 0, 0xe000, (GfGfxResType)(iVar3 + GF_GFX_RES_TYPE_CELL), param_1->heapID);
        *(SpriteResource **)*puVar7 = pSVar1;
        if (*(s32 *)*puVar7 == 0) {
            GF_AssertFail();
        }
        iVar3 = iVar3 + 1;
        pvVar5 = (void *)((u8 *)&pvVar5->unk_4);
    } while (iVar3 < 2);
#endif
    list = param_1->resList[1];
    pSVar1 = AddPlttResObjFromNarc(param_1->resMan[1], NARC_a_1_6_6, 0xf, 0, 0xe000, param_1->vramType, 4, param_1->heapID);
    list->obj[0] = pSVar1;
    if (list->obj[0] == NULL) {
        GF_AssertFail();
    }
    BVar2 = SpriteTransfer_CreatePlttTransferTask(list->obj[0]);
    return BVar2;
}

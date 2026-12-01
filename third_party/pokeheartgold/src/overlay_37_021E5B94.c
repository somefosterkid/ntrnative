#include "global.h"

#include "constants/heap.h"

#include "heap.h"
#include "message_format.h"
#include "msgdata.h"
#include "obj_char_transfer.h"
#include "obj_pltt_transfer.h"
#include "overlay_manager.h"
#include "sprite.h"
#include "sprite_transfer.h"
#include "system.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "unk_0200B150.h"
#include "unk_020210A0.h"
#include "unk_02032844.h"
#include "unk_02034B0C.h"
#include "unk_02037C94.h"
#include "unk_0205A44C.h"
#include "unk_02095EAC.h"
#include "unk_0205C22C.h"
#include "bg_window.h"
#include "vram_transfer_manager.h"

BOOL ov37_021E5B94(OverlayManager *man, s32 *state);

void ov37_021E5F20(UnkStruct_02095EAC *);
void ov37_021E5F5C(BgConfig *);
void ov37_021E6540(UnkStruct_02095EAC *);
void sub_0205AD24(UnkStruct_0205C22C *);
void ov37_021E5CC8(void *param0);

BOOL ov37_021E5B94(OverlayManager *man, s32 *state) {
    u16 uVar1;
    UnkStruct_02095EAC *puVar2;
    UnkStruct_0203DDFC *puVar3;
    s32 iVar4;

    puVar2 = OverlayManager_GetData(man);
    puVar3 = OverlayManager_GetArgs(man);
    switch (*state) {
    case 0:
        Main_SetVBlankIntrCB((GFIntrCB)0x0, (void *)0x0);
        SpriteTransfer_DeleteCharTransferTask(puVar2->unk_1D4[0][0]);
        SpriteTransfer_DeleteCharTransferTask(puVar2->unk_1D4[1][0]);
        SpriteTransfer_DeletePlttTransferTask(puVar2->unk_1D4[0][1]);
        SpriteTransfer_DeletePlttTransferTask(puVar2->unk_1D4[1][1]);
        iVar4 = 0;
        do {
            Destroy2DGfxResObjMan(puVar2->unk_1C4[iVar4]);
            iVar4 = iVar4 + 1;
        } while (iVar4 < 4);
        SpriteList_Delete(puVar2->unk_34);
        OamManager_Free();
        ObjCharTransfer_Destroy();
        ObjPlttTransfer_Destroy();
        ov37_021E6540(puVar2);
        ov37_021E5F5C(puVar2->unk_00);
        DisableTouchPad();
        DestroyMsgData(puVar2->unk_10);
        MessageFormat_Delete(puVar2->unk_0C);
        *state = *state + 1;
        break;
    case 1:
        sub_02038C1C(1);
        sub_02037FF0();
        sub_0205AD24(puVar3->unk_00);
        reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
        sub_0205A904(0);
        sub_020356EC(0);
        *state = *state + 1;
        break;
    case 2:
        if (puVar2->unk_9464 != 0) {
            uVar1 = sub_02033250();
            if (uVar1 == 1) {
                *state = *state + 1;
            }
        } else {
            *state = *state + 1;
        }
        break;
    case 3:
        sub_02038C1C(2);
        ov37_021E5F20(puVar2);
        Heap_Free((void *)puVar2->unk_08);
        OverlayManager_FreeData(man);
        Main_SetVBlankIntrCB((GFIntrCB)0x0, (void *)0x0);
        Heap_Destroy(HEAP_ID_39);
        sub_02038C1C(2);
        return 1;
    }
    return 0;
}

void ov37_021E5CC8(void *param0) {
    GF_RunVramTransferTasks();
    OamManager_ApplyAndResetBuffers();
    DoScheduledBgGpuUpdates((BgConfig *)param0);

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}

#include "global.h"

#include "camera.h"
#include "overlay_105_unk_struct_ov105_021e5900.h"

extern u8 ov105_021E5DCC;

extern u8 ov105_021E5DCE;

extern u8 ov105_021E5DF0;

extern u8 ov105_021E5E2C;

extern u8 ov105_021E5E38;

extern u8 ov105_021E5E3A;

void ov105_021E5BCC(UnkStruct_ov105_021E5900 *param_1);

void ov105_021E5BCC(UnkStruct_ov105_021E5900 *param_1) {
    s32 iVar1;
    s32 iVar2;
    u32 uVar3;

    VecFx32 zero = { 0, 0, 0 };
    VecFx32 *target;

    target = &param_1->target;
    *target = zero;
    uVar3 = (u32)param_1->unk9f;
    iVar2 = uVar3 * 0x14;
    iVar1 = (u32)param_1->unk9c * 0x14;
    Camera_Init_FromTargetDistanceAndAngle(&param_1->target, *(fx32 *)(&ov105_021E5E2C + iVar1 + iVar2), (CameraAngle *)(&ov105_021E5E2C + iVar1 + iVar2 + 4), *(u16 *)(&ov105_021E5E3A + iVar1 + iVar2), (&ov105_021E5E38)[iVar1 + iVar2], 1, param_1->camera);
    Camera_OffsetLookAtPosAndTarget((VecFx32 *)(&ov105_021E5DF0 + (u32)param_1->unk9c * 0xc + uVar3 * 0xc),
        param_1->camera);
    Camera_SetPerspectiveClippingPlane((u32) * (u16 *)(&ov105_021E5DCC + (u32)param_1->unk9c * 4 + uVar3 * 4) << 0xc, (u32) * (u16 *)(&ov105_021E5DCE + (u32)param_1->unk9c * 4 + uVar3 * 4) << 0xc, param_1->camera);
    Camera_SetStaticPtr(param_1->camera);
    return;
}

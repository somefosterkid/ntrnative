#include "names/plat_overlay022_ov22_02259C58__ov17_021DC1A0.h"
#include "overlay022/ov22_02259C58.h"

#include <nitro.h>
#include <string.h>

#include "constants/narc.h"

#include "struct_decls/struct_02012744_decl.h"
#include "struct_defs/struct_020127E8.h"

#include "overlay022/funcptr_ov22_02259D78.h"
#include "overlay022/ov22_02255094.h"
#include "overlay022/struct_ov22_02259C58.h"
#include "overlay022/struct_ov22_02259C58_1.h"
#include "overlay022/struct_ov22_02259C9C.h"
#include "overlay022/struct_ov22_02259D2C.h"
#include "overlay022/struct_ov22_0225A0E4.h"
#include "overlay022/struct_ov22_0225A154.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "error_handling.h"
#include "font.h"
#include "message.h"
#include "pltt_transfer.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "text.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"
#include "unk_02012744.h"

void ov22_02259D94(UnkStruct_ov22_02259C58 *param0, void *param1);
void ov22_0225A0E4(UnkStruct_ov22_02259C58 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, int param3, int param4, int param5, int param6);
void ov22_0225A154(UnkStruct_ov22_0225A154 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, const UnkStruct_02012744 *param3, const Window *param4, int param5, int param6, int param7, int param8);
void ov22_0225A200(TouchScreenHitTable *hitTable, int param1, int param2, int param3, int param4, int param5);
void ov22_0225A218(UnkStruct_ov22_0225A0E4 *param0);
void ov22_0225A2A8(UnkStruct_ov22_0225A0E4 *param0);
Window *ov22_0225A348(UnkStruct_ov22_0225A0E4 *param0, enum NarcID narcID, u32 param2, u32 param3, int param4, int param5);
void ov22_0225A3D0(Window *param0);
void ov22_0225A2D0(UnkStruct_ov22_02259C58 *param0, int param1);
void ov22_0225A338(UnkStruct_ov22_02259C58 *param0, int param1, int param2, int param3);
void ov22_0225A2F4(UnkStruct_ov22_0225A154 *param0, int param1);
void ov22_0225A3DC(UnkStruct_ov22_02259C58 *param0, int param1, int param2);
void ov22_0225A418(UnkStruct_ov22_0225A154 *param0, int param1, int param2);
void ov22_0225A02C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov22_02259C58(UnkStruct_ov22_02259C58 *param0, UnkStruct_ov22_02259C58_1 *param1);

void ov22_02259C9C(UnkStruct_ov22_0225A154 *param0, UnkStruct_ov22_02259C9C *param1);

void ov22_02259CE8(UnkStruct_ov22_02259C58 *param0);

void ov22_02259D00(UnkStruct_ov22_0225A154 *param0);

void ov22_02259D1C(UnkStruct_ov22_02259C58 *param0, int param1);

void ov22_02259D2C(UnkStruct_ov22_02259D2C *param0, int param1, int param2);

void ov22_02259D78(UnkStruct_ov22_02259C58 *param0, UnkFuncPtr_ov22_02259D78 param1, void *param2, int param3);

void ov22_02259D94(UnkStruct_ov22_02259C58 *param0, void *param1);

void ov22_02259D98(UnkStruct_ov22_02259C58 *param0);

void ov22_02259DA4(UnkStruct_ov22_02259C58 *param0);

void ov22_02259DB0(UnkStruct_ov22_02259C58 *param0);

void ov22_02259DBC(UnkStruct_ov22_02259D2C *param0, UnkStruct_ov22_0225A0E4 *param1);

void ov22_02259F24(UnkStruct_ov22_02259D2C *param0, UnkStruct_ov22_0225A0E4 *param1);

void ov22_02259F88(UnkStruct_ov22_02259D2C *param0);

void ov22_02259FA0(UnkStruct_ov22_02259D2C *param0);

void ov22_02259FC4(UnkStruct_ov22_02259D2C *param0, int param1, int param2);

void ov22_02259FF4(UnkStruct_ov22_02259D2C *param0, int param1, UnkFuncPtr_ov22_02259D78 param2, void *param3, int param4);

void ov22_0225A02C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov22_0225A0E4(UnkStruct_ov22_02259C58 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, int param3, int param4, int param5, int param6);

void ov22_0225A154(UnkStruct_ov22_0225A154 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, const UnkStruct_02012744 *param3, const Window *param4, int param5, int param6, int param7, int param8);

void ov22_0225A200(TouchScreenHitTable *hitTable, int param1, int param2, int param3, int param4, int param5);

void ov22_0225A218(UnkStruct_ov22_0225A0E4 *param0);

void ov22_0225A2A8(UnkStruct_ov22_0225A0E4 *param0);

void ov22_0225A2D0(UnkStruct_ov22_02259C58 *param0, int param1);

void ov22_0225A2F4(UnkStruct_ov22_0225A154 *param0, int param1);

void ov22_0225A338(UnkStruct_ov22_02259C58 *param0, int param1, int param2, int param3);

Window *ov22_0225A348(UnkStruct_ov22_0225A0E4 *param0, enum NarcID narcID, u32 bankID, u32 param3, int param4, int param5);

void ov22_0225A3D0(Window *param0);

void ov22_0225A3DC(UnkStruct_ov22_02259C58 *param0, int param1, int param2);

void ov22_0225A418(UnkStruct_ov22_0225A154 *param0, int param1, int param2);

/* D/P ov17_021DC698 = Platinum ov22_0225A154 (ov22_02259C58.c), D/P differences: v0.unk_1C = 0;=>v0.unk_1C = 16; */
void ov17_021DC698(UnkStruct_ov22_0225A154 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, const UnkStruct_02012744 *param3, const Window *param4, int param5, int param6, int param7, int param8)
{
    UnkStruct_ov22_02259C9C v0;
    SpriteResourcesHeader v1;
    AffineSpriteListTemplate v2;
    SpriteResource *v3;

    SpriteResourcesHeader_Init(&v1, param1, 0, param1, param1, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0, param2->unk_48[0], param2->unk_48[1], param2->unk_48[2], param2->unk_48[3], NULL, NULL);

    v2.list = param2->unk_44;
    v2.resourceData = &v1;
    v2.position.x = param5 << 12;
    v2.position.y = param6 << 12;
    v2.position.z = 0;
    v2.priority = 2;
    v2.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    v2.heapID = HEAP_ID_14;

    v0.unk_00.unk_00 = &v2;
    v0.unk_00.unk_04 = NULL;
    v0.unk_00.unk_08 = NULL;
    v0.unk_00.unk_0C = 1;
    v0.unk_14 = param3;
    v0.unk_10 = param4;
    v0.unk_1C = 16;
    v0.unk_20 = 19;

    v3 = SpriteResourceCollection_Find(param2->unk_48[1], 1);
    v0.unk_18 = SpriteTransfer_GetPaletteProxy(v3, NULL);

    GF_ASSERT(CharTransfer_AllocRange(sub_02012898(param4, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_13), 1, NNS_G2D_VRAM_TYPE_2DMAIN, &param0->unk_14));

    v0.unk_24 = param0->unk_14.offset;

    ov22_02259C9C(param0, &v0);
}

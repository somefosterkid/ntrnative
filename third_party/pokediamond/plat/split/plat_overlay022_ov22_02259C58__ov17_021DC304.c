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

static void ov22_02259D94(UnkStruct_ov22_02259C58 *param0, void *param1);
void ov22_0225A0E4(UnkStruct_ov22_02259C58 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, int param3, int param4, int param5, int param6);
void ov22_0225A154(UnkStruct_ov22_0225A154 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, const UnkStruct_02012744 *param3, const Window *param4, int param5, int param6, int param7, int param8);
void ov22_0225A200(TouchScreenHitTable *hitTable, int param1, int param2, int param3, int param4, int param5);
void ov22_0225A218(UnkStruct_ov22_0225A0E4 *param0);
void ov22_0225A2A8(UnkStruct_ov22_0225A0E4 *param0);
Window *ov22_0225A348(UnkStruct_ov22_0225A0E4 *param0, enum NarcID narcID, u32 param2, u32 param3, int param4, int param5);
void ov22_0225A3D0(Window *param0);
static void ov22_0225A2D0(UnkStruct_ov22_02259C58 *param0, int param1);
static void ov22_0225A338(UnkStruct_ov22_02259C58 *param0, int param1, int param2, int param3);
static void ov22_0225A2F4(UnkStruct_ov22_0225A154 *param0, int param1);
static void ov22_0225A3DC(UnkStruct_ov22_02259C58 *param0, int param1, int param2);
static void ov22_0225A418(UnkStruct_ov22_0225A154 *param0, int param1, int param2);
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

void ov22_02259DBC(UnkStruct_ov22_02259D2C *param0, UnkStruct_ov22_0225A0E4 *param1)
{
    Window *v0;

    param0->unk_64 = sub_02012744(1, HEAP_ID_13);

    ov22_0225A218(param1);

    ov22_0225A0E4(&param0->unk_00[0], 0, param1, 48, 144, 40, 32);
    ov22_0225A200(param0->unk_6C, 0, 48, 144 + 8, 40, 32 - 8);

    ov22_0225A0E4(&param0->unk_00[1], 1, param1, 8, 144, 40, 32);
    ov22_0225A200(param0->unk_6C, 1, 8, 144 + 8, 40, 32 - 8);

    ov22_0225A0E4(&param0->unk_00[2], 2, param1, 96, 144, 42, 42);
    ov22_0225A200(param0->unk_6C, 2, 96, 144 + 12, 42, 42 - 8);

    ov22_0225A0E4(&param0->unk_00[3], 3, param1, 136, 144, 42, 42);
    ov22_0225A200(param0->unk_6C, 3, 136, 144 + 12, 42, 42 - 8);

    Font_InitManager(FONT_SUBSCREEN, HEAP_ID_14);

    v0 = ov22_0225A348(param1, 26, 337, 0, 72 / 8, 42 / 8);

    ov22_0225A154(&param0->unk_40, 4, param1, param0->unk_64, v0, 184, 144, 72, 42);
    ov22_0225A200(param0->unk_6C, 4, 184, 144 + 12, 72, 42 - 8);

    ov22_0225A3D0(v0);
    Font_Free(FONT_SUBSCREEN);

    param0->unk_60 = 1;

    ov22_0225A2A8(param1);
    ov22_02259D98(&param0->unk_00[2]);

    param0->unk_68 = TouchScreenActions_RegisterHandler(param0->unk_6C, 5, ov22_0225A02C, param0, HEAP_ID_13);
}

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

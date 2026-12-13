#include "unk_0208A3F4.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/font_oam.h"
#include "struct_defs/struct_020127E8.h"
#include "struct_defs/struct_02089688.h"
#include "struct_defs/struct_0208AF44.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "inlines.h"
#include "message.h"
#include "narc.h"
#include "palette.h"
#include "render_window.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "text.h"
#include "unk_02012744.h"

void sub_0208A3F4(UnkStruct_02089688 *param0);

void sub_0208A490(UnkStruct_02089688 *param0);

void sub_0208A6CC(UnkStruct_02089688 *param0);

void sub_0208A758(UnkStruct_02089688 *param0);

void sub_0208A8A0(UnkStruct_02089688 *param0);

void sub_0208A9BC(UnkStruct_02089688 *param0);

void sub_0208AAB4(UnkStruct_02089688 *param0, int param1, BOOL param2);

void sub_0208AAE4(UnkStruct_02089688 *param0, int param1);

void sub_0208AB2C(UnkStruct_02089688 *param0, int param1);

void sub_0208AB6C(UnkStruct_02089688 *param0, int param1, int param2);

void sub_0208ABB4(UnkStruct_02089688 *param0);

void sub_0208AC80(FontOAM *param0, int param1, int param2);

void sub_0208AC8C(UnkStruct_02089688 *param0);

int sub_0208AD98(int param0, BOOL param1);

void sub_0208ADA4(UnkStruct_02089688 *param0);

void sub_0208ADE4(UnkStruct_02089688 *param0, int param1);

static inline void inline_0208AF44(UnkStruct_02089688 *param0, int param1, s16 param2, s16 param3)
{
    s16 v0, v1;
    UnkStruct_0208AF44 *v2 = &param0->unk_00[param1];

    ManagedSprite_GetPositionXY(v2->unk_0C, &v0, &v1);

    v2->unk_10->rect.top = v1 - param3;
    v2->unk_10->rect.left = v0 - param2;
    v2->unk_10->rect.bottom = v1 + param3;
    v2->unk_10->rect.right = v0 + param2;
}

void sub_0208AF44(UnkStruct_02089688 *param0);

void sub_0208AFCC(UnkStruct_02089688 *param0);

void sub_0208AFE8(UnkStruct_02089688 *param0);

void sub_0208B028(UnkStruct_02089688 *param0);

void sub_0208B064(UnkStruct_02089688 *param0)
{
    sub_0208B028(param0);
    sub_0208B090(param0, 0, 78, 165, 0);
    sub_0208B090(param0, 1, 172, 165, 0);
}

void sub_0208B090(UnkStruct_02089688 *param0, int param1, int param2, int param3, int param4);

void sub_0208B1C4(BgConfig *param0, Window *param1, int param2, int param3, int param4, int param5, int param6, int param7, int param8);

void sub_0208B230(Window *param0, int param1);

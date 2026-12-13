#include "applications/easy_chat/ov20_021D2098.h"

#include <nitro.h>
#include <string.h>

#include "applications/easy_chat/categories.h"
#include "applications/easy_chat/main.h"
#include "applications/easy_chat/ov20_021D2EA4.h"
#include "applications/easy_chat/ov20_021D3864.h"
#include "applications/easy_chat/ov20_021D40E8.h"
#include "applications/easy_chat/ov20_021D4728.h"
#include "applications/easy_chat/struct_ov20_021D30F8_decl.h"
#include "applications/easy_chat/struct_ov20_021D3980_decl.h"
#include "applications/easy_chat/struct_ov20_021D4210_decl.h"
#include "applications/easy_chat/struct_ov20_021D4AD4_decl.h"

#include "bg_window.h"
#include "easy_chat_word_list.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "narc.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

typedef struct UnkStruct_ov20_021D2128_t {
    SysTask *unk_00;
    SysTask *unk_04;
    SysTask *unk_08[4];
    const EasyChatApp *unk_18;
    const EasyChatWordList *unk_1C;
    BgConfig *unk_20;
    SpriteList *unk_24;
    G2dRenderer unk_28;
    NNSG2dImageProxy unk_1B4[2];
    NNSG2dImagePaletteProxy unk_1FC[2];
    NNSG2dCellDataBank *unk_224[2];
    NNSG2dCellAnimBankData *unk_22C[2];
    void *unk_234[2];
    void *unk_23C[2];
    UnkStruct_ov20_021D30F8 *unk_244;
    UnkStruct_ov20_021D3980 *unk_248;
    EasyChatCategoriesContext *unk_24C;
    UnkStruct_ov20_021D4210 *unk_250;
    UnkStruct_ov20_021D4AD4 *unk_254;
} UnkStruct_ov20_021D2128;

typedef struct {
    UnkStruct_ov20_021D2128 *unk_00;
    const EasyChatApp *unk_04;
    const EasyChatWordList *unk_08;
    u32 unk_0C;
    int unk_10;
    int unk_14;
} UnkStruct_ov20_021D2238;

void ov20_021D2178(SysTask *param0, void *param1);
void ov20_021D217C(SysTask *param0, void *param1);
void ov20_021D2238(UnkStruct_ov20_021D2238 *param0);
void ov20_021D2260(SysTask *param0, void *param1);
void ov20_021D2370(UnkStruct_ov20_021D2238 *param0, NARC *param1);
void ov20_021D2414(SysTask *param0, void *param1);
void ov20_021D24EC(UnkStruct_ov20_021D2238 *param0);
void ov20_021D2570(SysTask *param0, void *param1);
void ov20_021D25C0(SysTask *param0, void *param1);
void ov20_021D25EC(SysTask *param0, void *param1);
void ov20_021D2630(SysTask *param0, void *param1);
void ov20_021D2660(SysTask *param0, void *param1);
void ov20_021D26D8(SysTask *param0, void *param1);
void ov20_021D2740(SysTask *param0, void *param1);
void ov20_021D27E4(SysTask *param0, void *param1);
void ov20_021D2848(SysTask *param0, void *param1);
void ov20_021D28E8(SysTask *param0, void *param1);
void ov20_021D29BC(SysTask *param0, void *param1);
void ov20_021D2A9C(SysTask *param0, void *param1);
void ov20_021D2B74(SysTask *param0, void *param1);
void ov20_021D2B94(SysTask *param0, void *param1);
void ov20_021D2BB4(SysTask *param0, void *param1);
void ov20_021D2BD4(SysTask *param0, void *param1);
void ov20_021D2BF4(SysTask *param0, void *param1);
void ov20_021D2C44(SysTask *param0, void *param1);
void ov20_021D2C60(SysTask *param0, void *param1);
void ov20_021D2CB0(SysTask *param0, void *param1);
void ov20_021D2D00(SysTask *param0, void *param1);
void ov20_021D2D1C(SysTask *param0, void *param1);
void ov20_021D2D3C(SysTask *param0, void *param1);
void ov20_021D2D84(SysTask *param0, void *param1);
void ov20_021D2DA0(SysTask *param0, void *param1);
void ov20_021D2DBC(SysTask *param0, void *param1);
void ov20_021D2DD8(SysTask *param0, void *param1);

UnkStruct_ov20_021D2128 *ov20_021D2098(const EasyChatApp *param0, const EasyChatWordList *param1);

void ov20_021D2128(UnkStruct_ov20_021D2128 *param0);

SysTask *ov20_021D2170(SysTaskFunc param0, void *param1, int param2);

void ov20_021D2178(SysTask *param0, void *param1);

void ov20_021D217C(SysTask *param0, void *param1);

void ov20_021D21A0(UnkStruct_ov20_021D2128 *param0, int param1);

BOOL ov20_021D21F8(UnkStruct_ov20_021D2128 *param0);

BOOL ov20_021D2210(UnkStruct_ov20_021D2128 *param0, int param1);

void ov20_021D2238(UnkStruct_ov20_021D2238 *param0);

void ov20_021D2260(SysTask *param0, void *param1);

void ov20_021D2370(UnkStruct_ov20_021D2238 *param0, NARC *param1);

void ov20_021D2414(SysTask *param0, void *param1);

void ov20_021D24EC(UnkStruct_ov20_021D2238 *param0);

void ov20_021D2570(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    switch (v0->unk_14) {
    case 0:
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 5, 1, HEAP_ID_35);
        v0->unk_14++;
        break;
    case 1:
        if (IsScreenFadeDone()) {
            v0->unk_14++;
        }
        break;
    default:
        ov20_021D2238(v0);
        break;
    }
}

void ov20_021D25C0(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D3228(v1->unk_244);
    ov20_021D3700(v1->unk_244, EasyChat_GetCurrentWordSlot(v0->unk_04));

    ov20_021D2238(v0);
}

void ov20_021D25EC(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D369C(v1->unk_244, 0);
    ov20_021D36B0(v1->unk_244);

    ov20_021D39D4(v1->unk_248, 1);
    ov20_021D39EC(v1->unk_248, ov20_021D1FD4(v1->unk_18));

    ov20_021D2238(v0);
}

void ov20_021D2630(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D39D4(v1->unk_248, 0);
    ov20_021D36D0(v1->unk_244);
    ov20_021D369C(v1->unk_244, 1);
    ov20_021D2238(v0);
}

void ov20_021D2660(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    switch (v0->unk_14) {
    case 0:
        ov20_021D3684(v1->unk_244);
        ov20_021D36B0(v1->unk_244);
        ov20_021D3EF8(v1->unk_24C);
        v0->unk_14++;
        break;
    case 1:
        if (ov20_021D3F10(v1->unk_24C)) {
            ov20_021D3A2C(v1->unk_248);
            EasyChatCategories_DrawCursor(v1->unk_24C, EasyChat_GetCategoryCursorPos(v1->unk_18));
            ov20_021D3E48(v1->unk_24C, 1);
            ov20_021D2238(v0);
        }
        break;
    }
}

void ov20_021D26D8(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    switch (v0->unk_14) {
    case 0:
        ov20_021D4BA4(v1->unk_254);
        v0->unk_14++;
        break;
    case 1:
        ov20_021D40A8(v1->unk_24C);
        v0->unk_14++;
        break;
    case 2:
        if (ov20_021D40DC(v1->unk_24C)
            && ov20_021D4C2C(v1->unk_254)) {
            ov20_021D4084(v1->unk_24C);
            ov20_021D2238(v0);
        }
        break;
    }
}

void ov20_021D2740(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    switch (v0->unk_14) {
    case 0:
        ov20_021D4BA4(v1->unk_254);
        v0->unk_14++;
        break;
    case 1:
        ov20_021D3E48(v1->unk_24C, 0);
        ov20_021D40A8(v1->unk_24C);
        v0->unk_14++;
        break;
    case 2:
        if (ov20_021D40DC(v1->unk_24C)) {
            ov20_021D4084(v1->unk_24C);
            v0->unk_14++;
        }
        break;
    case 3:
        if (ov20_021D4C2C(v1->unk_254)) {
            EasyChatCategories_DrawCursor(v1->unk_24C, EasyChat_GetCategoryCursorPos(v1->unk_18));
            ov20_021D3E48(v1->unk_24C, 1);
            ov20_021D2238(v0);
        }
        break;
    }
}

void ov20_021D27E4(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    switch (v0->unk_14) {
    case 0:
        ov20_021D3A40(v1->unk_248);
        ov20_021D3E48(v1->unk_24C, 0);
        ov20_021D3F60(v1->unk_24C);
        v0->unk_14++;
        break;
    case 1:
        if (ov20_021D3F84(v1->unk_24C)) {
            ov20_021D36D0(v1->unk_244);
            ov20_021D3690(v1->unk_244);
            ov20_021D2238(v0);
        }
        break;
    }
}

void ov20_021D2848(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    switch (v0->unk_14) {
    case 0:
        ov20_021D4294(v1->unk_250);
        ov20_021D3E48(v1->unk_24C, 0);
        ov20_021D4004(v1->unk_24C);
        v0->unk_14++;
        break;
    case 1:
        if (ov20_021D4020(v1->unk_24C)) {
            ov20_021D42E4(v1->unk_250);
            v0->unk_14++;
        }
        break;
    case 2:
        if (ov20_021D4390(v1->unk_250)) {
            ov20_021D4480(v1->unk_250, ov20_021D2034(v1->unk_18));
            ov20_021D4440(v1->unk_250, 1);
            ov20_021D4DBC(v1->unk_254, 1);
            ov20_021D2238(v0);
        }
        break;
    }
}

void ov20_021D28E8(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    switch (v0->unk_14) {
    case 0:
        ov20_021D4BA4(v1->unk_254);
        v0->unk_14++;
        break;
    case 1:
        ov20_021D4440(v1->unk_250, 0);
        ov20_021D4DBC(v1->unk_254, 0);
        ov20_021D43B4(v1->unk_250);
        v0->unk_14++;
        break;
    case 2:
        if (ov20_021D43D8(v1->unk_250)) {
            ov20_021D4084(v1->unk_24C);
            v0->unk_14++;
        }
        break;
    case 3:
        ov20_021D403C(v1->unk_24C);
        v0->unk_14++;
        break;
    case 4:
        if (ov20_021D4078(v1->unk_24C)
            && ov20_021D4C2C(v1->unk_254)) {
            EasyChatCategories_DrawCursor(v1->unk_24C, EasyChat_GetCategoryCursorPos(v1->unk_18));
            ov20_021D3E48(v1->unk_24C, 1);
            ov20_021D2238(v0);
        }
        break;
    }
}

void ov20_021D29BC(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    switch (v0->unk_14) {
    case 0:
        ov20_021D3A40(v1->unk_248);
        ov20_021D4440(v1->unk_250, 0);
        ov20_021D4DBC(v1->unk_254, 0);
        ov20_021D43B4(v1->unk_250);
        v0->unk_14++;
        break;
    case 1:
        if (ov20_021D43D8(v1->unk_250)) {
            ov20_021D3FD0(v1->unk_24C);
            ov20_021D403C(v1->unk_24C);
            v0->unk_14++;
        }
        break;
    case 2:
        if (ov20_021D4078(v1->unk_24C)) {
            ov20_021D3FE0(v1->unk_24C);
            v0->unk_14++;
        }
        break;
    case 3:
        if (ov20_021D3FF8(v1->unk_24C)) {
            ov20_021D3228(v1->unk_244);
            ov20_021D369C(v1->unk_244, 1);
            ov20_021D36D0(v1->unk_244);
            ov20_021D3690(v1->unk_244);
            ov20_021D2238(v0);
        }
    }
}

void ov20_021D2A9C(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    switch (v0->unk_14) {
    case 0:
        ov20_021D3A40(v1->unk_248);
        ov20_021D4440(v1->unk_250, 0);
        ov20_021D4DBC(v1->unk_254, 0);
        ov20_021D43B4(v1->unk_250);
        v0->unk_14++;
        break;
    case 1:
        if (ov20_021D43D8(v1->unk_250)) {
            ov20_021D3FD0(v1->unk_24C);
            ov20_021D403C(v1->unk_24C);
            v0->unk_14++;
        }
        break;
    case 2:
        if (ov20_021D4078(v1->unk_24C)) {
            ov20_021D3FE0(v1->unk_24C);
            v0->unk_14++;
        }
        break;
    case 3:
        if (ov20_021D3FF8(v1->unk_24C)) {
            ov20_021D3228(v1->unk_244);
            ov20_021D369C(v1->unk_244, 0);
            ov20_021D39D4(v1->unk_248, 1);
            ov20_021D2238(v0);
        }
    }
}

void ov20_021D2B74(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D3700(v1->unk_244, EasyChat_GetCurrentWordSlot(v1->unk_18));
    ov20_021D2238(v0);
}

void ov20_021D2B94(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D39EC(v1->unk_248, ov20_021D1FD4(v1->unk_18));
    ov20_021D2238(v0);
}

void ov20_021D2BB4(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    EasyChatCategories_DrawCursor(v1->unk_24C, EasyChat_GetCategoryCursorPos(v1->unk_18));
    ov20_021D2238(v0);
}

void ov20_021D2BD4(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D4480(v1->unk_250, ov20_021D2034(v1->unk_18));
    ov20_021D2238(v0);
}

void ov20_021D2BF4(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    switch (v0->unk_14) {
    case 0:
        ov20_021D44BC(v1->unk_250, ov20_021D2040(v1->unk_18));
        v0->unk_14++;
        break;
    case 1:
        if (ov20_021D4578(v1->unk_250)) {
            ov20_021D4DBC(v1->unk_254, 1);
            ov20_021D2238(v0);
        }
        break;
    }
}

void ov20_021D2C44(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D3578(v1->unk_244, 0);
    ov20_021D2238(v0);
}

void ov20_021D2C60(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D3578(v1->unk_244, 2);
    ov20_021D3790(v1->unk_244, ov20_021D208C(v0->unk_04));

    if (ov20_021D39E0(v1->unk_248)) {
        ov20_021D39BC(v1->unk_248);
    } else {
        ov20_021D3684(v1->unk_244);
    }

    ov20_021D2238(v0);
}

void ov20_021D2CB0(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D3578(v1->unk_244, 3);
    ov20_021D3790(v1->unk_244, ov20_021D208C(v0->unk_04));

    if (ov20_021D39E0(v1->unk_248)) {
        ov20_021D39BC(v1->unk_248);
    } else {
        ov20_021D3684(v1->unk_244);
    }

    ov20_021D2238(v0);
}

void ov20_021D2D00(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D3578(v1->unk_244, 1);
    ov20_021D2238(v0);
}

void ov20_021D2D1C(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D381C(v1->unk_244, ov20_021D208C(v0->unk_04));
    ov20_021D2238(v0);
}

void ov20_021D2D3C(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D3578(v1->unk_244, 0);
    ov20_021D384C(v1->unk_244);

    if (ov20_021D39E0(v1->unk_248)) {
        ov20_021D39C8(v1->unk_248);
    } else {
        ov20_021D3690(v1->unk_244);
    }

    ov20_021D2238(v0);
}

void ov20_021D2D84(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D4DF4(v1->unk_254, 0, 1);
    ov20_021D2238(v0);
}

void ov20_021D2DA0(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D4DF4(v1->unk_254, 1, 1);
    ov20_021D2238(v0);
}

void ov20_021D2DBC(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D4DF4(v1->unk_254, 0, 0);
    ov20_021D2238(v0);
}

void ov20_021D2DD8(SysTask *param0, void *param1)
{
    UnkStruct_ov20_021D2238 *v0 = param1;
    UnkStruct_ov20_021D2128 *v1 = v0->unk_00;

    ov20_021D4DF4(v1->unk_254, 1, 0);
    ov20_021D2238(v0);
}

u32 ov20_021D2DF4(UnkStruct_ov20_021D2128 *param0)
{
    return ov20_021D3574(param0->unk_244);
}

BgConfig *ov20_021D2E04(UnkStruct_ov20_021D2128 *param0)
{
    return param0->unk_20;
}

SpriteList *ov20_021D2E08(UnkStruct_ov20_021D2128 *param0)
{
    return param0->unk_24;
}

void ov20_021D2E0C(UnkStruct_ov20_021D2128 *param0, SpriteResourcesHeader *param1, u32 param2, u32 param3)
{
    param1->imageProxy = &param0->unk_1B4[param2];
    param1->paletteProxy = &param0->unk_1FC[param2];
    param1->cellBank = param0->unk_224[param2];
    param1->cellAnimBank = param0->unk_22C[param2];
    param1->priority = param3;
    param1->charData = NULL;
    param1->multiCellBank = NULL;
    param1->multiCellAnimBank = NULL;
    param1->isVRamTransfer = 0;
}

Sprite *ov20_021D2E50(UnkStruct_ov20_021D2128 *param0, SpriteResourcesHeader *param1, u32 param2, u32 param3, u32 param4, int param5)
{
    SpriteListTemplate v0;
    Sprite *v1;
    OSIntrMode v2;

    v0.list = param0->unk_24;
    v0.resourceData = param1;
    v0.position.x = param2 * FX32_ONE;
    v0.position.y = param3 * FX32_ONE;
    v0.position.z = 0;
    v0.priority = param4;
    v0.vramType = param5;
    v0.heapID = HEAP_ID_35;

    v2 = OS_DisableInterrupts();
    v1 = SpriteList_Add(&v0);

    OS_RestoreInterrupts(v2);

    if (v1) {
        Sprite_SetAnimateFlag(v1, 1);
        Sprite_SetAnimSpeed(v1, (FX32_ONE * 2) / 2);
    }

    return v1;
}

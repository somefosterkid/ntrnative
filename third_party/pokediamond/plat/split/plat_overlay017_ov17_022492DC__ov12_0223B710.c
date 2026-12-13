#include "overlay017/ov17_022492DC.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/font_oam.h"
#include "struct_decls/struct_02012744_decl.h"
#include "struct_defs/struct_020127E8.h"

#include "overlay017/struct_ov17_0224A1EC.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "contest.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "palette.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"
#include "unk_02012744.h"
#include "unk_02094EDC.h"

#include "res/text/bank/contest_dance_competition.h"

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} UnkStruct_ov17_022492DC_sub1_sub1;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
} UnkStruct_ov17_02254630;

typedef struct {
    SysTask *unk_00;
    u8 *unk_04;
    void *unk_08;
    u8 *unk_0C;
    UnkStruct_ov17_02254630 unk_10;
    u16 unk_1C;
} UnkStruct_ov17_02249B30;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    union {
        struct {
            UnkStruct_ov17_02249B30 *unk_00;
            const UnkStruct_ov17_02254630 *unk_04[3];
            ManagedSprite *unk_10[3];
            u32 unk_1C[3];
            int unk_28;
            u16 unk_2C;
            u16 unk_2E;
            u8 unk_30;
        } unk_04_val1;
    };
} UnkStruct_ov17_022492DC_sub2;

typedef struct {
    const UnkStruct_ov17_022492DC_sub1_sub1 *unk_00;
    u8 unk_04;
    s8 unk_05;
} UnkStruct_ov17_022492DC_sub1;

typedef struct {
    FontOAM *unk_00;
    CharTransferAllocation unk_04;
    u16 unk_10;
} UnkStruct_ov17_02249BC4;

typedef struct UnkStruct_ov17_022492DC_t {
    Contest *unk_00;
    UnkStruct_ov17_0224A1EC *unk_04;
    void *unk_08;
    SysTask *unk_0C;
    UnkStruct_ov17_022492DC_sub1 unk_10;
    UnkStruct_02012744 *unk_18;
    UnkStruct_ov17_02249BC4 unk_1C[6];
    u16 unk_88;
    s8 unk_8A;
    UnkStruct_ov17_022492DC_sub2 unk_8C;
    u8 *unk_C4[3];
    u16 *unk_D0[4];
    u16 *unk_E0[2];
} UnkStruct_ov17_022492DC;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    union {
        struct {
            u16 unk_04_val1_unk_00;
            u16 unk_04_val1_unk_02;
            u16 unk_04_val1_unk_04;
            u16 unk_04_val1_unk_06;
        };
        u16 unk_04_val2[4];
    };
    union {
        struct {
            u16 unk_0C_val1_unk_00;
            u16 unk_0C_val1_unk_02;
            u16 unk_0C_val1_unk_04;
            u16 unk_0C_val1_unk_06;
        };
        u16 unk_0C_val2[4];
    };
    const TouchScreenRect *unk_14;
    const int *unk_18;
    void (*unk_1C)(UnkStruct_ov17_022492DC *param0, int param1, int param2);
    int (*unk_20)(UnkStruct_ov17_022492DC *param0, int param1);
} UnkStruct_ov17_02254578;

UnkStruct_ov17_02249B30 *ov17_02249AAC(UnkStruct_ov17_022492DC *param0, int param1, u16 param2, u32 param3, const UnkStruct_ov17_02254630 *param4, int param5);
UnkStruct_ov17_02249B30 *ov17_02249B08(UnkStruct_ov17_022492DC *param0, int param1, u16 param2, u32 param3, const UnkStruct_ov17_02254630 *param4, int param5);
void *ov17_022492DC(void);
void ov17_022498E8(UnkStruct_ov17_022492DC *param0, int param1, int param2);
int ov17_02249A0C(UnkStruct_ov17_022492DC *param0, int param1);
BOOL ov17_02249B30(UnkStruct_ov17_02249B30 *param0);
void ov17_02249B54(UnkStruct_ov17_02249B30 *param0);
void ov17_02249D3C(UnkStruct_ov17_022492DC *param0, int param1);
void ov17_02249D50(SysTaskFunc param0, UnkStruct_ov17_022492DC *param1);
void ov17_02249D80(UnkStruct_ov17_022492DC *param0);
void ov17_02249DA0(SysTask *param0, void *param1);
void ov17_0224A038(SysTask *param0, void *param1);
void ov17_0224A088(SysTask *param0, void *param1);
void ov17_0224A0C8(SysTask *param0, void *param1);
void ov17_022498F4(UnkStruct_ov17_022492DC *param0);
void ov17_02249BC4(UnkStruct_ov17_022492DC *param0, UnkStruct_ov17_02249BC4 *param1, const String *param2, int param3, u32 param4, int param5, int param6, int param7, int param8, int param9);
void ov17_02249CD0(UnkStruct_ov17_022492DC *param0);
void ov17_02249CFC(UnkStruct_ov17_022492DC *param0, int param1);
void ov17_02249828(UnkStruct_ov17_022492DC *param0);
void ov17_0224981C(UnkStruct_ov17_022492DC *param0, int param1, int param2);
void ov17_022493DC(UnkStruct_ov17_022492DC *param0);
void ov17_022495F8(UnkStruct_ov17_022492DC *param0);

extern const BgTemplate Unk_ov17_022545C0[4];

extern const TouchScreenRect Unk_ov17_02254564[5];

extern const int Unk_ov17_02254554[NELEMS(Unk_ov17_02254564) - 1];

extern const UnkStruct_ov17_02254578 Unk_ov17_02254578[2];

extern const UnkStruct_ov17_02254630 Unk_ov17_02254630[3][4];

void *ov17_022492DC(void);

void ov17_02249300(BgConfig *param0);

void ov17_02249358(BgConfig *param0);

void *ov17_02249380(Contest *param0, UnkStruct_ov17_0224A1EC *param1);

void ov17_022493A4(UnkStruct_ov17_022492DC *param0);

void ov17_022493C4(UnkStruct_ov17_022492DC *param0);

void ov17_022493DC(UnkStruct_ov17_022492DC *param0);

void ov17_022495F8(UnkStruct_ov17_022492DC *param0)
{
    int v0;

    for (v0 = 0; v0 < 3; v0++) {
        Heap_Free(param0->unk_C4[v0]);
    }

    for (v0 = 0; v0 < 4; v0++) {
        Heap_Free(param0->unk_D0[v0]);
    }

    for (v0 = 0; v0 < 2; v0++) {
        Heap_Free(param0->unk_E0[v0]);
    }
}

void ov17_02249640(UnkStruct_ov17_022492DC *param0, int param1, int param2, void *param3)
{
    const UnkStruct_ov17_02254578 *v0, *v1;
    int v2;
    BgConfig *v3;
    SpriteSystem *v4;
    SpriteManager *v5;

    param0->unk_08 = param3;

    v3 = param0->unk_04->unk_60;
    v4 = param0->unk_04->unk_58;
    v5 = param0->unk_04->unk_5C;

    if (param0->unk_8A == -1) {
        param2 = 1;
        v1 = NULL;
    } else {
        v1 = &Unk_ov17_02254578[param0->unk_8A];
    }

    v0 = &Unk_ov17_02254578[param1];

    {
        for (v2 = 0; v2 < 4; v2++) {
            Bg_SetPriority(BG_LAYER_SUB_0 + v2, v0->unk_0C_val2[v2]);
        }
    }

    if (1) {
        param0->unk_88 = v0->unk_00;
        SysTask_ExecuteAfterVBlank(ov17_0224A088, param0, 8);
    }

    if ((v0->unk_02 != 0xffff) && ((param2 == 1) || (v0->unk_02 != v1->unk_02))) {
        PaletteData_LoadBuffer(param0->unk_04->unk_90, param0->unk_E0[v0->unk_02], PLTTBUF_SUB_BG, 0, PALETTE_SIZE_BYTES * 16);
    }

    for (v2 = 0; v2 < 4; v2++) {
        if ((v0->unk_04_val2[v2] != 0xffff) && ((param2 == 1) || (v0->unk_04_val2[v2] != v1->unk_04_val2[v2]))) {
            Bg_LoadTilemapBuffer(v3, 4 + v2, param0->unk_D0[v0->unk_04_val2[v2]], 0x800);
            Bg_ScheduleTilemapTransfer(v3, 4 + v2);
        }
    }

    param0->unk_8A = param1;

    ov17_02249D3C(param0, 0);

    if (v0->unk_1C != NULL) {
        v0->unk_1C(param0, param1, param2);
    }

    SysTask_ExecuteAfterVBlank(ov17_0224A038, param0, 10);
}

int ov17_02249760(UnkStruct_ov17_022492DC *param0)
{
    int v0, v1, v2;
    const UnkStruct_ov17_02254578 *v3;

    GF_ASSERT(param0->unk_8A != -1);
    v3 = &Unk_ov17_02254578[param0->unk_8A];

    if (v3->unk_14 == NULL) {
        return 0xffffffff;
    }

    GF_ASSERT(v3->unk_18 != NULL);
    v1 = TouchScreen_CheckRectanglePressed(v3->unk_14);

    if (v1 == 0xffffffff) {
        if (v3->unk_18 == Unk_ov17_02254554) {
            if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_KEY_RIGHT)) {
                v1 = 3;
            } else if (gSystem.pressedKeys & (PAD_BUTTON_B | PAD_KEY_DOWN)) {
                v1 = 1;
            } else if (gSystem.pressedKeys & (PAD_BUTTON_X | PAD_KEY_UP)) {
                v1 = 0;
            } else if (gSystem.pressedKeys & (PAD_BUTTON_Y | PAD_KEY_LEFT)) {
                v1 = 2;
            }
        }
    }

    if (v1 == 0xffffffff) {
        v0 = 0xffffffff;
    } else {
        v0 = v3->unk_18[v1];
    }

    if (v3->unk_20 != NULL) {
        v0 = v3->unk_20(param0, v0);
    }

    return v0;
}

BOOL ov17_02249804(UnkStruct_ov17_022492DC *param0)
{
    if (param0->unk_0C == NULL) {
        return 1;
    }

    return 0;
}

int ov17_02249814(UnkStruct_ov17_022492DC *param0)
{
    return param0->unk_8A;
}

void ov17_0224981C(UnkStruct_ov17_022492DC *param0, int param1, int param2)
{
    ov17_02249CFC(param0, 1);
}

void ov17_02249828(UnkStruct_ov17_022492DC *param0);

void ov17_022498E8(UnkStruct_ov17_022492DC *param0, int param1, int param2);

void ov17_022498F4(UnkStruct_ov17_022492DC *param0);

int ov17_02249A0C(UnkStruct_ov17_022492DC *param0, int param1);

UnkStruct_ov17_02249B30 *ov17_02249AAC(UnkStruct_ov17_022492DC *param0, int param1, u16 param2, u32 param3, const UnkStruct_ov17_02254630 *param4, int param5);

UnkStruct_ov17_02249B30 *ov17_02249B08(UnkStruct_ov17_022492DC *param0, int param1, u16 param2, u32 param3, const UnkStruct_ov17_02254630 *param4, int param5);

BOOL ov17_02249B30(UnkStruct_ov17_02249B30 *param0);

void ov17_02249B54(UnkStruct_ov17_02249B30 *param0);

void ov17_02249BC4(UnkStruct_ov17_022492DC *param0, UnkStruct_ov17_02249BC4 *param1, const String *param2, int param3, u32 param4, int param5, int param6, int param7, int param8, int param9);

void ov17_02249CD0(UnkStruct_ov17_022492DC *param0);

void ov17_02249CFC(UnkStruct_ov17_022492DC *param0, int param1);

void ov17_02249D3C(UnkStruct_ov17_022492DC *param0, int param1);

void ov17_02249D50(SysTaskFunc param0, UnkStruct_ov17_022492DC *param1);

void ov17_02249D80(UnkStruct_ov17_022492DC *param0);

void ov17_02249DA0(SysTask *param0, void *param1);

void ov17_0224A038(SysTask *param0, void *param1);

void ov17_0224A088(SysTask *param0, void *param1);

void ov17_0224A0C8(SysTask *param0, void *param1);

void ov17_0224A0E0(UnkStruct_ov17_022492DC *param0, u16 param1, u8 param2);

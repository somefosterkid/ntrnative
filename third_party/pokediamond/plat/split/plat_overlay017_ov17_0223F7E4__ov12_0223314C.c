#include "overlay017/ov17_0223F7E4.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/font_oam.h"
#include "struct_decls/struct_02012744_decl.h"
#include "struct_defs/struct_020127E8.h"

#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_02241270.h"
#include "overlay017/ov17_022413D8.h"
#include "overlay017/ov17_0224F080.h"
#include "overlay017/ov17_02252AB0.h"
#include "overlay017/struct_ov17_0223F88C.h"
#include "overlay017/struct_ov17_022472F8.h"
#include "overlay017/struct_ov17_02252B48_decl.h"

#include "assert.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "contest.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "message_util.h"
#include "move_table.h"
#include "narc.h"
#include "palette.h"
#include "pokemon.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"
#include "unk_02012744.h"
#include "unk_02094EDC.h"

#include "res/text/bank/contest_text.h"

typedef struct {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    s8 unk_03;
} UnkStruct_ov17_02240E68;

typedef struct {
    u8 unk_00;
    s8 unk_01;
    s8 unk_02;
    u8 unk_03;
} UnkStruct_ov17_02241004;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} UnkStruct_ov17_02253388;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    union {
        struct {
            ManagedSprite *unk_00[3];
            const s16 *unk_0C;
            const UnkStruct_ov17_02253388 *unk_10;
            int unk_14;
            u8 unk_18;
            u8 unk_19;
        } unk_04_val1;
    };
} UnkStruct_ov17_0223F7E4_sub2;

typedef struct {
    int unk_00;
    s16 unk_04;
    s16 unk_06;
    u8 unk_08;
    u8 unk_09;
} UnkStruct_ov17_02240950;

typedef struct {
    const UnkStruct_ov17_02253388 *unk_00;
    u8 unk_04;
    s8 unk_05;
} UnkStruct_ov17_0223F7E4_sub1;

typedef struct {
    FontOAM *unk_00;
    CharTransferAllocation unk_04;
    u16 unk_10;
} UnkStruct_ov17_02240138;

typedef struct {
    Window unk_00;
    u16 unk_10;
    u16 unk_12;
} UnkStruct_ov17_02240BF4;

typedef struct {
    UnkStruct_ov17_02240BF4 unk_00[4];
    UnkStruct_ov17_02240BF4 unk_50[4];
    UnkStruct_ov17_02240BF4 unk_A0[4];
    UnkStruct_ov17_02240BF4 unk_F0[3];
    u8 moveContestEffect[LEARNED_MOVES_MAX];
    u8 moveContestType[LEARNED_MOVES_MAX];
} UnkStruct_ov17_0223FF38;

typedef struct UnkStruct_ov17_0223F7E4_t {
    Contest *unk_00;
    UnkStruct_ov17_0223F88C *unk_04;
    UnkStruct_ov17_022472F8 *unk_08;
    void *unk_0C;
    SysTask *unk_10;
    SysTask *unk_14;
    UnkStruct_ov17_0223F7E4_sub1 unk_18;
    u16 *unk_20[5];
    u16 *unk_34[2];
    UnkStruct_02012744 *unk_3C;
    UnkStruct_ov17_02240138 unk_40[12];
    ManagedSprite *unk_118[4];
    ManagedSprite *unk_128;
    ManagedSprite *unk_12C[4][6];
    UnkStruct_ov17_0223FF38 unk_18C;
    void *unk_2C0;
    NNSG2dCharacterData *unk_2C4;
    s8 unk_2C8;
    u8 unk_2C9;
    UnkStruct_ov17_0223F7E4_sub2 unk_2CC;
    UnkStruct_ov17_02240950 unk_2EC;
    UnkStruct_ov17_02240E68 unk_2F6;
    UnkStruct_ov17_02252B48 *unk_2FC;
    UnkStruct_ov17_02241004 unk_300;
    u8 unk_304;
} UnkStruct_ov17_0223F7E4;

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
    const TouchScreenRect *touchScreenRect;
    const int *unk_18;
    const u8 *unk_1C;
    int (*unk_20)(UnkStruct_ov17_0223F7E4 *param0, int param1);
    void (*unk_24)(UnkStruct_ov17_0223F7E4 *param0, int param1);
    void (*unk_28)(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);
    int (*unk_2C)(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);
} UnkStruct_ov17_02253558;

void *ov17_0223F7E4(void);
void ov17_0223FBD4(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);
void ov17_0223FCAC(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);
void ov17_0223FF38(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);
int ov17_0223FFF4(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);
int ov17_02240094(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);
void ov17_0224028C(UnkStruct_ov17_0223F7E4 *param0);
void ov17_022402A8(UnkStruct_ov17_0223F7E4 *param0);
void ov17_022404B0(UnkStruct_ov17_0223F7E4 *param0);
void ov17_022402E8(UnkStruct_ov17_0223F7E4 *param0, u16 param1[]);
void ov17_02240388(UnkStruct_ov17_0223F7E4 *param0);
void ov17_02240424(UnkStruct_ov17_0223F7E4 *param0, int moveContestType, int moveSlot);
void ov17_022404A8(UnkStruct_ov17_0223F7E4 *param0);
void ov17_022404CC(SysTaskFunc param0, UnkStruct_ov17_0223F7E4 *param1);
void ov17_022404FC(UnkStruct_ov17_0223F7E4 *param0);
void ov17_0224051C(SysTask *param0, void *param1);
void ov17_02240658(SysTask *param0, void *param1);
void ov17_022411E4(SysTask *param0, void *param1);
void ov17_02241220(SysTask *param0, void *param1);
void ov17_02240138(UnkStruct_ov17_0223F7E4 *param0, UnkStruct_ov17_02240138 *param1, const String *string, enum Font font, u32 param4, int param5, int param6, int x, int y, int param9, UnkStruct_ov17_02240BF4 *param10);
void ov17_02240260(UnkStruct_ov17_0223F7E4 *param0);
void ov17_0223F80C(BgConfig *param0);
void ov17_0223F864(BgConfig *param0);
void *ov17_0223F88C(Contest *param0, UnkStruct_ov17_0223F88C *param1, UnkStruct_ov17_022472F8 *param2);
void ov17_0223F960(UnkStruct_ov17_0223F7E4 *param0);
void ov17_0223F9C4(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2, void *param3);
int ov17_0223FAF8(UnkStruct_ov17_0223F7E4 *param0);
BOOL ov17_0223FBC0(UnkStruct_ov17_0223F7E4 *param0);
void ov17_022409F4(UnkStruct_ov17_0223F7E4 *param0);
void ov17_02240BF4(UnkStruct_ov17_0223F7E4 *param0, const String *param1, int param2, UnkStruct_ov17_02240BF4 *param3, u32 param4);
void ov17_02240C60(const String *param0, int param1, int *param2, int *param3);
void ov17_02240950(SysTask *param0, void *param1);
void ov17_02240930(UnkStruct_ov17_0223F7E4 *param0, int param1);
int ov17_02240C90(UnkStruct_ov17_0223F7E4 *param0);
int ov17_02240D04(UnkStruct_ov17_0223F7E4 *param0, int param1);
void ov17_02240E68(UnkStruct_ov17_0223F7E4 *param0, int param1);
int ov17_02240EA4(UnkStruct_ov17_0223F7E4 *param0, int param1);
void ov17_02240FC4(UnkStruct_ov17_0223F7E4 *param0, int param1);
u32 ov17_02241004(UnkStruct_ov17_02241004 *param0, int param1, int param2, const u8 *param3);

extern __attribute__((aligned(4))) const u16 Unk_ov17_02253250[5];

extern __attribute__((aligned(4))) const u16 Unk_ov17_02253238[2];

extern __attribute__((aligned(4))) const u16 Unk_ov17_02253278[4][2];

extern __attribute__((aligned(4))) const u16 Unk_ov17_02253314[4][2][2];

extern __attribute__((aligned(4))) const u16 Unk_ov17_0225325C[3][2];

extern __attribute__((aligned(4))) const int Unk_ov17_02253334[4][2];

extern __attribute__((aligned(4))) const u16 Unk_ov17_022534B8[80];

extern const BgTemplate Unk_ov17_02253448[4];

extern const TouchScreenRect Unk_ov17_022532D0[5];

extern const int Unk_ov17_02253288[NELEMS(Unk_ov17_022532D0) - 1];

extern __attribute__((aligned(4))) const u8 Unk_ov17_02253230[NELEMS(Unk_ov17_022532D0) - 1];

extern __attribute__((aligned(4))) const u8 Unk_ov17_0225323C[2][2];

extern const TouchScreenRect Unk_ov17_022532A8[5];

extern const int Unk_ov17_02253268[NELEMS(Unk_ov17_022532A8) - 1];

extern __attribute__((aligned(4))) const u8 Unk_ov17_02253234[NELEMS(Unk_ov17_022532A8) - 1];

extern __attribute__((aligned(4))) const u8 Unk_ov17_02253240[2][3];

extern const UnkStruct_ov17_02253558 Unk_ov17_02253558[4];

extern const SpriteTemplate Unk_ov17_02253354;

extern __attribute__((aligned(4))) const u16 Unk_ov17_02253298[4][2];

extern __attribute__((aligned(4))) const s16 Unk_ov17_022532E4[4][3];

extern __attribute__((aligned(4))) const UnkStruct_ov17_02253388 Unk_ov17_02253388[4];

extern __attribute__((aligned(4))) const s16 Unk_ov17_02253248[4];

extern __attribute__((aligned(4))) const UnkStruct_ov17_02253388 Unk_ov17_02253408[4];

extern __attribute__((aligned(4))) const s16 Unk_ov17_022532FC[4][3];

extern __attribute__((aligned(4))) const UnkStruct_ov17_02253388 Unk_ov17_022533C8[4];

void *ov17_0223F7E4(void);

void ov17_0223F80C(BgConfig *param0);

void ov17_0223F864(BgConfig *param0);

void *ov17_0223F88C(Contest *param0, UnkStruct_ov17_0223F88C *param1, UnkStruct_ov17_022472F8 *param2);

void ov17_0223F960(UnkStruct_ov17_0223F7E4 *param0);

void ov17_0223F9C4(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2, void *param3);

int ov17_0223FAF8(UnkStruct_ov17_0223F7E4 *param0);

BOOL ov17_0223FBC0(UnkStruct_ov17_0223F7E4 *param0);

void ov17_0223FBD4(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);

void ov17_0223FCAC(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);

void ov17_0223FF38(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);

int ov17_0223FFF4(UnkStruct_ov17_0223F7E4 *param0, int moveSlot, int param2);

int ov17_02240094(UnkStruct_ov17_0223F7E4 *param0, int param1, int param2);

void ov17_02240138(UnkStruct_ov17_0223F7E4 *param0, UnkStruct_ov17_02240138 *param1, const String *string, enum Font font, u32 textColor, int param5, int param6, int x, int y, int param9, UnkStruct_ov17_02240BF4 *param10);

void ov17_02240260(UnkStruct_ov17_0223F7E4 *param0);

void ov17_0224028C(UnkStruct_ov17_0223F7E4 *param0);

void ov17_022402A8(UnkStruct_ov17_0223F7E4 *param0);

void ov17_022402E8(UnkStruct_ov17_0223F7E4 *param0, u16 param1[]);

void ov17_02240388(UnkStruct_ov17_0223F7E4 *param0);

void ov17_022403B0(UnkStruct_ov17_0223F7E4 *param0, const s16 *param1, const UnkStruct_ov17_02253388 *param2, int param3, int param4);

void ov17_02240424(UnkStruct_ov17_0223F7E4 *param0, int moveContestType, int moveSlot);

void ov17_022404A8(UnkStruct_ov17_0223F7E4 *param0);

void ov17_022404B0(UnkStruct_ov17_0223F7E4 *param0);

void ov17_022404CC(SysTaskFunc param0, UnkStruct_ov17_0223F7E4 *param1);

void ov17_022404FC(UnkStruct_ov17_0223F7E4 *param0);

void ov17_0224051C(SysTask *param0, void *param1);

void ov17_02240658(SysTask *param0, void *param1);

void ov17_022408E0(SysTaskFunc param0, UnkStruct_ov17_0223F7E4 *param1);

void ov17_02240910(UnkStruct_ov17_0223F7E4 *param0);

void ov17_02240930(UnkStruct_ov17_0223F7E4 *param0, int param1);

void ov17_02240950(SysTask *param0, void *param1);

void ov17_022409F4(UnkStruct_ov17_0223F7E4 *param0);

void ov17_02240A80(UnkStruct_ov17_0223F7E4 *param0, u16 moves[]);

void ov17_02240BF4(UnkStruct_ov17_0223F7E4 *param0, const String *param1, int param2, UnkStruct_ov17_02240BF4 *param3, u32 param4);

void ov17_02240C60(const String *param0, int param1, int *param2, int *param3);

int ov17_02240C90(UnkStruct_ov17_0223F7E4 *param0);

int ov17_02240D04(UnkStruct_ov17_0223F7E4 *param0, int param1);

void ov17_02240E68(UnkStruct_ov17_0223F7E4 *param0, int param1);

int ov17_02240EA4(UnkStruct_ov17_0223F7E4 *param0, int param1);

void ov17_02240FC4(UnkStruct_ov17_0223F7E4 *param0, int param1)
{
    UnkStruct_ov17_02240E68 *v0;
    int v1, v2, v3;

    if (param1 == 3) {
        return;
    }

    v0 = &param0->unk_2F6;

    for (v3 = 0; v3 < 2; v3++) {
        for (v2 = 0; v2 < 3; v2++) {
            if (param1 == Unk_ov17_02253240[v3][v2]) {
                v0->unk_02 = v2;
                v0->unk_03 = v3;
                return;
            }
        }
    }
}

u32 ov17_02241004(UnkStruct_ov17_02241004 *param0, int param1, int param2, const u8 *param3)
{
    int v0, v1;
    u32 v2;

    v1 = param0->unk_02;
    v0 = param0->unk_01;

    if (gSystem.pressedKeys & PAD_KEY_UP) {
        param0->unk_01--;

        if (param0->unk_01 < 0) {
            param0->unk_01 = 0;
        }

        if (param3 != NULL) {
            while (param3[param1 * param0->unk_01 + param0->unk_02] == 0xff) {
                param0->unk_01--;

                if (param0->unk_01 < 0) {
                    param0->unk_01 = v0;
                    break;
                }
            }
        }

        v2 = PAD_KEY_UP;
    } else if (gSystem.pressedKeys & PAD_KEY_DOWN) {
        param0->unk_01++;

        if (param0->unk_01 >= param2) {
            param0->unk_01 = param2 - 1;
        }

        if (param3 != NULL) {
            while (param3[param1 * param0->unk_01 + param0->unk_02] == 0xff) {
                param0->unk_01++;

                if (param0->unk_01 >= param2) {
                    param0->unk_01 = v0;
                    break;
                }
            }
        }

        v2 = PAD_KEY_DOWN;
    } else if (gSystem.pressedKeys & PAD_KEY_LEFT) {
        param0->unk_02--;

        if (param0->unk_02 < 0) {
            param0->unk_02 = 0;
        }

        if (param3 != NULL) {
            while (param3[param1 * param0->unk_01 + param0->unk_02] == 0xff) {
                param0->unk_02--;

                if (param0->unk_02 < 0) {
                    param0->unk_02 = v1;
                    break;
                }
            }
        }

        v2 = PAD_KEY_LEFT;
    } else if (gSystem.pressedKeys & PAD_KEY_RIGHT) {
        param0->unk_02++;

        if (param0->unk_02 >= param1) {
            param0->unk_02 = param1 - 1;
        }

        if (param3 != NULL) {
            while (param3[param1 * param0->unk_01 + param0->unk_02] == 0xff) {
                param0->unk_02++;

                if (param0->unk_02 >= param1) {
                    param0->unk_02 = v1;
                    break;
                }
            }
        }

        v2 = PAD_KEY_RIGHT;
    } else if (gSystem.pressedKeys & PAD_BUTTON_A) {
        v2 = PAD_BUTTON_A;
    } else if (gSystem.pressedKeys & PAD_BUTTON_B) {
        v2 = PAD_BUTTON_B;
    } else {
        return 0;
    }

    if (param3 != NULL) {
        int v3, v4;

        v3 = param3[param1 * v0 + v1];
        v4 = param3[param1 * param0->unk_01 + param0->unk_02];

        if (v3 == v4) {
            param0->unk_02 = v1;
            param0->unk_01 = v0;
        }
    }

    if ((param0->unk_02 != v1) || (param0->unk_01 != v0)) {
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
    } else {
        if (v2 & PAD_KEY) {
            return 0;
        }
    }

    return v2;
}

void ov17_022411E4(SysTask *param0, void *param1)
{
    UnkStruct_ov17_0223F7E4 *v0 = param1;

    Bg_LoadTiles(v0->unk_04->unk_24, 4, v0->unk_2C4->pRawData, 0x6000, 0);
    Heap_Free(v0->unk_2C0);

    v0->unk_2C0 = NULL;

    SysTask_Done(param0);
}

void ov17_02241220(SysTask *param0, void *param1)
{
    UnkStruct_ov17_0223F7E4 *v0 = param1;
    const UnkStruct_ov17_02253558 *v1;
    int v2;

    v1 = &Unk_ov17_02253558[v0->unk_2C8];

    for (v2 = 0; v2 < 4; v2++) {
        if (v1->unk_04_val2[v2] == 0xffff) {
            Bg_ToggleLayer(BG_LAYER_SUB_0 + v2, 0);
        } else {
            Bg_ToggleLayer(BG_LAYER_SUB_0 + v2, 1);
        }
    }

    SysTask_Done(param0);
}

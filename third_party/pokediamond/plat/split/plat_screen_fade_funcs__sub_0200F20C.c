#include "screen_fade_funcs.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "enums.h"
#include "hardware_window.h"
#include "heap.h"
#include "screen_fade.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "notwin/screen_fade_work.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkStruct_0200FD8C;

typedef struct {
    UnkStruct_0200FD8C unk_00;
    UnkStruct_0200FD8C unk_04;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
} UnkStruct_0200F980;

typedef struct {
    const UnkStruct_0200FD8C *unk_00;
    const UnkStruct_0200FD8C *unk_04;
    u16 unk_08;
    u16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
    u16 unk_0E;
} UnkStruct_02011738;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
} UnkStruct_0200FEA4;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
} UnkStruct_0200FF30;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
} UnkStruct_0200F898;

typedef struct {
    UnkStruct_0201076C unk_00;
    const UnkStruct_0200F898 *unk_30C;
    int unk_310;
    int unk_314;
    int unk_318;
    int unk_31C;
    int unk_320;
    int unk_324;
    enum HeapID heapID;
    HardwareWindowSettings *unk_32C;
    ScreenFadeHBlanks *unk_330;
} UnkStruct_020120D4;

typedef struct {
    const UnkStruct_0200F898 *unk_00;
    u16 unk_04;
    u16 unk_06;
} UnkStruct_0200FE6C;

typedef struct {
    UnkStruct_0200F980 unk_00;
    UnkStruct_0200FE6C unk_0C;
    fx32 unk_14;
} UnkStruct_0201006C;

typedef struct {
    UnkStruct_02010EA4 unk_00;
    UnkStruct_020120D4 unk_4C;
    UnkStruct_0201006C *unk_380;
    u8 unk_384;
    u8 unk_385;
    u8 unk_386;
    u8 unk_387;
} UnkStruct_02012290;

fx32 sub_020100E0(int param0);
int sub_020100FC(int param0, int param1);
void sub_02010124(int param0, int *param1, int param2, int param3);
int sub_02010178(int param0, int param1);
int sub_02010190(int param0, int param1, int param2);
int sub_020101A0(int param0, int param1);
void sub_020101B0(UnkStruct_020101B0 *param0, UnkStruct_020101B0 *param1);
void sub_020101D4(UnkStruct_020101B0 *param0, UnkStruct_020101B0 *param1, UnkStruct_020101B0 *param2, const UnkStruct_0200FD8C *param3, const UnkStruct_0200FD8C *param4, int param5);
void sub_02010658(int param0, HardwareWindowSettings *param1, enum DSScreen screen);
void sub_0201035C(void *param0);
void sub_020105EC(UnkStruct_02010588 *param0);
void sub_020105F4(UnkStruct_02010588 *param0);
UnkStruct_02010FC0 *sub_02010604(UnkStruct_02010588 *param0, int param1);
void sub_02010624(SysTask *param0, void *param1);
void sub_0201076C(UnkStruct_0201076C *param0);
void sub_02010784(ScreenFadeHBlanks *param0, UnkStruct_0201076C *param1, u32 heapID);
void sub_0201079C(ScreenFadeHBlanks *param0, UnkStruct_0201076C *param1, u32 param2);
void sub_020107AC(SysTask *param0, void *param1);
void sub_020107D8(void *param0);
void sub_02010238(ScreenFade *param0, int param1);
BOOL sub_020102D8(ScreenFade *param0);
BOOL sub_02010318(UnkStruct_02010318 *param0);
void sub_02010CF4(ScreenFade *param0, const UnkStruct_0200F980 *param1);
BOOL sub_02010D44(ScreenFade *param0);
void sub_02010D94(ScreenFade *param0, const UnkStruct_0200F980 *param1, const UnkStruct_0200F980 *param2);
BOOL sub_02010DEC(ScreenFade *param0);
void sub_02010E48(UnkStruct_02010EA4 *param0, const UnkStruct_0200F980 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5);
BOOL sub_02010EA4(UnkStruct_02010EA4 *param0);
void sub_02010F2C(ScreenFade *param0, const UnkStruct_0200FB7C *param1);
BOOL sub_02010F64(ScreenFade *param0);
void sub_02010FC0(UnkStruct_0201109C *param0, const UnkStruct_0200FB7C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_0201109C(UnkStruct_0201109C *param0);
void sub_02011180(UnkStruct_0201109C *param0);
void sub_02011204(ScreenFade *param0, const UnkStruct_0200FC2C *param1);
BOOL sub_0201123C(ScreenFade *param0);
void sub_02011298(UnkStruct_02011360 *param0, const UnkStruct_0200FC2C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_02011360(UnkStruct_02011360 *param0);
void sub_020113B0(UnkStruct_02011360 *param0);
void sub_02011408(ScreenFade *param0, const UnkStruct_0200FD34 *param1);
BOOL sub_02011440(ScreenFade *param0);
void sub_02011494(UnkStruct_02011568 *param0, const UnkStruct_0200FD34 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_02011568(UnkStruct_02011568 *param0);
void sub_020115B8(UnkStruct_02011568 *param0);
void sub_020116A0(ScreenFade *param0, const UnkStruct_02011738 *param1);
BOOL sub_020116D8(ScreenFade *param0);
BOOL sub_0201184C(UnkStruct_0201184C *param0);
void sub_02011738(UnkStruct_0201184C *param0, const UnkStruct_02011738 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
void sub_0201189C(UnkStruct_0201184C *param0);
void sub_020118AC(UnkStruct_0201184C *param0);
void sub_02011938(UnkStruct_0201184C *param0);
void sub_020118E0(UnkStruct_02010588 *param0, UnkStruct_020101B0 *param1);
void sub_02011960(ScreenFade *param0, UnkStruct_0200FEA4 *param1);
BOOL sub_020119A0(ScreenFade *param0);
void sub_02011A00(UnkStruct_02011AFC *param0, UnkStruct_0200FEA4 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_02011AFC(UnkStruct_02011AFC *param0);
void sub_02011B54(UnkStruct_02011AFC *param0);
void sub_02011B58(UnkStruct_02011AFC *param0);
void sub_02011C7C(UnkStruct_02011C7C *param0, int param1, int param2);
void sub_02011C94(ScreenFade *param0, UnkStruct_0200FF30 *param1);
BOOL sub_02011CD4(ScreenFade *param0);
void sub_02011D34(UnkStruct_02011E04 *param0, UnkStruct_0200FF30 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_02011E04(UnkStruct_02011E04 *param0);
void sub_02011E5C(UnkStruct_02011E04 *param0);
void sub_02011E60(UnkStruct_02011E04 *param0);
void sub_02011F2C(UnkStruct_02011F2C *param0, int param1, int param2);
void sub_02011F44(ScreenFade *param0, UnkStruct_0200FE6C *param1);
BOOL sub_02011F88(ScreenFade *param0);
void sub_02011FE8(UnkStruct_020120D4 *param0, UnkStruct_0200FE6C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_020120D4(UnkStruct_020120D4 *param0);
void sub_02012134(UnkStruct_020120D4 *param0);
void sub_02012138(UnkStruct_020120D4 *param0);
void sub_02012174(const UnkStruct_0200F898 *param0, UnkStruct_02012174 *param1, int param2, int param3);
void sub_020121C4(ScreenFade *param0, UnkStruct_0201006C *param1);
BOOL sub_02012228(ScreenFade *param0);
void sub_02012290(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, int param7);
BOOL sub_02012310(UnkStruct_02012290 *param0, ScreenFade *param1);
void sub_02012384(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_020123F4(UnkStruct_02012290 *param0, ScreenFade *param1);

BOOL sub_0200F85C(ScreenFade *param0);

BOOL sub_0200F878(ScreenFade *param0);

BOOL sub_0200F898(ScreenFade *param0);

BOOL sub_0200F8D4(ScreenFade *param0);

BOOL sub_0200F90C(ScreenFade *param0);

BOOL sub_0200F948(ScreenFade *param0);

BOOL sub_0200F980(ScreenFade *param0);

BOOL sub_0200F9AC(ScreenFade *param0);

BOOL sub_0200F9D8(ScreenFade *param0);

BOOL sub_0200FA14(ScreenFade *param0);

BOOL sub_0200FA4C(ScreenFade *param0);

BOOL sub_0200FA88(ScreenFade *param0);

BOOL sub_0200FAC0(ScreenFade *param0);

BOOL sub_0200FAEC(ScreenFade *param0);

BOOL sub_0200FB18(ScreenFade *param0);

BOOL sub_0200FB4C(ScreenFade *param0);

BOOL sub_0200FB7C(ScreenFade *param0);

BOOL sub_0200FBA8(ScreenFade *param0);

BOOL sub_0200FBD4(ScreenFade *param0);

BOOL sub_0200FC00(ScreenFade *param0);

BOOL sub_0200FC2C(ScreenFade *param0);

BOOL sub_0200FC58(ScreenFade *param0);

BOOL sub_0200FC84(ScreenFade *param0);

BOOL sub_0200FCB0(ScreenFade *param0);

BOOL sub_0200FCDC(ScreenFade *param0);

BOOL sub_0200FD08(ScreenFade *param0);

BOOL sub_0200FD34(ScreenFade *param0);

BOOL sub_0200FD60(ScreenFade *param0);

BOOL sub_0200FD8C(ScreenFade *param0);

BOOL sub_0200FDE0(ScreenFade *param0);

BOOL sub_0200FE30(ScreenFade *param0);

BOOL sub_0200FE6C(ScreenFade *param0);

BOOL sub_0200FEA4(ScreenFade *param0);

BOOL sub_0200FEEC(ScreenFade *param0);

BOOL sub_0200FF30(ScreenFade *param0);

BOOL sub_0200FF78(ScreenFade *param0);

BOOL sub_0200FFBC(ScreenFade *param0);

BOOL sub_0200FFE8(ScreenFade *param0);

BOOL sub_02010014(ScreenFade *param0);

BOOL sub_02010040(ScreenFade *param0);

BOOL sub_0201006C(ScreenFade *param0);

BOOL sub_020100A8(ScreenFade *param0);

fx32 sub_020100E0(int param0);

int sub_020100FC(int param0, int param1);

void sub_02010124(int param0, int *param1, int param2, int param3);

int sub_02010178(int param0, int param1);

int sub_02010190(int param0, int param1, int param2);

int sub_020101A0(int param0, int param1);

void sub_020101B0(UnkStruct_020101B0 *param0, UnkStruct_020101B0 *param1);

void sub_020101D4(UnkStruct_020101B0 *param0, UnkStruct_020101B0 *param1, UnkStruct_020101B0 *param2, const UnkStruct_0200FD8C *param3, const UnkStruct_0200FD8C *param4, int param5);

void sub_02010238(ScreenFade *param0, int param1)
{
    int v0, v1;
    UnkStruct_02010318 *v2;

    param0->data = Heap_Alloc(param0->heapID, sizeof(UnkStruct_02010318));
    memset(param0->data, 0, sizeof(UnkStruct_02010318));
    v2 = param0->data;

    if (param1 == 0) {
        if (param0->color == 0x7fff) {
            v0 = 16;
            v1 = 0;
        } else if (param0->color == 0x0) {
            v0 = -16;
            v1 = 0;
        } else {
            v0 = -16;
            v1 = 0;

            GF_ASSERT(FALSE);
        }
    } else {
        if (param0->color == 0x7fff) {
            v0 = 0;
            v1 = 16;
        } else if (param0->color == 0x0) {
            v0 = 0;
            v1 = -16;
        } else {
            v0 = 0;
            v1 = -16;

            GF_ASSERT(FALSE);
        }
    }

    SetScreenMasterBrightness(param0->screen, v0);

    v2->unk_00 = param0->steps;
    v2->unk_04 = param0->framesPerStep;
    v2->unk_08 = 0;
    v2->unk_0C = v0 * 128;
    v2->unk_10 = v1 * 128;
    v2->unk_14 = sub_02010190(v0, v1, param0->steps);
    v2->screen = param0->screen;

    param0->state++;
}

BOOL sub_020102D8(ScreenFade *param0)
{
    UnkStruct_02010318 *v0 = param0->data;
    BOOL v1;
    BOOL v2 = 0;

    switch (param0->state) {
    case 1:
        v1 = sub_02010318(v0);

        if (v1 == 1) {
            param0->state++;
        }
        break;
    case 2:
        Heap_Free(param0->data);
        param0->data = NULL;
        param0->state++;
        v2 = 1;
        break;
    case 3:
        v2 = 1;
        break;
    default:
        break;
    }

    return v2;
}

BOOL sub_02010318(UnkStruct_02010318 *param0)
{
    BOOL v0 = 0;

    param0->unk_08++;

    if (param0->unk_08 >= param0->unk_04) {
        param0->unk_08 = 0;

        if ((param0->unk_00 - 1) > 0) {
            param0->unk_00--;

            param0->unk_0C += param0->unk_14;
        } else {
            param0->unk_0C = param0->unk_10;
            v0 = 1;
        }

        SetScreenMasterBrightness(param0->screen, param0->unk_0C / 128);
    }

    return v0;
}

static inline void inline_0201035C_sub(int param0, int param1, int param2, int param3, int param4, enum DSScreen screen)
{
    if (param4 == 0) {
        if (screen == DS_SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd0Position(param0, param1, param2, param3);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd0Position(param0, param1, param2, param3);
            }
        }
    } else {
        if (screen == DS_SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd1Position(param0, param1, param2, param3);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd1Position(param0, param1, param2, param3);
            }
        }
    }
}

static inline void inline_0201035C(UnkStruct_02010588 *param0, int param1, int param2)
{
    UnkStruct_02010FC0 *v0 = sub_02010604(param0, param2);
    inline_0201035C_sub(v0->unk_00[0][param1], 0, v0->unk_00[1][param1], 192, v0->unk_600, param0->screen);
}

void sub_0201035C(void *param0)
{
    UnkStruct_02010588 *v0 = (UnkStruct_02010588 *)param0;
    int v1;
    int v2;

    GF_ASSERT(param0);

    v1 = GX_GetVCount();

    if (v1 < 192) {
        v1++;

        if (v1 > 191) {
            v1 -= 192;
        }

        if (v0->unk_04 == 1) {
            inline_0201035C(v0, v1, 0);
        } else {
            inline_0201035C(v0, v1, 0);
            inline_0201035C(v0, v1, 1);
        }
    }
}

void sub_02010588(UnkStruct_02010588 *param0, int param1, enum DSScreen screen, enum HeapID heapID)
{
    switch (param1) {
    case 0:
    case 1:
        param0->unk_00 = Heap_Alloc(heapID, sizeof(UnkStruct_02010FC0));
        param0->unk_04 = 1;
        param0->screen = screen;
        param0->unk_00->unk_600 = param1;
        break;
    case 2: {
        int v0;

        param0->unk_00 = Heap_Alloc(heapID, sizeof(UnkStruct_02010FC0) * 2);
        param0->unk_04 = 2;
        param0->screen = screen;

        for (v0 = 0; v0 < 2; v0++) {
            param0->unk_00[v0].unk_600 = v0;
        }
    } break;
    default:
        break;
    }
}

void sub_020105EC(UnkStruct_02010588 *param0)
{
    sub_020105F4(param0);
}

void sub_020105F4(UnkStruct_02010588 *param0)
{
    Heap_Free(param0->unk_00);
    param0->unk_00 = NULL;
}

UnkStruct_02010FC0 *sub_02010604(UnkStruct_02010588 *param0, int param1)
{
    GF_ASSERT(param0->unk_04 > param1);
    return param0->unk_00 + param1;
}

void sub_02010624(SysTask *param0, void *param1)
{
    UnkStruct_02010588 *v0 = (UnkStruct_02010588 *)param1;
    UnkStruct_02010FC0 *v1;
    int v2;

    for (v2 = 0; v2 < v0->unk_04; v2++) {
        v1 = sub_02010604(v0, v2);
        memcpy(v1->unk_00, v1->unk_300, sizeof(short) * 2 * 192);
    }

    SysTask_Done(param0);
}

void sub_02010658(int param0, HardwareWindowSettings *param1, enum DSScreen screen)
{
    if (param0 == 0) {
        RequestVisibleHardwareWindows(param1, GX_WNDMASK_NONE, screen);
    } else {
        RequestVisibleHardwareWindows(param1, GX_WNDMASK_W0, screen);
        RequestHardwareWindowMaskInsidePlane(param1, GX_BLEND_ALL, 0, 0, screen);
        RequestHardwareWindowDimensions(param1, 0, 0, 0, 0, 0, screen);
        RequestHardwareWindowMaskOutsidePlane(param1, GX_BLEND_PLANEMASK_BD, 0, screen);
    }
}

void sub_020106A8(HardwareWindowSettings *param0, int param1, int param2, int param3, enum DSScreen screen, int param5, int param6, int param7, int param8, int param9)
{
    if (param9 == 0) {
        SetHardwareWindowMaskInsidePlane(param1, 0, param3, screen);
        SetHardwareWindowMaskOutsidePlane(param2, 0, screen);
        SetHardwareWindowDimensions(param5, param6, param7, param8, param3, screen);
    } else {
        RequestHardwareWindowMaskInsidePlane(param0, param1, 0, param3, screen);
        RequestHardwareWindowMaskOutsidePlane(param0, param2, 0, screen);
        RequestHardwareWindowDimensions(param0, param5, param6, param7, param8, param3, screen);
    }
}

void sub_02010710(HardwareWindowSettings *param0, int param1, enum DSScreen screen, int param3)
{
    if (param3 == 0) {
        SetVisibleHardwareWindows(param1, screen);
    } else {
        RequestVisibleHardwareWindows(param0, param1, screen);
    }
}

void sub_02010728(UnkStruct_0201076C *param0, enum DSScreen screen, int param2, int param3, int param4)
{
    memset(param0, 0, sizeof(UnkStruct_0201076C));

    if (param2 == 1) {
        param0->unk_00[0].unk_180 = param3;
        param0->unk_308 = param2;
        param0->screen = screen;
    } else {
        param0->unk_00[0].unk_180 = param3;
        param0->unk_00[1].unk_180 = param4;
        param0->unk_308 = param2;
        param0->screen = screen;
    }
}

void sub_0201076C(UnkStruct_0201076C *param0)
{
    SysTask_ExecuteAfterVBlank(sub_020107AC, param0, 1023);
}

void sub_02010784(ScreenFadeHBlanks *param0, UnkStruct_0201076C *param1, u32 heapID)
{
    RequestEnableScreenHBlank(param0, param1, sub_020107D8, param1->screen, heapID);
}

void sub_0201079C(ScreenFadeHBlanks *param0, UnkStruct_0201076C *param1, u32 heapID)
{
    RequestDisableScreenHBlank(param0, param1->screen, heapID);
}

void sub_020107AC(SysTask *param0, void *param1)
{
    UnkStruct_0201076C *v0 = param1;
    int v1;

    for (v1 = 0; v1 < 2; v1++) {
        memcpy(v0->unk_00[v1].unk_C0, v0->unk_00[v1].unk_00, sizeof(u8) * 192);
    }

    SysTask_Done(param0);
}

static inline void inline_020107D8_sub(int param0, BOOL param1, enum DSScreen screen)
{
    if (screen == DS_SCREEN_MAIN) {
        if (GX_IsHBlank()) {
            G2_SetWndOutsidePlane(param0, param1);
        }
    } else {
        if (GX_IsHBlank()) {
            G2S_SetWndOutsidePlane(param0, param1);
        }
    }
}

static inline void inline_020107D8_sub_1(int param0, BOOL param1, int param4, enum DSScreen screen)
{
    if (param4 == 0) {
        if (screen == DS_SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd0InsidePlane(param0, param1);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd0InsidePlane(param0, param1);
            }
        }
    } else {
        if (screen == DS_SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd1InsidePlane(param0, param1);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd1InsidePlane(param0, param1);
            }
        }
    }
}

static inline void inline_020107D8(UnkStruct_0201076C *param0, int param1, int param2)
{
    UnkStruct_02012174 *v0 = &param0->unk_00[param2];

    if (v0->unk_C0[param1] == 0) {
        inline_020107D8_sub(GX_BLEND_ALL, 1, param0->screen);
        inline_020107D8_sub_1(GX_BLEND_PLANEMASK_BD, 1, v0->unk_180, param0->screen);
    } else {
        inline_020107D8_sub(GX_BLEND_PLANEMASK_BD, 1, param0->screen);
        inline_020107D8_sub_1(GX_BLEND_ALL, 1, v0->unk_180, param0->screen);
    }
}

void sub_020107D8(void *param0);

void sub_02010CF4(ScreenFade *param0, const UnkStruct_0200F980 *param1);

BOOL sub_02010D44(ScreenFade *param0);

void sub_02010D94(ScreenFade *param0, const UnkStruct_0200F980 *param1, const UnkStruct_0200F980 *param2);

BOOL sub_02010DEC(ScreenFade *param0);

void sub_02010E48(UnkStruct_02010EA4 *param0, const UnkStruct_0200F980 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5);

BOOL sub_02010EA4(UnkStruct_02010EA4 *param0);

void sub_02010F2C(ScreenFade *param0, const UnkStruct_0200FB7C *param1);

BOOL sub_02010F64(ScreenFade *param0);

void sub_02010FC0(UnkStruct_0201109C *param0, const UnkStruct_0200FB7C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_0201109C(UnkStruct_0201109C *param0);

void sub_020110EC(int param0, int param1, int param2, int param3, int *param4, int *param5);

void sub_02011180(UnkStruct_0201109C *param0);

void sub_02011204(ScreenFade *param0, const UnkStruct_0200FC2C *param1);

BOOL sub_0201123C(ScreenFade *param0);

void sub_02011298(UnkStruct_02011360 *param0, const UnkStruct_0200FC2C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_02011360(UnkStruct_02011360 *param0);

void sub_020113B0(UnkStruct_02011360 *param0);

void sub_02011408(ScreenFade *param0, const UnkStruct_0200FD34 *param1);

BOOL sub_02011440(ScreenFade *param0);

void sub_02011494(UnkStruct_02011568 *param0, const UnkStruct_0200FD34 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_02011568(UnkStruct_02011568 *param0);

void sub_020115B8(UnkStruct_02011568 *param0);

void sub_020116A0(ScreenFade *param0, const UnkStruct_02011738 *param1);

BOOL sub_020116D8(ScreenFade *param0);

void sub_02011738(UnkStruct_0201184C *param0, const UnkStruct_02011738 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_0201184C(UnkStruct_0201184C *param0);

void sub_0201189C(UnkStruct_0201184C *param0);

void sub_020118AC(UnkStruct_0201184C *param0);

void sub_020118E0(UnkStruct_02010588 *param0, UnkStruct_020101B0 *param1);

void sub_02011938(UnkStruct_0201184C *param0);

void sub_02011960(ScreenFade *param0, UnkStruct_0200FEA4 *param1);

BOOL sub_020119A0(ScreenFade *param0);

void sub_02011A00(UnkStruct_02011AFC *param0, UnkStruct_0200FEA4 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_02011AFC(UnkStruct_02011AFC *param0);

void sub_02011B54(UnkStruct_02011AFC *param0);

void sub_02011B58(UnkStruct_02011AFC *param0);

void sub_02011C7C(UnkStruct_02011C7C *param0, int param1, int param2);

void sub_02011C94(ScreenFade *param0, UnkStruct_0200FF30 *param1);

BOOL sub_02011CD4(ScreenFade *param0);

void sub_02011D34(UnkStruct_02011E04 *param0, UnkStruct_0200FF30 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_02011E04(UnkStruct_02011E04 *param0);

void sub_02011E5C(UnkStruct_02011E04 *param0);

void sub_02011E60(UnkStruct_02011E04 *param0);

void sub_02011F2C(UnkStruct_02011F2C *param0, int param1, int param2);

void sub_02011F44(ScreenFade *param0, UnkStruct_0200FE6C *param1);

BOOL sub_02011F88(ScreenFade *param0);

void sub_02011FE8(UnkStruct_020120D4 *param0, UnkStruct_0200FE6C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_020120D4(UnkStruct_020120D4 *param0);

void sub_02012134(UnkStruct_020120D4 *param0);

void sub_02012138(UnkStruct_020120D4 *param0);

void sub_02012174(const UnkStruct_0200F898 *param0, UnkStruct_02012174 *param1, int param2, int param3);

void sub_020121C4(ScreenFade *param0, UnkStruct_0201006C *param1);

BOOL sub_02012228(ScreenFade *param0);

void sub_02012290(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, int param7);

BOOL sub_02012310(UnkStruct_02012290 *param0, ScreenFade *param1);

void sub_02012384(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_020123F4(UnkStruct_02012290 *param0, ScreenFade *param1);

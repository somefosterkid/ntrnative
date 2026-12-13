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
    UnkStruct_0200FD8C_DP unk_00;
    UnkStruct_0200FD8C_DP unk_04;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
} UnkStruct_0200F980;

typedef struct {
    const UnkStruct_0200FD8C_DP *unk_00;
    const UnkStruct_0200FD8C_DP *unk_04;
    u16 unk_08;
    u16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
    u16 unk_0E;
} UnkStruct_02011738;

typedef struct {
    UnkStruct_0201076C unk_00;
    const UnkStruct_0200F898_DP *unk_30C;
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
    UnkStruct_0200F980 unk_00;
    UnkStruct_0200FE6C_DP unk_0C;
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
void sub_020101D4(UnkStruct_020101B0 *param0, UnkStruct_020101B0 *param1, UnkStruct_020101B0 *param2, const UnkStruct_0200FD8C_DP *param3, const UnkStruct_0200FD8C_DP *param4, int param5);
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
BOOL sub_0200FE90(UnkStruct_02010EA4 *param0);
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
void sub_02011960(ScreenFade *param0, UnkStruct_0200FEA4_DP *param1);
BOOL sub_020119A0(ScreenFade *param0);
void sub_02011A00(UnkStruct_02011AFC *param0, UnkStruct_0200FEA4_DP *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_02011AFC(UnkStruct_02011AFC *param0);
void sub_02011B54(UnkStruct_02011AFC *param0);
void sub_02011B58(UnkStruct_02011AFC *param0);
void sub_02011C7C(UnkStruct_02011C7C *param0, int param1, int param2);
void sub_02011C94(ScreenFade *param0, UnkStruct_0200FF30_DP *param1);
BOOL sub_02011CD4(ScreenFade *param0);
void sub_02011D34(UnkStruct_02011E04 *param0, UnkStruct_0200FF30_DP *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_02011E04(UnkStruct_02011E04 *param0);
void sub_02011E5C(UnkStruct_02011E04 *param0);
void sub_02011E60(UnkStruct_02011E04 *param0);
void sub_02011F2C(UnkStruct_02011F2C *param0, int param1, int param2);
void sub_02011F44(ScreenFade *param0, UnkStruct_0200FE6C_DP *param1);
BOOL sub_02011F88(ScreenFade *param0);
void sub_02011FE8(UnkStruct_020120D4 *param0, UnkStruct_0200FE6C_DP *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_020110BC(UnkStruct_020120D4 *param0);
void sub_02012134(UnkStruct_020120D4 *param0);
void sub_02012138(UnkStruct_020120D4 *param0);
void sub_02012174(const UnkStruct_0200F898_DP *param0, UnkStruct_02012174 *param1, int param2, int param3);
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

void sub_020101D4(UnkStruct_020101B0 *param0, UnkStruct_020101B0 *param1, UnkStruct_020101B0 *param2, const UnkStruct_0200FD8C_DP *param3, const UnkStruct_0200FD8C_DP *param4, int param5);

void sub_02010238(ScreenFade *param0, int param1);

BOOL sub_020102D8(ScreenFade *param0);

BOOL sub_02010318(UnkStruct_02010318 *param0);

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

void sub_0201035C(void *param0);

void sub_02010588(UnkStruct_02010588 *param0, int param1, enum DSScreen screen, enum HeapID heapID);

void sub_020105EC(UnkStruct_02010588 *param0);

void sub_020105F4(UnkStruct_02010588 *param0);

UnkStruct_02010FC0 *sub_02010604(UnkStruct_02010588 *param0, int param1);

void sub_02010624(SysTask *param0, void *param1);

void sub_02010658(int param0, HardwareWindowSettings *param1, enum DSScreen screen);

void sub_020106A8(HardwareWindowSettings *param0, int param1, int param2, int param3, enum DSScreen screen, int param5, int param6, int param7, int param8, int param9);

void sub_0200F6E4(HardwareWindowSettings *param0, int param1, enum DSScreen screen, int param3);

void sub_02010728(UnkStruct_0201076C *param0, enum DSScreen screen, int param2, int param3, int param4);

void sub_0201076C(UnkStruct_0201076C *param0);

void sub_02010784(ScreenFadeHBlanks *param0, UnkStruct_0201076C *param1, u32 heapID);

void sub_0201079C(ScreenFadeHBlanks *param0, UnkStruct_0201076C *param1, u32 heapID);

void sub_020107AC(SysTask *param0, void *param1);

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

BOOL sub_0200FE90(UnkStruct_02010EA4 *param0);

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

void sub_02011960(ScreenFade *param0, UnkStruct_0200FEA4_DP *param1);

BOOL sub_020119A0(ScreenFade *param0);

void sub_02011A00(UnkStruct_02011AFC *param0, UnkStruct_0200FEA4_DP *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_02011AFC(UnkStruct_02011AFC *param0);

void sub_02011B54(UnkStruct_02011AFC *param0);

void sub_02011B58(UnkStruct_02011AFC *param0);

void sub_02011C7C(UnkStruct_02011C7C *param0, int param1, int param2);

void sub_02011C94(ScreenFade *param0, UnkStruct_0200FF30_DP *param1);

BOOL sub_02011CD4(ScreenFade *param0);

void sub_02011D34(UnkStruct_02011E04 *param0, UnkStruct_0200FF30_DP *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_02011E04(UnkStruct_02011E04 *param0);

void sub_02011E5C(UnkStruct_02011E04 *param0);

void sub_02011E60(UnkStruct_02011E04 *param0);

void sub_02011F2C(UnkStruct_02011F2C *param0, int param1, int param2);

void sub_02011F44(ScreenFade *param0, UnkStruct_0200FE6C_DP *param1);

BOOL sub_02011F88(ScreenFade *param0);

void sub_02011FE8(UnkStruct_020120D4 *param0, UnkStruct_0200FE6C_DP *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_020110BC(UnkStruct_020120D4 *param0);

void sub_02012134(UnkStruct_020120D4 *param0);

void sub_02012138(UnkStruct_020120D4 *param0);

void sub_02012174(const UnkStruct_0200F898_DP *param0, UnkStruct_02012174 *param1, int param2, int param3);

void sub_020121C4(ScreenFade *param0, UnkStruct_0201006C *param1);

BOOL sub_02012228(ScreenFade *param0);

void sub_02012290(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, int param7);

BOOL sub_02012310(UnkStruct_02012290 *param0, ScreenFade *param1);

void sub_02012384(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);

BOOL sub_020123F4(UnkStruct_02012290 *param0, ScreenFade *param1);

void sub_02010D1C(UnkStruct_02011E04 *param0, UnkStruct_0200FF30_DP *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
void sub_02010FD0(UnkStruct_020120D4 *param0, UnkStruct_0200FE6C_DP *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
void sub_02011120(UnkStruct_020120D4 *param0);
void sub_0201115C(const UnkStruct_0200F898_DP *param0, UnkStruct_02012174 *param1, int param2, int param3);
void sub_020111AC(ScreenFade *param0, UnkStruct_0201006C *param1);
void sub_0201127C(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, int param7);
BOOL sub_02011308(UnkStruct_02012290 *param0, ScreenFade *param1);
void sub_0201137C(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
BOOL sub_020113EC(UnkStruct_02012290 *param0, ScreenFade *param1);

void sub_0201127C(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, int param7)
{
    int v0 = FX_Mul(param2 * FX32_ONE, param1->unk_14) >> FX32_SHIFT;

    param0->unk_384 = param2 - v0;
    param0->unk_380 = param1;
    param0->unk_386 = param1->unk_00.unk_0B;

    sub_02010E48(&param0->unk_00, &param1->unk_00, v0, param3, screen, param5);

    if (param1->unk_00.unk_08 == 0) {
        sub_0200F6E4(param5, GX_WNDMASK_W0, screen, param1->unk_00.unk_0B);
    } else {
        sub_0200F6E4(param5, GX_WNDMASK_W1, screen, param1->unk_00.unk_0B);
    }

    param0->unk_385 = 0;
}

BOOL sub_02011308(UnkStruct_02012290 *param0, ScreenFade *param1)
{
    BOOL v0;
    BOOL v1 = 0;

    switch (param0->unk_385) {
    case 0:
        v0 = sub_0200FE90(&param0->unk_00);

        if (v0 == 1) {
            param0->unk_385++;

            sub_02010FD0(&param0->unk_4C, &param0->unk_380->unk_0C, param0->unk_384, param1->framesPerStep, param1->screen, param1->hwSettings, param1->hblanks, param1->heapID);
        }
        break;
    case 1:
        v0 = sub_020110BC(&param0->unk_4C);

        if (v0 == 1) {
            v1 = 1;
            param0->unk_385++;
        }
        break;
    case 2:
        v1 = 1;
        break;
    }

    return v1;
}

void sub_0201137C(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID)
{
    int v0;

    param0->unk_384 = FX_Mul(param2 * FX32_ONE, param1->unk_14) >> FX32_SHIFT;

    v0 = param2 - param0->unk_384;

    param0->unk_380 = param1;
    param0->unk_386 = param1->unk_00.unk_0B;

    sub_02010FD0(&param0->unk_4C, &param0->unk_380->unk_0C, v0, param3, screen, param5, param6, heapID);

    param0->unk_385 = 0;
}

BOOL sub_020113EC(UnkStruct_02012290 *param0, ScreenFade *param1)
{
    BOOL v0;
    BOOL v1 = 0;

    switch (param0->unk_385) {
    case 0:
        v0 = sub_020110BC(&param0->unk_4C);

        if (v0 == 1) {
            param0->unk_385++;
            sub_02010E48(&param0->unk_00, &param0->unk_380->unk_00, param0->unk_384, param1->framesPerStep, param1->screen, param1->hwSettings);

            if (param0->unk_380->unk_00.unk_08 == 0) {
                sub_0200F6E4(param1->hwSettings, GX_WNDMASK_W0, param1->screen, param0->unk_380->unk_00.unk_0B);
            } else {
                sub_0200F6E4(param1->hwSettings, GX_WNDMASK_W1, param1->screen, param0->unk_380->unk_00.unk_0B);
            }
        }
        break;
    case 1:
        v0 = sub_0200FE90(&param0->unk_00);

        if (v0 == 1) {
            v1 = 1;
            param0->unk_385++;
        }
        break;
    case 2:
        v1 = 1;
        break;
    }

    return v1;
}

#include "overlay017/ov17_0224CFB8.h"

#include <nitro.h>
#include <string.h>

#include "overlay017/ov17_0223DAD0.h"
#include "overlay017/ov17_022492DC.h"
#include "overlay017/ov17_0224A0FC.h"
#include "overlay017/ov17_0224E930.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/struct_ov17_0223F03C.h"
#include "overlay017/struct_ov17_02243C28.h"
#include "overlay017/struct_ov17_02243C80.h"
#include "overlay017/struct_ov17_0224C0C0.h"
#include "overlay017/struct_ov17_0224D078.h"
#include "overlay017/struct_ov17_0224D240.h"
#include "overlay017/struct_ov17_0224D41C.h"
#include "overlay017/struct_ov17_0224D69C.h"
#include "overlay017/struct_ov17_0224D710.h"
#include "overlay017/struct_ov17_0224DC1C.h"
#include "overlay017/struct_ov17_0224DD90.h"
#include "overlay017/struct_ov17_0224DF54.h"
#include "overlay017/struct_ov17_0224DF54_sub1.h"
#include "overlay017/struct_ov17_0224DF54_sub2.h"
#include "overlay017/struct_ov17_0224DFF8.h"
#include "overlay017/struct_ov17_0224E1F4.h"
#include "overlay017/struct_ov17_0224E4A8.h"
#include "overlay017/struct_ov17_0224E584.h"
#include "overlay017/struct_ov17_0224E6C8.h"
#include "overlay017/struct_ov17_0224E86C.h"
#include "overlay017/struct_ov17_0224EDE0.h"
#include "overlay017/struct_ov17_0224F30C.h"
#include "overlay017/struct_ov17_0224F3D8.h"
#include "overlay017/struct_ov17_022539E4.h"
#include "overlay022/ov22_0225AF8C.h"

#include "bg_window.h"
#include "communication_system.h"
#include "heap.h"
#include "palette.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_02094EDC.h"

static int ov17_0224CFF8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224D00C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224D01C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);
static int ov17_0224D020(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224D034(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224D078(SysTask *param0, void *param1);
static int ov17_0224D1D4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224D1E8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224D240(SysTask *param0, void *param1);
static int ov17_0224DF88(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224DF9C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224DFF8(SysTask *param0, void *param1);
static void ov17_0224E1F4(SysTask *param0, void *param1);
static int ov17_0224D544(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224D558(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224D710(SysTask *param0, void *param1);
static void ov17_0224DF84(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);
static int ov17_0224D4EC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224D500(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
int ov17_0224DC1C(UnkStruct_ov17_0224DC1C *param0, int *param1, int param2, int param3);
static UnkStruct_ov17_0224D69C *ov17_0224D668(UnkStruct_ov17_0224DF54 *param0, int param1);
static void ov17_0224D69C(UnkStruct_ov17_0224D69C *param0);
static void ov17_0224D6CC(SysTask *param0, void *param1);
static int ov17_0224E43C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224E450(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224E4A8(SysTask *param0, void *param1);
static int ov17_0224E518(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224E52C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224E584(SysTask *param0, void *param1);
static int ov17_0224E648(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224E65C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224E6C8(SysTask *param0, void *param1);
static int ov17_0224E77C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224E790(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static int ov17_0224E7B4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224E7C8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static int ov17_0224D3C4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224D3D8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224D41C(SysTask *param0, void *param1);
static void ov17_0224DF54(UnkStruct_ov17_0224DF54 *param0);
static int ov17_0224E800(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224E814(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224E86C(SysTask *param0, void *param1);

extern const UnkStruct_ov17_022539E4 Unk_ov17_022549E4[13];

extern __attribute__((aligned(4))) const s8 Unk_ov17_022549C4[5];

extern __attribute__((aligned(4))) const u16 Unk_ov17_022549CC[12];

void ov17_0224CFB8(UnkStruct_ov17_0224DF54 *param0);

int ov17_0224CFF8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224D00C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224D01C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);

int ov17_0224D020(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224D034(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224D078(SysTask *param0, void *param1);

int ov17_0224D1D4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224D1E8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224D240(SysTask *param0, void *param1);

int ov17_0224D3C4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224D3D8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224D41C(SysTask *param0, void *param1);

int ov17_0224D4EC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224D500(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_0224D544(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224D558(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

UnkStruct_ov17_0224D69C *ov17_0224D668(UnkStruct_ov17_0224DF54 *param0, int param1);

void ov17_0224D69C(UnkStruct_ov17_0224D69C *param0);

void ov17_0224D6B0(UnkStruct_ov17_0224D69C *param0, const UnkStruct_ov17_0224EDE0 *param1);

void ov17_0224D6CC(SysTask *param0, void *param1);

void ov17_0224D710(SysTask *param0, void *param1);

int ov17_0224DC1C(UnkStruct_ov17_0224DC1C *param0, int *param1, int param2, int param3)
{
    int v0 = 0;
    *param1 = 0xffffffff;

    if ((param2 == 0) && (param0->unk_05 > 0)) {
        param0->unk_05--;

        if (param0->unk_05 == 0) {
            ov17_0224A0E0(param0->unk_00->unk_1074, 0x0, 0);
        }
    }

    switch (param0->unk_04) {
    case 0:
        if ((param2 == 0) && (param3 == 0)) {
            param0->unk_05 = 0;

            ov17_0224A0E0(param0->unk_00->unk_1074, 0x0, 0);
            param0->unk_04++;
        } else {
            v0 = 1;
        }
        break;
    case 1:
        if ((param2 == 1) || (param0->unk_05 > 0)) {
            v0 = 1;
            break;
        }

        *param1 = ov17_02249760(param0->unk_00->unk_1074);

        if (*param1 != 0xffffffff) {
            param0->unk_05 = param0->unk_00->unk_A3C.unk_18 / 10000;
            param0->unk_05 -= 2;
            param0->unk_04++;
        } else {
            v0 = 1;
        }
        break;
    case 2:
        if (ov17_02249804(param0->unk_00->unk_1074) == 1) {
            if (param0->unk_05 > 0) {
                ov17_0224A0E0(param0->unk_00->unk_1074, 0x0, 6);
            }

            param0->unk_04 = 1;
        }
        break;
    }

    if ((param3 == 1) && (v0 == 1)) {
        if (ov17_02249814(param0->unk_00->unk_1074) != 0) {
            ov17_0224A0E0(param0->unk_00->unk_1074, 0x0, 6);
            param0->unk_04 = 0;
        }
    }

    return v0;
}

int ov17_0224DD28(int param0);

int ov17_0224DD5C(int param0);

void ov17_0224DD90(int param0, const UnkStruct_ov17_0224DD90 *param1, u8 *param2, u8 *param3);

void ov17_0224DDE4(u32 param0, u32 param1, u32 *param2, u32 *param3);

void ov17_0224DE54(int param0, int param1, u32 param2, u32 param3, const UnkStruct_ov17_0224DD90 *param4, UnkStruct_ov17_0224EDE0 *param5, const UnkStruct_ov17_0224EDE0 *param6, int param7, int param8, int param9, int param10);

void ov17_0224DF54(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224DF84(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);

int ov17_0224DF88(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224DF9C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224DFF8(SysTask *param0, void *param1);

void ov17_0224E1F4(SysTask *param0, void *param1);

int ov17_0224E43C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224E450(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224E4A8(SysTask *param0, void *param1);

int ov17_0224E518(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224E52C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224E584(SysTask *param0, void *param1);

int ov17_0224E648(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224E65C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224E6C8(SysTask *param0, void *param1);

int ov17_0224E77C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224E790(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_0224E7B4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224E7C8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_0224E800(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224E814(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224E86C(SysTask *param0, void *param1);

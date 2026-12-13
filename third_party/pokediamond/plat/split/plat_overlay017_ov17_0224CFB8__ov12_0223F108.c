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

int ov17_0224CFF8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0224D00C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224D01C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);
int ov17_0224D020(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0224D034(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224D078(SysTask *param0, void *param1);
int ov17_0224D1D4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0224D1E8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224D240(SysTask *param0, void *param1);
int ov17_0224DF88(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0224DF9C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224DFF8(SysTask *param0, void *param1);
void ov17_0224E1F4(SysTask *param0, void *param1);
int ov17_0224D544(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0224D558(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224D710(SysTask *param0, void *param1);
void ov17_0224DF84(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);
int ov17_0224D4EC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0224D500(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
int ov17_0224DC1C(UnkStruct_ov17_0224DC1C *param0, int *param1, int param2, int param3);
UnkStruct_ov17_0224D69C *ov17_0224D668(UnkStruct_ov17_0224DF54 *param0, int param1);
void ov17_0224D69C(UnkStruct_ov17_0224D69C *param0);
void ov17_0224D6CC(SysTask *param0, void *param1);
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
int ov17_0224D3C4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0224D3D8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224D41C(SysTask *param0, void *param1);
void ov17_0224DF54(UnkStruct_ov17_0224DF54 *param0);
int ov17_0224E800(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0224E814(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224E86C(SysTask *param0, void *param1);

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

void ov17_0224D240(SysTask *param0, void *param1)
{
    UnkStruct_ov17_0224D240 *v0 = param1;

    switch (v0->unk_10) {
    case 0:
        if (v0->unk_14 > 0) {
            v0->unk_14--;
            break;
        }

        if (v0->unk_13 > 0) {
            v0->unk_13--;
            break;
        }

        v0->unk_13 = 1;

        {
            u16 *v1, *v2;
            int v3, v4, v5, v6, v7;
            int v8;

            v1 = Bg_GetTilemapBuffer(v0->unk_00->unk_14.unk_60, 2);

            for (v4 = 0; v4 < 4; v4++) {
                v8 = Unk_ov17_022549C4[NELEMS(Unk_ov17_022549C4) - 1 - v0->unk_11];

                if (v8 + v4 < 0) {
                    continue;
                }

                v2 = &v1[32 * (v8 + v4)];
                v7 = Unk_ov17_022549CC[NELEMS(Unk_ov17_022549CC) - 1 - v0->unk_12] + 32 * v4;
                v5 = 0;

                for (v6 = 0; v6 < 32 / 8; v6++) {
                    for (v3 = 0; v3 < 8; v3++) {
                        v2[v5 + v3] &= 0xfc00;
                        v2[v5 + v3] |= v7 + v3;
                    }

                    v5 += 8;
                }
            }

            {
                if ((v0->unk_11 > 0) && (v0->unk_12 == 0)) {
                    v8 = Unk_ov17_022549C4[NELEMS(Unk_ov17_022549C4) - 1 - v0->unk_11 + 1];
                    v8 += 4 - 1;
                    v2 = &v1[v8 * 32];

                    for (v6 = 0; v6 < 32; v6++) {
                        v2[v6] &= 0xfc00;
                        v2[v6] |= 0x200 + (v6 % 8);
                    }
                }
            }

            Bg_ScheduleTilemapTransfer(v0->unk_00->unk_14.unk_60, 2);
        }

        v0->unk_12++;

        if (v0->unk_12 >= NELEMS(Unk_ov17_022549CC)) {
            v0->unk_12 = 0;
            v0->unk_11++;
            v0->unk_14 = 0;

            if (v0->unk_11 >= NELEMS(Unk_ov17_022549C4)) {
                v0->unk_10++;
            }
        }
        break;
    default:
        ov17_0224F26C(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_0224D3C4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_0224DF54 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, NULL, 0);
    return v1;
}

void ov17_0224D3D8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_0224DF54 *v0 = param1;
    UnkStruct_ov17_0224D41C *v1 = Heap_Alloc(HEAP_ID_23, sizeof(UnkStruct_ov17_0224D41C));
    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_0224D41C));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;
    v1->unk_0C = param0;

    SysTask_Start(ov17_0224D41C, v1, 30000);
}

void ov17_0224D41C(SysTask *param0, void *param1)
{
    UnkStruct_ov17_0224D41C *v0 = param1;

    switch (v0->unk_10) {
    case 0:
        Sound_StopBGM(1135, 30);
        v0->unk_10++;
        break;
    case 1:
        if (Sound_IsFadeActive() == FALSE) {
            v0->unk_10++;
        }
        break;
    case 2:
        G2_BlendNone();
        ov17_0224C84C();
        ov17_0224ABDC(&v0->unk_00->unk_14, 1);
        Sound_PlayEffect(SEQ_SE_DP_CON_019_sseq);
        v0->unk_10++;
        break;
    case 3:
        v0->unk_12++;

        if (v0->unk_12 > 30) {
            v0->unk_12 = 0;
            v0->unk_10++;
        }
        break;
    case 4:
        ov17_0224C6B0(v0->unk_00, v0->unk_00->unk_00->unk_00.playerContestantID, &v0->unk_11);
        v0->unk_10++;
        break;
    case 5:
        if (v0->unk_11 == 1) {
            v0->unk_10++;
        }
        break;
    default:
        ov17_0224F26C(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_0224D4EC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_0224DF54 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_0223F03C));
    return v1;
}

void ov17_0224D500(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_0224D544(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224D558(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

UnkStruct_ov17_0224D69C *ov17_0224D668(UnkStruct_ov17_0224DF54 *param0, int param1);

void ov17_0224D69C(UnkStruct_ov17_0224D69C *param0);

void ov17_0224D6B0(UnkStruct_ov17_0224D69C *param0, const UnkStruct_ov17_0224EDE0 *param1);

void ov17_0224D6CC(SysTask *param0, void *param1);

void ov17_0224D710(SysTask *param0, void *param1);

int ov17_0224DC1C(UnkStruct_ov17_0224DC1C *param0, int *param1, int param2, int param3);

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

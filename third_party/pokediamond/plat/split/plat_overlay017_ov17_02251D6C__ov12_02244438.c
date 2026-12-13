#include "overlay017/ov17_02251D6C.h"

#include <nitro.h>
#include <string.h>

#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/ov17_02250744.h"
#include "overlay017/struct_ov17_02243C28.h"
#include "overlay017/struct_ov17_02243C80.h"
#include "overlay017/struct_ov17_0224F30C.h"
#include "overlay017/struct_ov17_0224F3D8.h"
#include "overlay017/struct_ov17_0224FCA0.h"
#include "overlay017/struct_ov17_0224FCA0_sub1.h"
#include "overlay017/struct_ov17_0224FCA0_sub2.h"
#include "overlay017/struct_ov17_02251EAC.h"
#include "overlay017/struct_ov17_0225201C.h"
#include "overlay017/struct_ov17_0225228C.h"
#include "overlay017/struct_ov17_022523AC.h"
#include "overlay017/struct_ov17_02252580.h"
#include "overlay017/struct_ov17_0225266C.h"
#include "overlay017/struct_ov17_02252858.h"
#include "overlay017/struct_ov17_022529C8.h"
#include "overlay017/struct_ov17_022539E4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"

int ov17_02251DAC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02251DC0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02251DD0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);
int ov17_02251E54(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02251E68(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02251EAC(SysTask *param0, void *param1);
int ov17_02252008(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0225201C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02252060(SysTask *param0, void *param1);
int ov17_022521E4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_022521F8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
int ov17_02252210(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02252224(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0225228C(SysTask *param0, void *param1);
int ov17_02252344(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02252358(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022523AC(SysTask *param0, void *param1);
int ov17_0225260C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02252620(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0225266C(SysTask *param0, void *param1);
int ov17_02252514(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02252528(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02252580(SysTask *param0, void *param1);
int ov17_02251DD4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02251DE8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
int ov17_02252798(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_022527AC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02252858(SysTask *param0, void *param1);
int ov17_02252970(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02252984(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022529C8(SysTask *param0, void *param1);

extern const UnkStruct_ov17_022539E4 Unk_ov17_02254D18[11];

extern __attribute__((aligned(4))) const s8 Unk_ov17_02254CF8[5];

extern __attribute__((aligned(4))) const u16 Unk_ov17_02254D00[12];

void ov17_02251D6C(UnkStruct_ov17_0224FCA0 *param0);

int ov17_02251DAC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02251DC0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02251DD0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);

int ov17_02251DD4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02251DE8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_02251E54(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02251E68(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02251EAC(SysTask *param0, void *param1);

int ov17_02252008(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0225201C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02252060(SysTask *param0, void *param1);

int ov17_022521E4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_022521F8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_02252210(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02252224(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0225228C(SysTask *param0, void *param1);

int ov17_02252344(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02252358(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022523AC(SysTask *param0, void *param1);

int ov17_02252514(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02252528(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02252580(SysTask *param0, void *param1);

int ov17_0225260C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02252620(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0225266C(SysTask *param0, void *param1);

int ov17_02252798(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_0224FCA0 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_0224FCA0_sub2));
    return v1;
}

void ov17_022527AC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_0224FCA0 *v0 = param1;
    UnkStruct_ov17_0224FCA0_sub2 *v1 = param3;
    UnkStruct_ov17_02252858 *v2;
    int v3;

    v2 = Heap_Alloc(HEAP_ID_24, sizeof(UnkStruct_ov17_02252858));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02252858));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_11 = v1->unk_07;

    switch (v1->unk_07) {
    case 0:
        for (v3 = 0; v3 < 4; v3++) {
            v2->unk_14[v3] = v0->unk_39A.unk_82[v3];
        }
        break;
    case 1:
        for (v3 = 0; v3 < 4; v3++) {
            v2->unk_14[v3] = v0->unk_39A.unk_8A[v3];
        }
        break;
    case 2:
        for (v3 = 0; v3 < 4; v3++) {
            v2->unk_14[v3] = v0->unk_39A.unk_92[v3];
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    SysTask_Start(ov17_02252858, v2, 30000);
}

void ov17_02252858(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02252858 *v0 = param1;
    int v1, v2, v3;

    switch (v0->unk_10) {
    case 0:
        Sound_PlayEffect(SEQ_SE_DP_CON_033_sseq);
        v0->unk_10++;
        break;
    case 1:
        v0->unk_12++;

        if (v0->unk_12 > 45) {
            v0->unk_12 = 0;
            v0->unk_10++;
        }
        break;
    case 2:
        for (v1 = 0; v1 < 4; v1++) {
            if (v0->unk_14[v1] > 0) {
                Sound_PlayEffect(SEQ_SE_PL_CON_034_sseq_1);
                break;
            }
        }

        v0->unk_10++;
    case 3:
        v0->unk_12++;

        if (v0->unk_12 < 1) {
            break;
        }

        v0->unk_12 = 0;
        v2 = 0;

        for (v1 = 0; v1 < 4; v1++) {
            v3 = v0->unk_00->unk_39A.unk_30[v1];
            v0->unk_1C[v3]++;

            if (v0->unk_1C[v3] <= v0->unk_14[v3]) {
                ov17_022513F4(v0->unk_00, v3, v0->unk_11, v0->unk_1C[v3], v1);
            } else {
                v2++;
            }
        }

        if (v2 >= 4) {
            v0->unk_10++;
        }
        break;
    case 4:
        for (v1 = 0; v1 < 4; v1++) {
            if (v0->unk_14[v1] > 0) {
                Sound_PlayEffect(SEQ_SE_DP_CON_032_sseq);
                break;
            }
        }

        Sound_StopEffect(1786, 0);
        v0->unk_10++;
        break;
    case 5:
    default:
        ov17_0224F26C(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_02252970(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_0224FCA0 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, NULL, 0);
    return v1;
}

void ov17_02252984(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_0224FCA0 *v0 = param1;
    UnkStruct_ov17_022529C8 *v1 = Heap_Alloc(HEAP_ID_24, sizeof(UnkStruct_ov17_022529C8));
    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_022529C8));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;
    v1->unk_0C = param0;

    SysTask_Start(ov17_022529C8, v1, 30000);
}

void ov17_022529C8(SysTask *param0, void *param1)
{
    UnkStruct_ov17_022529C8 *v0 = param1;

    switch (v0->unk_10) {
    case 0:
        BrightnessController_StartTransition(90, 16, 0, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD), BRIGHTNESS_BOTH_SCREENS);
        Sound_StopBGM(SEQ_CO_FANFA_sseq, 90);
        v0->unk_10++;
        break;
    case 1:
        if ((BrightnessController_IsTransitionComplete(BRIGHTNESS_BOTH_SCREENS) == TRUE) && (Sound_IsFadeActive() == FALSE)) {
            ov17_02251020(v0->unk_00);
            GX_SetMasterBrightness(16);
            GXS_SetMasterBrightness(16);
            v0->unk_10++;
        }
        break;
    case 2:
        v0->unk_12++;

        if (v0->unk_12 > 60) {
            v0->unk_12 = 0;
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

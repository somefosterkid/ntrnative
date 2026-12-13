#include "overlay017/ov17_02247A48.h"

#include <nitro.h>
#include <string.h>

#include "battle_anim/ov12_02235E94.h"
#include "battle_anim/struct_ov12_02237728.h"
#include "overlay017/ov17_022476F8.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/struct_ov17_02243C28.h"
#include "overlay017/struct_ov17_02243C80.h"
#include "overlay017/struct_ov17_02247A48.h"
#include "overlay017/struct_ov17_02247C5C.h"
#include "overlay017/struct_ov17_02247DC8.h"
#include "overlay017/struct_ov17_02247F8C.h"
#include "overlay017/struct_ov17_02248198.h"
#include "overlay017/struct_ov17_022482B0.h"
#include "overlay017/struct_ov17_02248464.h"
#include "overlay017/struct_ov17_02248744.h"
#include "overlay017/struct_ov17_02248860.h"
#include "overlay017/struct_ov17_022489C8.h"
#include "overlay017/struct_ov17_02248A24.h"
#include "overlay017/struct_ov17_02248AA4.h"
#include "overlay017/struct_ov17_02248BE0.h"
#include "overlay017/struct_ov17_02248DA4.h"
#include "overlay017/struct_ov17_02248EC4.h"
#include "overlay017/struct_ov17_02249014.h"
#include "overlay017/struct_ov17_02249260.h"
#include "overlay017/struct_ov17_022492AC.h"
#include "overlay017/struct_ov17_0224F30C.h"
#include "overlay017/struct_ov17_0224F3D8.h"
#include "overlay017/struct_ov17_022539E4.h"
#include "overlay022/ov22_0225AF8C.h"
#include "overlay022/struct_ov22_0225AF8C.h"

#include "assert.h"
#include "bg_window.h"
#include "brightness_controller.h"
#include "contest.h"
#include "graphics.h"
#include "heap.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "sound_playback.h"
#include "spl.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "unk_02094EDC.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

static int ov17_02247A88(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02247A9C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02247AAC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);
static int ov17_02247AEC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02247B00(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02247C5C(SysTask *param0, void *param1);
static int ov17_02247D68(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02247D7C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02247DC8(SysTask *param0, void *param1);
static int ov17_02247E78(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02247E8C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02247EDC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02247F2C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02247F8C(SysTask *param0, void *param1);
static int ov17_02248138(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224814C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02248198(SysTask *param0, void *param1);
static int ov17_02247AB0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02247AC4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static int ov17_02248258(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224826C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_022482B0(SysTask *param0, void *param1);
static int ov17_0224840C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02248420(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02248464(SysTask *param0, void *param1);
static int ov17_022485E8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_022485FC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02248648(SysTask *param0, void *param1);
static int ov17_022486E4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_022486F8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02248744(SysTask *param0, void *param1);
static int ov17_022487E8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_022487FC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02248860(SysTask *param0, void *param1);
static void ov17_022489C8(SysTask *param0, void *param1);
static void ov17_02248A24(SysTask *param0, void *param1);
static void ov17_02248AA4(SysTask *param0, void *param1);
static void ov17_02248BE0(SysTask *param0, void *param1);
static int ov17_02248D28(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02248D3C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02248DA4(SysTask *param0, void *param1);
static int ov17_02248FBC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02248FD0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02249014(SysTask *param0, void *param1);
static int ov17_02248E58(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02248E6C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02248EC4(SysTask *param0, void *param1);
static int ov17_0224924C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02249260(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_022492AC(SysTask *param0, void *param1);

extern const UnkStruct_ov17_022539E4 Unk_ov17_02254488[17];

extern __attribute__((aligned(4))) const s8 Unk_ov17_02254468[5];

extern __attribute__((aligned(4))) const u16 Unk_ov17_02254470[12];

void ov17_02247A48(UnkStruct_ov17_02247A48 *param0);

int ov17_02247A88(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02247A9C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02247AAC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);

int ov17_02247AB0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02247AC4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_02247AEC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02247B00(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_02247DC8 *v2;
    s32 v3;
    int v4;

    v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02247DC8));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02247DC8));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_11 = v1->unk_00;

    for (v4 = 0; v4 < 4; v4++) {
        if (v2->unk_00->unk_F18[v4].unk_00 != NULL) {
            ov22_0225B020(v2->unk_00->unk_F18[v4].unk_00);
            v2->unk_00->unk_F18[v4].unk_00 = NULL;
        }
    }

    v3 = Pokemon_DPSpriteYOffset(v0->unk_0C.unk_00->contestMons[v1->unk_00], 2);

    {
        UnkStruct_ov22_0225AF8C v5;

        MI_CpuClear8(&v5, sizeof(UnkStruct_ov22_0225AF8C));

        v5.heapID = HEAP_ID_22;
        v5.unk_04 = 128;
        v5.unk_08 = (96 - 32) + 80 / 2;
        v0->unk_F18[v1->unk_00].unk_04 = 128;
        v0->unk_F18[v1->unk_00].unk_08 = (96 - 32) + 80 / 2;
        v0->unk_F18[v1->unk_00].unk_00 = ov22_0225AFD4(&v5, v0->unk_00->unk_00.unk_E8[v1->unk_00]);

        ov22_0225B074(v0->unk_F18[v1->unk_00].unk_00, 0);
    }

    {
        G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
        G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 0);
        G2_SetBlendBrightness(GX_BLEND_PLANEMASK_BG0, -16);
        GX_SetVisibleWnd(GX_WNDMASK_W0);

        v0->unk_F58 = 0;
        v0->unk_F59 = 0;
        v0->unk_F5A = 255;
        v0->unk_F5B = (Unk_ov17_02254468[0] + 4) * 8;
    }

    GfGfxLoader_LoadScrnData(NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 20, v0->unk_0C.unk_24, 2, 0, 0, 1, HEAP_ID_22);
    SysTask_Start(ov17_02247C5C, v2, 30000);
}

void ov17_02247C5C(SysTask *param0, void *param1);

int ov17_02247D68(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02247D7C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02247DC8(SysTask *param0, void *param1);

int ov17_02247E78(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02247E8C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02247EDC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02247F2C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02247F8C(SysTask *param0, void *param1);

int ov17_02248138(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224814C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02248198(SysTask *param0, void *param1);

int ov17_02248258(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224826C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022482B0(SysTask *param0, void *param1);

int ov17_0224840C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02248420(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02248464(SysTask *param0, void *param1);

int ov17_022485E8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_022485FC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02248648(SysTask *param0, void *param1);

int ov17_022486E4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_022486F8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02248744(SysTask *param0, void *param1);

int ov17_022487E8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_022487FC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02248860(SysTask *param0, void *param1);

void Contest_SetEmitterPos(SPLEmitter *emitter);

void ov17_022489C8(SysTask *param0, void *param1);

void ov17_02248A24(SysTask *param0, void *param1);

void ov17_02248AA4(SysTask *param0, void *param1);

void ov17_02248BE0(SysTask *param0, void *param1);

int ov17_02248D28(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02248D3C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02248DA4(SysTask *param0, void *param1);

int ov17_02248E58(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02248E6C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02248EC4(SysTask *param0, void *param1);

int ov17_02248FBC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02248FD0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02249014(SysTask *param0, void *param1);

int ov17_0224924C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02249260(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022492AC(SysTask *param0, void *param1);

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

int ov17_02247A88(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02247A9C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02247AAC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);
int ov17_02247AEC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02247B00(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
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
int ov17_02247AB0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02247AC4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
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
void ov17_022489C8(SysTask *param0, void *param1);
void ov17_02248A24(SysTask *param0, void *param1);
void ov17_02248AA4(SysTask *param0, void *param1);
void ov17_02248BE0(SysTask *param0, void *param1);
int ov17_02248D28(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02248D3C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02248DA4(SysTask *param0, void *param1);
int ov17_02248FBC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02248FD0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02249014(SysTask *param0, void *param1);
int ov17_02248E58(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02248E6C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02248EC4(SysTask *param0, void *param1);
int ov17_0224924C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02249260(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022492AC(SysTask *param0, void *param1);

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

void ov17_02247B00(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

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

void ov17_02248BE0(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02248BE0 *v0 = param1;

    switch (v0->unk_0C) {
    case 0:
        GF_ASSERT(v0->unk_00->unk_0C.unk_18 != NULL);

        v0->unk_0F++;

        if (v0->unk_0F > 1) {
            v0->unk_0F = 0;
            v0->unk_0C++;
        }
        break;
    case 1:
        v0->unk_04 = PokemonSprite_GetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_X_CENTER) * 0x100;
        v0->unk_08 = PokemonSprite_GetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_Y_CENTER) * 0x100;
        v0->unk_0C++;
    case 2:
        if (v0->unk_0E & 1) {
            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_X_CENTER, v0->unk_04 / 0x100);
            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_Y_CENTER, v0->unk_08 / 0x100);
        } else {
            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_X_CENTER, v0->unk_04 / 0x100);
            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_Y_CENTER, v0->unk_08 / 0x100 - 3);
        }

        v0->unk_0E++;

        if (v0->unk_0E >= 3) {
            v0->unk_0C++;
        }
        break;
    case 3:
        v0->unk_0F++;

        if (v0->unk_0F >= 7) {
            v0->unk_0F = 0;
            v0->unk_0C++;
        }
        break;
    case 4:
        v0->unk_04 += 0x400;

        if (v0->unk_04 >= (320 * 0x100)) {
            v0->unk_04 = 320 * 0x100;
            v0->unk_0C++;
        }

        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_X_CENTER, v0->unk_04 / 0x100);
        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_Y_CENTER, v0->unk_08 / 0x100);
        break;
    default:
        ov17_02247918(v0->unk_00);
        v0->unk_0D = 1;
        SysTask_Done(param0);
        return;
    }
}

int ov17_02248D28(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_02249260));
    return v1;
}

void ov17_02248D3C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_02248DA4 *v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02248DA4));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02248DA4));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_11 = v1->unk_00;
    v2->unk_13 = v1->unk_03;
    v2->unk_17 = v1->unk_07;
    v2->unk_19 = v1->unk_09;
    v2->unk_18 = v1->unk_08;

    SysTask_Start(ov17_02248DA4, v2, 30000);
}

void ov17_02248DA4(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02248DA4 *v0 = param1;

    switch (v0->unk_10) {
    case 0:
        if (v0->unk_17 != 0) {
            Window_DrawMessageBoxWithScrollCursor(&v0->unk_00->unk_0C.unk_28[0], 1, 1, 14);
            Bg_ScheduleTilemapTransfer(v0->unk_00->unk_0C.unk_24, 1);
            ov17_02247A08(v0->unk_00, v0->unk_17, &v0->unk_13);
            v0->unk_10++;
        } else {
            v0->unk_10 = 100;
        }
        break;
    case 1:
        if (ov17_02247A3C(v0->unk_00) == 0) {
            v0->unk_10++;
        }
        break;
    case 2:
        v0->unk_12++;

        if (v0->unk_19 == 1) {
            v0->unk_10++;
        } else if (v0->unk_12 >= v0->unk_18) {
            Window_EraseMessageBox(&v0->unk_00->unk_0C.unk_28[0], 1);
            Bg_ScheduleTilemapTransfer(v0->unk_00->unk_0C.unk_24, 1);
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

int ov17_02248E58(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_02249260));
    return v1;
}

void ov17_02248E6C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02248EC4 *v1;
    UnkStruct_ov17_02249260 *v2 = param3;

    v1 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02248EC4));
    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_02248EC4));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;
    v1->unk_0C = param0;
    v1->unk_11 = v2->unk_0A;
    v1->unk_12 = v2->unk_0B;
    v1->unk_13 = v2->unk_0C;
    v1->unk_14 = v1->unk_14;

    SysTask_Start(ov17_02248EC4, v1, 30000);
}

void ov17_02248EC4(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02248EC4 *v0 = param1;
    int v1;

    switch (v0->unk_10) {
    case 0:
        if (v0->unk_00->unk_00->isLinkContest == TRUE) {
            G2_SetWnd1InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 0);
            G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
            GX_SetVisibleWnd(GX_WNDMASK_W1);

            v0->unk_00->unk_F5C = 256 - 16;
            v0->unk_00->unk_F5D = 0;
            v0->unk_00->unk_F5E = 255;
            v0->unk_00->unk_F5F = 16;
        }

        BrightnessController_StartTransition(v0->unk_13, v0->unk_12, v0->unk_11, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD) ^ GX_BLEND_PLANEMASK_BG1, BRIGHTNESS_MAIN_SCREEN);

        v0->unk_10++;
        break;
    case 1:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_MAIN_SCREEN) == TRUE) {
            PaletteData_FillBufferRange(v0->unk_00->unk_0C.unk_44, PLTTBUF_MAIN_BG, PLTTSEL_FADED, 0x0, 0, (13 * 16));
            PaletteData_FillBufferRange(v0->unk_00->unk_0C.unk_44, PLTTBUF_MAIN_OBJ, PLTTSEL_FADED, 0x0, 0, ((16 - 2) * 16));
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

int ov17_02248FBC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, NULL, 0);
    return v1;
}

void ov17_02248FD0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249014 *v1 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02249014));
    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_02249014));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;
    v1->unk_0C = param0;

    SysTask_Start(ov17_02249014, v1, 30000);
}

void ov17_02249014(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02249014 *v0 = param1;
    int v1;

    v0->unk_18++;

    if (v0->unk_18 == 30) {
        v1 = 0;
        v0->unk_13 = 30;
        v0->unk_15 = 1;
    }

    if (v0->unk_00->unk_00->isLinkContest == FALSE && v0->unk_18 < 30 && (JOY_NEW(PAD_BUTTON_A) || gSystem.touchPressed)) {
        v0->unk_18 = 30;
        v1 = 0;
        v0->unk_13 = 0;
        v0->unk_15 = 1;
    } else if (v0->unk_18 > 30) {
        v1 = 0;
    } else {
        v1 = 1;
    }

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

        v0->unk_13 = v1;

        if (v0->unk_15 == 1) {
            Sound_PlayEffect(SEQ_SE_DP_CON_020_sseq);
            v0->unk_15 = 0;
        }

        {
            u16 *v2, *v3;
            int v4, v5, v6, v7, v8;

            v2 = Bg_GetTilemapBuffer(v0->unk_00->unk_0C.unk_24, 2);

            for (v5 = 0; v5 < 4; v5++) {
                if (Unk_ov17_02254468[v0->unk_11] + v5 < 0) {
                    continue;
                }

                v3 = &v2[32 * (Unk_ov17_02254468[v0->unk_11] + v5)];
                v8 = Unk_ov17_02254470[v0->unk_12] + 32 * v5;
                v6 = 0;

                for (v7 = 0; v7 < 32 / 8; v7++) {
                    for (v4 = 0; v4 < 8; v4++) {
                        v3[v6 + v4] &= 0xfc00;
                        v3[v6 + v4] |= v8 + v4;
                    }

                    v6 += 8;
                }
            }

            {
                if ((v0->unk_11 > 0) && (v0->unk_12 == 0)) {
                    v3 = &v2[32 * Unk_ov17_02254468[v0->unk_11 - 1]];

                    for (v7 = 0; v7 < 32; v7++) {
                        v3[v7] &= 0xfc00;
                    }
                }
            }

            Bg_ScheduleTilemapTransfer(v0->unk_00->unk_0C.unk_24, 2);
        }

        {
            v0->unk_00->unk_F5B = (Unk_ov17_02254468[v0->unk_11] + 4) * 8 - (v0->unk_12 * (4 * 8) / NELEMS(Unk_ov17_02254470));

            if (v0->unk_00->unk_F5B == 0) {
                G2_BlendNone();
                GX_SetVisibleWnd(GX_WNDMASK_NONE);
            }
        }

        v0->unk_12++;

        if (v0->unk_12 >= NELEMS(Unk_ov17_02254470)) {
            v0->unk_12 = 0;
            v0->unk_11++;
            v0->unk_14 = 0;

            if (v0->unk_11 >= NELEMS(Unk_ov17_02254468)) {
                v0->unk_10++;
            }
        }
        break;
    default:
        G2_BlendNone();
        GX_SetVisibleWnd(GX_WNDMASK_NONE);

        ov17_0224F26C(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_0224924C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_02249260));
    return v1;
}

void ov17_02249260(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_022492AC *v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_022492AC));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_022492AC));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;

    Sound_PlayEffect(v1->unk_10);
    SysTask_Start(ov17_022492AC, v2, 30000);
}

void ov17_022492AC(SysTask *param0, void *param1)
{
    UnkStruct_ov17_022492AC *v0 = param1;

    switch (v0->unk_10) {
    case 0:
    default:
        if (v0->unk_00->unk_4F7 == 0) {
            ov17_0224F26C(v0->unk_0C, &v0->unk_04, NULL, 0);
            Heap_Free(v0);
            SysTask_Done(param0);
            return;
        }
        break;
    }
}

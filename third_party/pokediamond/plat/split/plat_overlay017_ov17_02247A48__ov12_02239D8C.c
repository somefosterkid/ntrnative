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

void ov17_02247C5C(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02247C5C *v0 = param1;
    int v1;

    switch (v0->unk_10) {
    case 0:
        v0->unk_10++;
        break;
    case 1:
        G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
        v1 = Pokemon_DPSpriteYOffset(v0->unk_00->unk_0C.unk_00->contestMons[v0->unk_11], 2);
        ov22_0225B158(v0->unk_00->unk_F18[v0->unk_11].unk_00, v0->unk_00->unk_F18[v0->unk_11].unk_04, v0->unk_00->unk_F18[v0->unk_11].unk_08, v1);
        ov22_0225B074(v0->unk_00->unk_F18[v0->unk_11].unk_00, 1);
        v0->unk_10++;
        break;
    case 2:
        v0->unk_10++;
        break;
    case 3:
        G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
        PaletteData_BlendMulti(v0->unk_00->unk_0C.unk_44, PLTTBUF_MAIN_BG, 0x1fff, 0, 0x0);
        PaletteData_BlendMulti(v0->unk_00->unk_0C.unk_44, PLTTBUF_MAIN_OBJ, 0x3fff, 0, 0x0);
        Sound_PlayEffect(SEQ_SE_DP_CON_019_sseq);
        v0->unk_10++;
        break;
    case 4:
        v0->unk_12++;

        if (v0->unk_12 > 10) {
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

int ov17_02247D68(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_02249260));
    return v1;
}

void ov17_02247D7C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_02247DC8 *v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02247DC8));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02247DC8));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_11 = v1->unk_00;

    SysTask_Start(ov17_02247DC8, v2, 30000);
}

void ov17_02247DC8(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02247DC8 *v0 = param1;
    int v1;

    switch (v0->unk_10) {
    case 0:
        v0->unk_14 = PokemonSprite_GetAttribute(v0->unk_00->unk_0C.unk_08[v0->unk_11], MON_SPRITE_X_CENTER) << 8;
        v0->unk_18 = PokemonSprite_GetAttribute(v0->unk_00->unk_0C.unk_08[v0->unk_11], MON_SPRITE_Y_CENTER) << 8;
        v0->unk_10++;
        break;
    case 1:
        v1 = Pokemon_DPSpriteYOffset(v0->unk_00->unk_0C.unk_00->contestMons[v0->unk_11], 2);
        v0->unk_18 += 0x100;

        if (v0->unk_18 >= ((96 - 32) << 8)) {
            v0->unk_18 = (96 - 32) << 8;
            v0->unk_10++;
        }

        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v0->unk_11], MON_SPRITE_X_CENTER, v0->unk_14 >> 8);
        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v0->unk_11], MON_SPRITE_Y_CENTER, v0->unk_18 >> 8);
        break;
    default:
        ov17_0224F26C(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_02247E78(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_02249260));
    return v1;
}

void ov17_02247E8C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_02247F8C *v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02247F8C));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02247F8C));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_12 = v1->unk_01;
    v2->unk_1A = 0;

    SysTask_Start(ov17_02247F8C, v2, 30000);
}

void ov17_02247EDC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_02247F8C *v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02247F8C));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02247F8C));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_12 = v1->unk_02;
    v2->unk_1A = 1;

    SysTask_Start(ov17_02247F8C, v2, 30000);
}

void ov17_02247F2C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_02247F8C *v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02247F8C));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02247F8C));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_12 = v1->unk_01 + v1->unk_02;
    v2->unk_14 = v1->unk_01;
    v2->unk_15 = v1->unk_02;
    v2->unk_1A = 0;
    v2->unk_1B = 1;

    SysTask_Start(ov17_02247F8C, v2, 30000);
}

void ov17_02247F8C(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02247F8C *v0 = param1;
    int v1;

    switch (v0->unk_10) {
    case 0:
        Sound_PlayEffect(SEQ_SE_DP_CON_007_sseq);
        v0->unk_11 = 15;
        v0->unk_10++;
    case 1:
        if (v0->unk_13 >= v0->unk_12) {
            v0->unk_11 = 0;
            Sound_PlayEffect(SEQ_SE_DP_CON_007_sseq);
            v0->unk_10++;
            break;
        } else if (v0->unk_1B == 1) {
            if (v0->unk_13 >= v0->unk_14) {
                v0->unk_1A = 1;
            }
        }

        if (v0->unk_11 > 0) {
            v0->unk_11--;
            break;
        }

        v0->unk_11 = 3;

        {
            s16 v2, v3, v4, v5;

            v4 = Contest_GetRNGNext(v0->unk_00->unk_00) % ((256 - 32 - 32) / 2);
            v5 = Contest_GetRNGNext(v0->unk_00->unk_00) % ((192 - 32 - 32) / 2);

            if (Contest_GetRNGNext(v0->unk_00->unk_00) & 1) {
                v2 = 128 + v4;
            } else {
                v2 = 128 - v4;
            }

            if (Contest_GetRNGNext(v0->unk_00->unk_00) & 1) {
                v3 = 96 + v5;
            } else {
                v3 = 96 - v5;
            }

            if (v0->unk_13 > 0) {
                if ((((v0->unk_16 < 128) && (v2 < 128)) || ((v0->unk_16 > 128) && (v2 > 128))) && (((v0->unk_18 < 96) && (v3 < 96)) || ((v0->unk_18 > 96) && (v3 > 96)))) {
                    if (Contest_GetRNGNext(v0->unk_00->unk_00) & 1) {
                        if (v2 < 128) {
                            v2 = 128 + v4;
                        } else {
                            v2 = 128 - v4;
                        }
                    } else {
                        if (v3 < 96) {
                            v3 = 96 + v5;
                        } else {
                            v3 = 96 - v5;
                        }
                    }
                }
            }

            if (v0->unk_13 & 1) {
                ov17_022477B8(v0->unk_00, v2, v3, 180 << FX32_SHIFT, v0->unk_1A);
            } else {
                ov17_022477B8(v0->unk_00, v2, v3, 0, v0->unk_1A);
            }

            v0->unk_16 = v2;
            v0->unk_18 = v3;
        }
        v0->unk_13++;
        break;
    case 2:
        v0->unk_11++;

        if (v0->unk_11 > 30) {
            v0->unk_11 = 0;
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

int ov17_02248138(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_02249260));
    return v1;
}

void ov17_0224814C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_02248198 *v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02248198));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02248198));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_11 = v1->unk_00;

    SysTask_Start(ov17_02248198, v2, 30000);
}

void ov17_02248198(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02248198 *v0 = param1;
    int monYOffset = Pokemon_DPSpriteYOffset(v0->unk_00->unk_0C.unk_00->contestMons[v0->unk_11], 2);

    switch (v0->unk_10) {
    case 0:
        v0->unk_14 = v0->unk_00->unk_F18[v0->unk_11].unk_04 << 8;
        v0->unk_18 = v0->unk_00->unk_F18[v0->unk_11].unk_08 << 8;
        v0->unk_10++;
        break;
    case 1:
        v0->unk_14 += 0x300;

        if (v0->unk_14 >= (300 << 8)) {
            v0->unk_10++;
        }

        ov22_0225B158(v0->unk_00->unk_F18[v0->unk_11].unk_00, v0->unk_14 >> 8, v0->unk_18 >> 8, monYOffset);
        break;
    default:
        ov22_0225B020(v0->unk_00->unk_F18[v0->unk_11].unk_00);
        v0->unk_00->unk_F18[v0->unk_11].unk_00 = NULL;
        ov17_0224F26C(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_02248258(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, NULL, 0);
    return v1;
}

void ov17_0224826C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_022482B0 *v1 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_022482B0));
    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_022482B0));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;
    v1->unk_0C = param0;

    SysTask_Start(ov17_022482B0, v1, 30000);
}

void ov17_022482B0(SysTask *param0, void *param1)
{
    UnkStruct_ov17_022482B0 *v0 = param1;

    switch (v0->state) {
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

            v1 = Bg_GetTilemapBuffer(v0->unk_00->unk_0C.unk_24, 2);

            for (v4 = 0; v4 < 4; v4++) {
                if (Unk_ov17_02254468[v0->unk_11] + v4 < 0) {
                    continue;
                }

                v2 = &v1[32 * (Unk_ov17_02254468[v0->unk_11] + v4)];
                v7 = Unk_ov17_02254470[v0->unk_12] + 32 * v4;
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
                    v2 = &v1[32 * Unk_ov17_02254468[v0->unk_11 - 1]];

                    for (v6 = 0; v6 < 32; v6++) {
                        v2[v6] &= 0xfc00;
                    }
                }
            }

            Bg_ScheduleTilemapTransfer(v0->unk_00->unk_0C.unk_24, 2);
        }

        v0->unk_12++;

        if (v0->unk_12 >= NELEMS(Unk_ov17_02254470)) {
            v0->unk_12 = 0;
            v0->unk_11++;
            v0->unk_14 = 0;

            if (v0->unk_11 >= NELEMS(Unk_ov17_02254468)) {
                v0->state++;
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

int ov17_0224840C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, NULL, 0);
    return v1;
}

void ov17_02248420(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02248464 *v1 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02248464));
    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_02248464));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;
    v1->unk_0C = param0;

    SysTask_Start(ov17_02248464, v1, 30000);
}

void ov17_02248464(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02248464 *v0 = param1;

    switch (v0->state) {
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

            v1 = Bg_GetTilemapBuffer(v0->unk_00->unk_0C.unk_24, 2);

            for (v4 = 0; v4 < 4; v4++) {
                v8 = Unk_ov17_02254468[NELEMS(Unk_ov17_02254468) - 1 - v0->unk_11];

                if (v8 + v4 < 0) {
                    continue;
                }

                v2 = &v1[32 * (v8 + v4)];
                v7 = Unk_ov17_02254470[NELEMS(Unk_ov17_02254470) - 1 - v0->unk_12] + 32 * v4;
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
                    v8 = Unk_ov17_02254468[NELEMS(Unk_ov17_02254468) - 1 - v0->unk_11 + 1];
                    v8 += 4 - 1;
                    v2 = &v1[v8 * 32];

                    for (v6 = 0; v6 < 32; v6++) {
                        v2[v6] &= 0xfc00;
                        v2[v6] |= 0x200 + (v6 % 8);
                    }
                }
            }

            Bg_ScheduleTilemapTransfer(v0->unk_00->unk_0C.unk_24, 2);
        }

        v0->unk_12++;

        if (v0->unk_12 >= NELEMS(Unk_ov17_02254470)) {
            v0->unk_12 = 0;
            v0->unk_11++;
            v0->unk_14 = 0;

            if (v0->unk_11 >= NELEMS(Unk_ov17_02254468)) {
                v0->state++;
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

int ov17_022485E8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_02249260));
    return v1;
}

void ov17_022485FC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_02248744 *v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02248744));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02248744));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_11 = v1->unk_00;

    SysTask_Start(ov17_02248648, v2, 30000);
}

void ov17_02248648(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02248744 *v0 = param1;

    switch (v0->state) {
    case 0:
        ov17_022478D0(v0->unk_00, v0->unk_11);
        v0->unk_14 = PokemonSprite_GetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_X_CENTER) * 0x100;
        v0->unk_18 = PokemonSprite_GetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_Y_CENTER) * 0x100;
        v0->state++;
    case 1:
        v0->unk_14 -= 0x400;

        if (v0->unk_14 <= (230 * 0x100)) {
            v0->unk_14 = 230 * 0x100;
            v0->state++;
        }

        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_X_CENTER, v0->unk_14 / 0x100);
        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_Y_CENTER, v0->unk_18 / 0x100);
        break;
    default:
        ov17_0224F26C(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_022486E4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_02249260));
    return v1;
}

void ov17_022486F8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_02248744 *v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02248744));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02248744));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_11 = v1->unk_00;

    SysTask_Start(ov17_02248744, v2, 30000);
}

void ov17_02248744(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02248744 *v0 = param1;

    switch (v0->state) {
    case 0:
        GF_ASSERT(v0->unk_00->unk_0C.unk_18 != NULL);
        v0->unk_14 = PokemonSprite_GetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_X_CENTER) * 0x100;
        v0->unk_18 = PokemonSprite_GetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_Y_CENTER) * 0x100;
        v0->state++;
    case 1:
        v0->unk_14 += 0x400;

        if (v0->unk_14 >= (320 * 0x100)) {
            v0->unk_14 = 320 * 0x100;
            v0->state++;
        }

        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_X_CENTER, v0->unk_14 / 0x100);
        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_18, MON_SPRITE_Y_CENTER, v0->unk_18 / 0x100);
        break;
    default:
        ov17_02247918(v0->unk_00);
        ov17_0224F26C(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_022487E8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    int v1 = ov17_0224F1F8(param0, 0xff, param2, param3, sizeof(UnkStruct_ov17_02249260));
    return v1;
}

void ov17_022487FC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02247A48 *v0 = param1;
    UnkStruct_ov17_02249260 *v1 = param3;
    UnkStruct_ov17_02248860 *v2 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_02248860));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02248860));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->unk_0C = param0;
    v2->unk_11 = v1->unk_00;
    v2->unk_2C.unk_00 = v0;
    v2->unk_38.unk_00 = v0;
    v2->unk_38.contestantID = v1->unk_00;
    v2->unk_48.unk_00 = v0;
    v2->unk_14.mon = v0->unk_0C.unk_00->contestMons[v1->unk_00];

    SysTask_Start(ov17_02248860, v2, 30000);
}

void ov17_02248860(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02248860 *v0 = param1;

    switch (v0->state) {
    case 0:
        SysTask_Start(ov17_02248A24, &v0->unk_2C, (30000 + 10));
        SysTask_Start(ov17_02248BE0, &v0->unk_48, (30000 + 10));

        {
            UnkStruct_ov22_0225AF8C v1;
            int v2;

            v2 = Pokemon_DPSpriteYOffset(v0->unk_38.unk_00->unk_0C.unk_00->contestMons[v0->unk_38.contestantID], 2);
            MI_CpuClear8(&v1, sizeof(UnkStruct_ov22_0225AF8C));

            v1.heapID = HEAP_ID_22;
            v1.unk_04 = 128;
            v1.unk_08 = (96 - 32) + v2;
            v0->unk_38.unk_00->unk_F18[v0->unk_38.contestantID].unk_00 = ov22_0225AFD4(&v1, v0->unk_38.unk_00->unk_00->unk_00.unk_E8[v0->unk_38.contestantID]);

            ov22_0225B074(v0->unk_38.unk_00->unk_F18[v0->unk_38.contestantID].unk_00, 0);
        }

        v0->state++;
        break;
    case 1:
        if (v0->unk_2C.unk_09 == 1) {
            SysTask_Start(ov17_022489C8, &v0->unk_14, (30000 + 10));
            SysTask_Start(ov17_02248AA4, &v0->unk_38, (30000 + 10));
            v0->state++;
        }
        break;
    case 2:
        if ((v0->unk_14.unk_15 == 1) && (v0->unk_38.unk_0D == 1) && (v0->unk_48.unk_0D == 1)) {
            Sound_PlayEffect(SEQ_SE_DP_CON_007_sseq);
            v0->state++;
        }
        break;
    default:
        ov17_0224F26C(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(param1);
        SysTask_Done(param0);
        return;
    }
}

void Contest_SetEmitterPos(SPLEmitter *emitter)
{
    VecFx32 v0 = { 0, 0, 0 };
    SPLEmitter_SetPos(emitter, &v0);
}

void ov17_022489C8(SysTask *param0, void *param1)
{
    UnkStruct_ov17_022489C8 *v0 = param1;

    switch (v0->state) {
    case 0:
        v0->unk_00.battlerType = 0;
        v0->unk_00.mon = v0->mon;
        v0->unk_0C = ov12_02236004(HEAP_ID_22, &v0->unk_00);
        ov12_02236320(v0->unk_0C);
        ov12_02236384(v0->unk_0C, Contest_SetEmitterPos);
        v0->state++;
        break;
    case 1:
        if (ov12_022363C4(v0->unk_0C) == 0) {
            ov12_02236428(v0->unk_0C);
            v0->state++;
        }
        break;
    default:
        v0->unk_15 = 1;
        SysTask_Done(param0);
        return;
    }
}

void ov17_02248A24(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02248A24 *v0 = param1;

    switch (v0->unk_08) {
    case 0:
        v0->unk_0A++;

        if (v0->unk_0A >= 1) {
            v0->unk_0A = 0;
            v0->unk_08++;
        }
        break;
    case 1: {
        BallThrow v1;

        v1.type = 14;
        v1.heapID = HEAP_ID_22;
        v1.mode = 0;
        v1.target = 0;
        v1.cellActorSys = v0->unk_00->unk_0C.unk_1C;
        v1.paletteSys = v0->unk_00->unk_0C.unk_44;
        v1.bgPrio = 1;

        v0->ballRotation = ov12_02237728(&v1);
    }
        v0->unk_08++;
        break;
    case 2:
        if (ov12_022377F8(v0->ballRotation) == 1) {
            break;
        }
    default:
        ov12_0223783C(v0->ballRotation);
        v0->unk_09 = 1;
        SysTask_Done(param0);
        return;
    }
}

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

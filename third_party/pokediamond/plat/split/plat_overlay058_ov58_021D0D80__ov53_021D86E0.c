#include "overlay058/ov58_021D0D80.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/struct_02095EAC_decl.h"
#include "struct_defs/struct_0203DDFC.h"
#include "struct_defs/struct_02095EAC_t.h"
#include "struct_defs/struct_02095FE4.h"

#include "overlay058/struct_ov58_021D2754.h"
#include "overlay058/struct_ov58_021D2820.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "journal.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_02033200.h"
#include "unk_020363E8.h"
#include "unk_0205C22C.h"
#include "unk_02095E98.h"
#include "vram_transfer.h"
#include "wireless_manager.h"
#include "yes_no_touch_menu.h"

typedef struct {
    int (*unk_00)(UnkStruct_02095EAC *, int);
    int unk_04;
} UnkStruct_ov58_021D3180;

void ov58_021D115C(void *param0);
void ov58_021D1184(void);
void ov58_021D11A4(BgConfig *param0);
void ov58_021D12C4(UnkStruct_02095EAC *param0);
void ov58_021D13B4(UnkStruct_02095EAC *param0);
void ov58_021D13F0(BgConfig *param0);
void ov58_021D142C(UnkStruct_02095EAC *param0, NARC *param1);
void ov58_021D1524(void);
void ov58_021D1554(UnkStruct_02095EAC *param0, NARC *param1);
void ov58_021D16D8(UnkStruct_02095EAC *param0);
void ov58_021D18AC(UnkStruct_02095EAC *param0, ApplicationManager *appMan);
void ov58_021D19D4(UnkStruct_02095EAC *param0);
void ov58_021D1A10(Sprite *param0, int param1, int param2);
void ov58_021D1A80(UnkStruct_02095EAC *param0);
int ov58_021D1CF4(UnkStruct_02095EAC *param0, int param1);
void ov58_021D1D40(UnkStruct_02095EAC *param0);
int ov58_021D1DFC(UnkStruct_02095EAC *param0, int param1);
int ov58_021D1E4C(UnkStruct_02095EAC *param0, int param1);
int ov58_021D1FB0(UnkStruct_02095EAC *param0, int param1);
int ov58_021D1FD4(UnkStruct_02095EAC *param0, int param1);
int ov58_021D206C(UnkStruct_02095EAC *param0, int param1);
int ov58_021D20A8(UnkStruct_02095EAC *param0, int param1);
int ov58_021D20C8(UnkStruct_02095EAC *param0, int param1);
int ov58_021D20F4(UnkStruct_02095EAC *param0, int param1);
int ov58_021D2130(UnkStruct_02095EAC *param0, int param1);
int ov58_021D2180(UnkStruct_02095EAC *param0, int param1);
int ov58_021D223C(UnkStruct_02095EAC *param0, int param1);
int ov58_021D2270(UnkStruct_02095EAC *param0, int param1);
int ov58_021D2298(UnkStruct_02095EAC *param0, int param1);
int ov58_021D22DC(UnkStruct_02095EAC *param0, int param1);
int ov58_021D22FC(UnkStruct_02095EAC *param0, int param1);
void ov58_021D25A8(Window *param0, const u8 *param1, int param2, int param3, int *param4, int *param5, int param6, int param7);
void ov58_021D2720(UnkStruct_ov58_021D2820 *param0, UnkStruct_ov58_021D2754 *param1);
void ov58_021D2754(Window *param0, UnkStruct_ov58_021D2820 *param1, UnkStruct_ov58_021D2754 *param2, int param3);
void ov58_021D2820(UnkStruct_02095EAC *param0);
void ov58_021D2888(u16 *param0);
void ov58_021D28E4(Window *param0, int param1, u32 param2, UnkStruct_02095EAC *param3);
void ov58_021D29C8(UnkStruct_02095EAC *param0);
int ov58_021D2A54(UnkStruct_02095EAC *param0);
void ov58_021D2A98(UnkStruct_02095EAC *param0, int param1, int param2);
int ov58_021D2B0C(int param0);
void ov58_021D2B2C(UnkStruct_02095EAC *param0);
int ov58_021D28C8(void);
int ov58_021D2320(UnkStruct_02095EAC *param0, int param1);
int ov58_021D23C8(UnkStruct_02095EAC *param0, int param1);
int ov58_021D2380(UnkStruct_02095EAC *param0, int param1);
int ov58_021D2A30(void);
int ov58_021D1DBC(UnkStruct_02095EAC *param0, int param1);
int ov58_021D1D64(UnkStruct_02095EAC *param0, int param1);
int ov58_021D1DC8(UnkStruct_02095EAC *param0, int param1);
void ov58_021D1CAC(Sprite **param0, int param1);
void ov58_021D1CDC(Sprite **param0, BOOL param1);
void ov58_021D2528(Window *param0, void *param1, int param2, int param3, int param4, int param5, int param6, int param7, int param8, int param9);
void ov58_021D2B3C(UnkStruct_02095EAC *param0, int param1);
int ov58_021D2B5C(UnkStruct_02095EAC *param0);
int ov58_021D22D8(UnkStruct_02095EAC *param0, int param1);
void ov58_021D2CB0(UnkStruct_02095EAC *param0, int param1);
void ov58_021D2CB8(UnkStruct_02095EAC *param0, int param1);
BOOL ov58_021D2CEC(UnkStruct_02095EAC *param0, YesNoTouchMenuParams *param1);
void ov58_021D2D10(UnkStruct_02095EAC *param0);
int ov58_021D2D30(UnkStruct_02095EAC *param0);
void ov58_021D2D4C(UnkStruct_ov58_021D2820 *param0, TouchPadDataBuffer *param1, int param2, int param3);

extern UnkStruct_ov58_021D3180 Unk_ov58_021D3180[24];

int ov58_021D0D80(ApplicationManager *appMan, int *param1);

int ov58_021D0F08(ApplicationManager *appMan, int *param1);

int ov58_021D1018(ApplicationManager *appMan, int *param1);

void ov58_021D115C(void *param0);

void ov58_021D1184(void);

void ov58_021D11A4(BgConfig *param0);

void ov58_021D12C4(UnkStruct_02095EAC *param0);

void ov58_021D13B4(UnkStruct_02095EAC *param0);

void ov58_021D13F0(BgConfig *param0);

void ov58_021D142C(UnkStruct_02095EAC *param0, NARC *param1);

void ov58_021D1524(void);

void ov58_021D1554(UnkStruct_02095EAC *param0, NARC *param1);

extern const u16 Unk_ov58_021D2EEC[12][3];

void ov58_021D16D8(UnkStruct_02095EAC *param0);

void ov58_021D18AC(UnkStruct_02095EAC *param0, ApplicationManager *appMan);

void ov58_021D19D4(UnkStruct_02095EAC *param0);

void ov58_021D1A10(Sprite *param0, int param1, int param2);

extern const TouchScreenRect Unk_ov58_021D2EB8[13];

extern const TouchScreenRect Unk_ov58_021D2DD4[2];

extern const TouchScreenRect Unk_ov58_021D2DDC[2];

void ov58_021D1A80(UnkStruct_02095EAC *param0);

void ov58_021D1CAC(Sprite **param0, int param1);

void ov58_021D1CDC(Sprite **param0, BOOL param1);

int ov58_021D1CF4(UnkStruct_02095EAC *param0, int param1);

void ov58_021D1D40(UnkStruct_02095EAC *param0);

int ov58_021D1D64(UnkStruct_02095EAC *param0, int param1);

int ov58_021D1DBC(UnkStruct_02095EAC *param0, int param1);

int ov58_021D1DC8(UnkStruct_02095EAC *param0, int param1);

int ov58_021D1DFC(UnkStruct_02095EAC *param0, int param1);

int ov58_021D1E4C(UnkStruct_02095EAC *param0, int param1);

int ov58_021D1FB0(UnkStruct_02095EAC *param0, int param1)
{
    param0->unk_43DC.unk_08_3 = 0;
    param0->unk_941E = 0;

    ov58_021D1D40(param0);

    return param1;
}

int ov58_021D1FD4(UnkStruct_02095EAC *param0, int param1)
{
    param0->unk_43DC.unk_08_3 = 0;

    if ((param0->unk_941C != CommSys_ConnectedCount()) || (param0->unk_941C != ov58_021D2A30())) {
        param0->unk_941E = 0;

        ov58_021D2CB0(param0, 9);
        ov58_021D1D40(param0);

        return param1;
    }

    param0->unk_941E++;

    if (param0->unk_941E > 30) {
        UnkStruct_02095FE4 v0;

        MI_CpuClear8(&v0, sizeof(UnkStruct_02095FE4));

        v0.unk_02 = 1;
        v0.unk_00 = CommSys_CurNetId();

        CommSys_SendData(126, &v0, sizeof(UnkStruct_02095FE4));
        param0->unk_941E = 0;
        ov58_021D2CB0(param0, 10);
    }

    ov58_021D1D40(param0);

    return param1;
}

int ov58_021D206C(UnkStruct_02095EAC *param0, int param1)
{
    param0->unk_43DC.unk_08_3 = 0;
    param0->unk_9420 = 0;

    ov58_021D2CB0(param0, 4);
    ov58_021D1CDC(param0->unk_2AC, 0);
    ov58_021D1D40(param0);

    return param1;
}

int ov58_021D20A8(UnkStruct_02095EAC *param0, int param1)
{
    u8 v0;

    ov58_021D2A98(param0, 6, TEXT_SPEED_FAST);
    ov58_021D2CB0(param0, 11);
    ov58_021D1D40(param0);

    return param1;
}

int ov58_021D20C8(UnkStruct_02095EAC *param0, int param1)
{
    if (ov58_021D2B0C(param0->unk_30)) {
        param0->unk_374 = 0;
        ov58_021D2CB0(param0, 12);
    }

    ov58_021D1D40(param0);

    return param1;
}

int ov58_021D20F4(UnkStruct_02095EAC *param0, int param1)
{
    if (++param0->unk_374 > 60) {
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 16, 1, HEAP_ID_DRAWING);
        param1 = 3;
    }

    ov58_021D1D40(param0);
    return param1;
}

int ov58_021D2130(UnkStruct_02095EAC *param0, int param1)
{
    if (ov58_021D2B0C(param0->unk_30)) {
        YesNoTouchMenuParams v0;
        BOOL v1;

        v0.bgConfig = param0->unk_00;
        v0.bgLayer = BG_LAYER_MAIN_0;
        v0.baseTile = (1 + (18 + 12) + 9 + 27 * 4) + 8 * 4;
        v0.palette = 8;
        v0.tilemapLeft = 25;
        v0.tilemapTop = 6;

        v1 = ov58_021D2CEC(param0, &v0);
        GF_ASSERT(v1);
        ov58_021D2CB0(param0, 14);
    }

    ov58_021D1D40(param0);

    return param1;
}

int ov58_021D2180(UnkStruct_02095EAC *param0, int param1)
{
    int v0 = YesNoTouchMenu_ProcessInput(param0->unk_9454);

    if ((param0->unk_37C != ov58_021D2A30()) || (param0->unk_9418 != 0)) {
        ov58_021D1D40(param0);
        return param1;
    }

    switch (v0) {
    case YES_NO_TOUCH_MENU_YES:
        ov58_021D2CB0(param0, 15);
        CommSys_SendDataServer(127, NULL, 0);
        StringTemplate_SetPlayerName(param0->unk_0C, 0, CommInfo_TrainerInfo(0));
        param1 = 2;
        ov58_021D2D10(param0);
        break;
    case YES_NO_TOUCH_MENU_NO:
        ov58_021D2CB0(param0, 4);
        ov58_021D1CDC(param0->unk_2AC, 0);
        Window_EraseMessageBox(&param0->unk_33C, 1);
        ov58_021D2D10(param0);

        if (CommSys_CurNetId() == 0) {
            CommManager_SetMaxNumConnections(CommSys_ConnectedCount() + 1);
            param0->unk_9458 = 1;
        }
        break;
    }

    ov58_021D1D40(param0);
    return param1;
}

int ov58_021D223C(UnkStruct_02095EAC *param0, int param1)
{
    StringTemplate_SetPlayerName(param0->unk_0C, 0, CommInfo_TrainerInfo(0));

    ov58_021D2A98(param0, 3, TEXT_SPEED_FAST);
    ov58_021D2CB0(param0, 16);
    ov58_021D1D40(param0);

    return param1;
}

int ov58_021D2270(UnkStruct_02095EAC *param0, int param1)
{
    if (ov58_021D2B0C(param0->unk_30)) {
        ov58_021D2CB0(param0, 17);
        CommTiming_StartSync(200);
    }

    ov58_021D1D40(param0);
    return param1;
}

int ov58_021D2298(UnkStruct_02095EAC *param0, int param1)
{
    if (CommTiming_IsSyncState(200) || (CommSys_ConnectedCount() == 1)) {
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 16, 1, HEAP_ID_DRAWING);
        param1 = 3;
    }

    ov58_021D1D40(param0);
    return param1;
}

int ov58_021D22D8(UnkStruct_02095EAC *param0, int param1)
{
    return param1;
}

int ov58_021D22DC(UnkStruct_02095EAC *param0, int param1)
{
    ov58_021D2A98(param0, 5, TEXT_SPEED_FAST);
    ov58_021D2CB0(param0, 20);
    ov58_021D1D40(param0);

    return param1;
}

int ov58_021D22FC(UnkStruct_02095EAC *param0, int param1)
{
    if (ov58_021D2B0C(param0->unk_30)) {
        ov58_021D2CB0(param0, 12);
    }

    ov58_021D1D40(param0);
    return param1;
}

int ov58_021D2320(UnkStruct_02095EAC *param0, int param1)
{
    if ((param0->unk_30 != 0xff) && (ov58_021D2B0C(param0->unk_30) == 0)) {
        Text_RemovePrinter(param0->unk_30);
    }

    ov58_021D2A98(param0, 2, TEXT_SPEED_FAST);
    ov58_021D2CB0(param0, 22);
    Sound_PlayEffect(SEQ_SE_DP_BUTTON9_sseq);

    if (CommSys_CurNetId() == 0) {
        ov58_021D2B3C(param0, 0);
    }

    param0->unk_9414 = CommSys_ConnectedCount();
    ov58_021D1D40(param0);

    return param1;
}

int ov58_021D2380(UnkStruct_02095EAC *param0, int param1)
{
    if ((param0->unk_9414 != 0) && (CommSys_ConnectedCount() != param0->unk_9414)) {
        param0->unk_9414 = 0;
    }

    if (ov58_021D2B0C(param0->unk_30)) {
        ov58_021D2CB0(param0, 23);
        param0->unk_374 = 0;
    }

    ov58_021D1D40(param0);
    return param1;
}

int ov58_021D23C8(UnkStruct_02095EAC *param0, int param1)
{
    if ((param0->unk_9414 != 0) && (CommSys_ConnectedCount() != param0->unk_9414)) {
        param0->unk_9414 = 0;
    }

    if ((++param0->unk_374 > 60) && (param0->unk_9414 == 0)) {
        ov58_021D2B2C(param0);
        ov58_021D2CB0(param0, 4);

        if (CommSys_CurNetId() == 0) {
            param0->unk_9458 = 1;
            ov58_021D2B3C(param0, 1);
        }
    }

    ov58_021D1D40(param0);
    return param1;
}

void ov58_021D2434(UnkStruct_02095EAC *param0, int param1, u8 param2)
{
    switch (param1) {
    case 1:
        if ((param0->unk_368 == 6) || (param0->unk_368 == 14)) {
            ov58_021D2D10(param0);
        }

        ov58_021D1CDC(param0->unk_2AC, 0);
        StringTemplate_SetPlayerName(param0->unk_0C, 0, CommInfo_TrainerInfo(param2));

        param0->unk_384 = param2;
        param0->unk_9418 = 0;
        break;
    case 3:
        ov58_021D2B2C(param0);
        break;
    case 21:
        if (param0->unk_9420 == 1) {
            return;
        }

        StringTemplate_SetPlayerName(param0->unk_0C, 0, CommInfo_TrainerInfo(param2));

        if (param2 == CommSys_CurNetId()) {
            return;
        }

        if (CommSys_CurNetId() == 0) {
            param0->unk_9418 &= 0xffff ^ param2;
        }

        if ((param0->unk_368 == 6) || (param0->unk_368 == 14)) {
            ov58_021D2D10(param0);

            Window_CopyToVRAM(&param0->unk_32C);
        }

        ov58_021D1CDC(param0->unk_2AC, 0);
        break;
    case 15:
        break;
    case 8:
        break;
    case 9:
        break;
    default:
        GF_ASSERT("FALSE");
        return;
    }

    ov58_021D2CB0(param0, param1);
}

extern const u8 Unk_ov58_021D2F34[3][8][24];

void ov58_021D2528(Window *param0, void *param1, int param2, int param3, int param4, int param5, int param6, int param7, int param8, int param9)
{
    if (param6 < 0) {
        int v0;

        v0 = param6 * -1;

        if (v0 > param8) {
            v0 = param8;
        }

        param6 = 0;
        param2 += v0;
        param4 -= v0;
        param8 -= v0;
    }

    if (param7 < 0) {
        int v1;

        v1 = param7 * -1;

        if (v1 > param9) {
            v1 = param9;
        }

        param7 = 0;
        param3 += v1;
        param5 -= v1;
        param9 -= v1;
    }

    Window_BlitBitmapRect(param0, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

void ov58_021D25A8(Window *param0, const u8 *param1, int param2, int param3, int *param4, int *param5, int param6, int param7)
{
    int v0, v1, v2, v3;
    int v4 = *param4;
    int v5 = *param5;
    int v6 = param2;
    int v7 = param3;

    if ((param6 == 0) && (param7 == 0)) {
        *param4 = param2;
        *param5 = param3;
        return;
    }

    v0 = MATH_IAbs(v6 - v4);
    v1 = MATH_IAbs(v7 - v5);

    if (v0 > v1) {
        if (v4 > v6) {
            v3 = (v5 > v7) ? 1 : -1;
            v2 = v4;
            v4 = v6;
            v6 = v2;
            v5 = v7;
        } else {
            v3 = (v5 < v7) ? 1 : -1;
        }

        ov58_021D2528(param0, (void *)param1, 0, 0, 6, 6, v4, v5, 6, 6);
        v2 = v0 >> 1;

        while (++v4 <= v6) {
            if ((v2 -= v1) < 0) {
                v2 += v0;
                v5 += v3;
            }

            ov58_021D2528(param0, (void *)param1, 0, 0, 6, 6, v4, v5, 6, 6);
        }
    } else {
        if (v5 > v7) {
            v3 = (v4 > v6) ? 1 : -1;
            v2 = v5;
            v5 = v7;
            v7 = v2;
            v4 = v6;
        } else {
            v3 = (v4 < v6) ? 1 : -1;
        }

        ov58_021D2528(param0, (void *)param1, 0, 0, 6, 6, v4, v5, 6, 6);
        v2 = v1 >> 1;

        while (++v5 <= v7) {
            if ((v2 -= v0) < 0) {
                v2 += v1;
                v4 += v3;
            }

            ov58_021D2528(param0, (void *)param1, 0, 0, 6, 6, v4, v5, 6, 6);
        }
    }

    *param4 = param2;
    *param5 = param3;
}

void ov58_021D2720(UnkStruct_ov58_021D2820 *param0, UnkStruct_ov58_021D2754 *param1)
{
    int v0;

    for (v0 = 0; v0 < 5; v0++) {
        param1[v0].unk_02 = param0[v0].unk_08_3;

        if (param0[v0].unk_08_3 != 0) {
            param1[v0].unk_00 = param0[v0].unk_00[param0[v0].unk_08_3 - 1];
            param1[v0].unk_01 = param0[v0].unk_04[param0[v0].unk_08_3 - 1];
        }
    }
}

void ov58_021D2754(Window *param0, UnkStruct_ov58_021D2820 *param1, UnkStruct_ov58_021D2754 *param2, int param3)
{
    int v0, v1, v2, v3, v4 = 0, v5, v6;
    u32 v7;

    for (v2 = 0; v2 < 5; v2++) {
        if (param1[v2].unk_08_3 != 0) {
            if (param2[v2].unk_02) {
                v5 = param2[v2].unk_00 - 9;
                v6 = param2[v2].unk_01 - 17;
            }

            for (v3 = 0; v3 < param1[v2].unk_08_3; v3++) {
                v0 = param1[v2].unk_00[v3] - 9;
                v1 = param1[v2].unk_04[v3] - 17;

                ov58_021D25A8(param0, Unk_ov58_021D2F34[param1[v2].unk_08_6][param1[v2].unk_08_0], v0, v1, &v5, &v6, v3, param2[v2].unk_02);

                v4 = 1;
            }
        }
    }

    if (v4 && param3) {
        Window_CopyToVRAM(param0);
    }

    ov58_021D2720(param1, param2);

    for (v2 = 0; v2 < 5; v2++) {
        param1[v2].unk_08_3 = 0;
    }
}

void ov58_021D2820(UnkStruct_02095EAC *param0)
{
    int v0;
    UnkStruct_ov58_021D2820 *v1 = param0->unk_43E6;

    for (v0 = 0; v0 < 5; v0++) {
        if (v0 != CommSys_CurNetId()) {
            if ((v1[v0].unk_08_3 != 0) && (CommInfo_TrainerInfo(v0) != NULL)) {
                Sprite_SetDrawFlag(param0->unk_23C[v0], TRUE);
                ov58_021D1A10(param0->unk_23C[v0], v1[v0].unk_00[v1[v0].unk_08_3 - 1], v1[v0].unk_04[v1[v0].unk_08_3 - 1]);
            } else {
                Sprite_SetDrawFlag(param0->unk_23C[v0], FALSE);
            }
        }
    }
}

void ov58_021D2888(u16 *param0)
{
    fx32 v0;
    GXRgb v1;
    int v2, v3, v4;

    *param0 += 20;

    if (*param0 > 360) {
        *param0 = 0;
    }

    v0 = CalcSineDegrees_Wraparound(*param0);
    v3 = 15 + (v0 * 10) / FX32_ONE;
    v1 = GX_RGB(29, v3, 0);

    GX_LoadOBJPltt((u16 *)&v1, 12 * 2, 2);
}

int ov58_021D28C8(void)
{
    int v0, v1;
    TrainerInfo *v2;

    v1 = 0;

    for (v0 = 0; v0 < 5; v0++) {
        v2 = CommInfo_TrainerInfo(v0);

        if (v2 != NULL) {
            v1++;
        }
    }

    return v1;
}

void ov58_021D28E4(Window *param0, int param1, u32 param2, UnkStruct_02095EAC *param3)
{
    int v0, v1 = CommSys_CurNetId();
    int v2;

    if (!ov58_021D2A54(param3)) {
        return;
    }

    for (v0 = 0; v0 < 5; v0++) {
        if (param3->unk_398[v0][0] == NULL) {
            Sprite_SetDrawFlag(param3->unk_274[v0], FALSE);
        } else {
            Sprite_SetDrawFlag(param3->unk_274[v0], TRUE);
        }
    }

    for (v0 = 0; v0 < 5; v0++) {
        Window_FillRectWithColor(&param0[v0], 0, 0, 0, 10 * 8, 2 * 8);
    }

    for (v0 = 0; v0 < 5; v0++) {
        if (param3->unk_398[v0][0] != NULL) {
            TrainerInfo_NameString(param3->unk_398[v0][0], param3->unk_14[v0]);

            if (v1 == v0) {
                Text_AddPrinterWithParamsAndColor(&param0[v0], FONT_MESSAGE, param3->unk_14[v0], 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(3, 4, 15), NULL);
            } else {
                Text_AddPrinterWithParamsAndColor(&param0[v0], FONT_MESSAGE, param3->unk_14[v0], 0, 0, TEXT_SPEED_NO_TRANSFER, param2, NULL);
            }
        }

        Window_CopyToVRAM(&param0[v0]);
    }
}

void ov58_021D29C8(UnkStruct_02095EAC *param0);

int ov58_021D2A30(void);

int ov58_021D2A4C(void);

int ov58_021D2A54(UnkStruct_02095EAC *param0);

void ov58_021D2A98(UnkStruct_02095EAC *param0, int param1, int param2);

int ov58_021D2B0C(int param0);

void ov58_021D2B2C(UnkStruct_02095EAC *param0);

void ov58_021D2B3C(UnkStruct_02095EAC *param0, int param1);

int ov58_021D2B5C(UnkStruct_02095EAC *param0);

void ov58_021D2CB0(UnkStruct_02095EAC *param0, int param1);

void ov58_021D2CB8(UnkStruct_02095EAC *param0, int param1);

BOOL ov58_021D2CEC(UnkStruct_02095EAC *param0, YesNoTouchMenuParams *param1);

void ov58_021D2D10(UnkStruct_02095EAC *param0);

int ov58_021D2D30(UnkStruct_02095EAC *param0);

void ov58_021D2D4C(UnkStruct_ov58_021D2820 *param0, TouchPadDataBuffer *param1, int param2, int param3);

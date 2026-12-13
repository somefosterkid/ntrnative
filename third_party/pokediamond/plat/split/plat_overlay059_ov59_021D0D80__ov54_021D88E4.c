#include "overlay059/ov59_021D0D80.h"

#include <nitro.h>
#include <string.h>

#include "generated/trainer_score_events.h"

#include "struct_decls/struct_020961E8_decl.h"
#include "struct_defs/struct_0203DE34.h"
#include "struct_defs/struct_020961E8_t.h"
#include "struct_defs/struct_02096274.h"

#include "overlay059/ov59_021D2F88.h"
#include "overlay059/struct_ov59_021D109C.h"

#include "appearance.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "font.h"
#include "game_options.h"
#include "game_records.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "journal.h"
#include "math_util.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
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
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_020363E8.h"
#include "unk_02038ED4.h"
#include "unk_0205C22C.h"
#include "unk_020961E8.h"
#include "vram_transfer.h"
#include "wireless_manager.h"

void ov59_021D1100(void *param0);
void ov59_021D1128(void);
void ov59_021D1148(BgConfig *param0);
void ov59_021D1250(UnkStruct_020961E8 *param0, NARC *param1);
void ov59_021D131C(UnkStruct_020961E8 *param0);
void ov59_021D1354(BgConfig *param0);
void ov59_021D1388(UnkStruct_020961E8 *param0, NARC *param1);
void ov59_021D1474(void);
void ov59_021D14A4(UnkStruct_020961E8 *param0, NARC *param1);
void ov59_021D1598(UnkStruct_020961E8 *param0);
void ov59_021D16A0(UnkStruct_020961E8 *param0, ApplicationManager *appMan);
void ov59_021D17C8(UnkStruct_020961E8 *param0);
void ov59_021D1994(UnkStruct_020961E8 *unused);
void ov59_021D23B0(u16 *param0);
BOOL ov59_021D2418(Window *param0, int unused, u32 param2, UnkStruct_020961E8 *param3);
BOOL ov59_021D254C(UnkStruct_020961E8 *param0);
void ov59_021D2628(UnkStruct_020961E8 *param0, int param1, int param2);
int ov59_021D26B8(int param0);
void ov59_021D26D8(UnkStruct_020961E8 *param0);
int ov59_021D23FC(void);
int ov59_021D2528(void);
void ov59_021D2524(UnkStruct_020961E8 *unused);
void ov59_021D1784(Window *param0, String *param1, int param2);
void ov59_021D19B0(UnkStruct_020961E8 *param0, int param1);
void ov59_021D26E8(UnkStruct_020961E8 *param0);
void ov59_021D27FC(UnkStruct_020961E8 *param0, NARC *param1);
void ov59_021D28A4(UnkStruct_020961E8 *param0);
void ov59_021D2860(NNSG2dCharacterData *param0[2], NNSG2dPaletteData *param1[2], int param2, int param3, int param4);
void ov59_021D109C(SysTask *sysTask, void *param1);
int ov59_021D28D4(UnkStruct_020961E8 *param0);
void ov59_021D28D8(UnkStruct_020961E8 *param0, int param1);
int ov59_021D292C(UnkStruct_020961E8 *param0, int param1);
void ov59_021D1864(UnkStruct_020961E8 *param0);
int ov59_021D17F8(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1838(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1D14(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1D70(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1DA0(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1C64(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1C34(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1A14(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1A44(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1B74(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1B8C(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1C14(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1E98(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1EB8(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1EF4(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1F24(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1FD0(UnkStruct_020961E8 *param0, int param1);
int ov59_021D2044(UnkStruct_020961E8 *param0, int param1);
int ov59_021D2064(UnkStruct_020961E8 *param0, int param1);
int ov59_021D20A4(UnkStruct_020961E8 *param0, int param1);
int ov59_021D20D0(UnkStruct_020961E8 *param0, int param1);
int ov59_021D19C0(UnkStruct_020961E8 *param0, int param1);
int ov59_021D20F4(UnkStruct_020961E8 *param0, int param1);
int ov59_021D2190(UnkStruct_020961E8 *param0, int param1);
int ov59_021D2154(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1998(UnkStruct_020961E8 *param0, int param1);
int ov59_021D19E4(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1DC8(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1E0C(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1E7C(UnkStruct_020961E8 *param0, int param1);
int ov59_021D2020(UnkStruct_020961E8 *param0, int param1);

extern int (*Unk_ov59_021D3480[31])(UnkStruct_020961E8 *, int);

int ov59_021D0D80(ApplicationManager *appMan, int *param1);

int ov59_021D0F00(ApplicationManager *appMan, int *param1);

int ov59_021D0FF4(ApplicationManager *appMan, int *unused);

extern const u8 Unk_ov59_021D329A[5][2];

void ov59_021D109C(SysTask *sysTask, void *param1);

void ov59_021D1100(void *param0);

void ov59_021D1128(void);

void ov59_021D1148(BgConfig *param0);

void ov59_021D1250(UnkStruct_020961E8 *param0, NARC *param1);

void ov59_021D131C(UnkStruct_020961E8 *param0);

void ov59_021D1354(BgConfig *param0);

void ov59_021D1388(UnkStruct_020961E8 *param0, NARC *param1);

void ov59_021D1474(void);

void ov59_021D14A4(UnkStruct_020961E8 *param0, NARC *param1);

extern const u16 Unk_ov59_021D32C4[6][2];

void ov59_021D1598(UnkStruct_020961E8 *param0);

void ov59_021D16A0(UnkStruct_020961E8 *param0, ApplicationManager *appMan);

void ov59_021D1784(Window *param0, String *param1, int param2);

void ov59_021D17C8(UnkStruct_020961E8 *param0);

int ov59_021D17F8(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1838(UnkStruct_020961E8 *param0, int param1);

void ov59_021D1864(UnkStruct_020961E8 *param0);

void ov59_021D1994(UnkStruct_020961E8 *unused);

int ov59_021D1998(UnkStruct_020961E8 *param0, int param1);

void ov59_021D19B0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D19C0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D19E4(UnkStruct_020961E8 *param0, int param1);

extern const WindowTemplate Unk_ov59_021D3288;

int ov59_021D1A14(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1A44(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1B74(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1B8C(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1C14(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1C34(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1C64(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1D14(UnkStruct_020961E8 *param0, int param1);

void ov59_021D1D40(UnkStruct_020961E8 *param0);

int ov59_021D1D70(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1DA0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1DC8(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1E0C(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1E7C(UnkStruct_020961E8 *param0, const int param1);

int ov59_021D1E98(UnkStruct_020961E8 *param0, const int param1);

int ov59_021D1EB8(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1EF4(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1F24(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1FD0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2020(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2044(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2064(UnkStruct_020961E8 *param0, int param1);

int ov59_021D20A4(UnkStruct_020961E8 *param0, int param1);

int ov59_021D20D0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D20F4(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2154(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2190(UnkStruct_020961E8 *param0, int param1);

void ov59_021D2204(UnkStruct_020961E8 *param0, int param1, u8 param2)
{
    switch (param1) {
    case 2:
        ov59_021D26D8(param0);
        break;
    case 13:
        if (param0->unk_384 != NULL) {
            Menu_DestroyForExit(param0->unk_384, 51);
            param0->unk_384 = NULL;
        }
        break;
    case 25:
        if (ov59_021D26B8(param0->unk_4C) == 0) {
            Text_RemovePrinter(param0->unk_4C);
        }

        ov59_021D2628(param0, 12, 0);

        if (param0->unk_384 != NULL) {
            Menu_DestroyForExit(param0->unk_384, 51);
            param0->unk_384 = NULL;
        }
        break;
    case 19:
        if (param0->unk_4AB8 == 1) {
            return;
        }

        StringTemplate_SetPlayerName(param0->unk_24, 0, CommInfo_TrainerInfo(param2));

        if (param2 == CommSys_CurNetId()) {
            return;
        }

        if (param0->unk_384 != NULL) {
            Menu_DestroyForExit(param0->unk_384, 51);
            param0->unk_384 = NULL;
        }

        if (CommSys_CurNetId() == 0) {
            param0->unk_4AB4 &= 0xffff ^ param2;
        }

        break;
    case 7:
        break;
    case 8:
        break;
    default:
        GF_ASSERT("FALSE");
        return;
    }

    param0->unk_3A8 = param1;
}

void ov59_021D22EC(UnkStruct_020961E8 *param0, int param1, u8 param2)
{
    if (param0->unk_3A8 == 3) {
        switch (param1) {
        case 1:
            StringTemplate_SetPlayerName(param0->unk_24, 0, CommInfo_TrainerInfo(param2));
            ov59_021D28D8(param0, 1);

            param0->unk_3A8 = param1;
            param0->unk_4AAC = CommSys_ConnectedCount();
            param0->unk_4AB4 = 0;

            if (CommSys_CurNetId() == 0) {
                int v0 = 1;
                CommSys_SendData(117, &v0, 1);
            }
            break;
        case 19:
            StringTemplate_SetPlayerName(param0->unk_24, 0, CommInfo_TrainerInfo(param2));

            if (param2 == CommSys_CurNetId()) {
                return;
            }

            if (CommSys_CurNetId() == 0) {
                param0->unk_4AB4 &= 0xffff ^ param2;
            }

            param0->unk_3A8 = param1;
            break;
        default:
            GF_ASSERT(FALSE);
        }
    } else if (param1 == 1) {
        param0->unk_4AB4 = 0;
        param0->unk_4AAC = CommSys_ConnectedCount();
    }
}

void ov59_021D23B0(u16 *param0)
{
    *param0 += 10;

    if (*param0 > 360) {
        *param0 = 0;
    }

    fx32 v0 = CalcSineDegrees_Wraparound(*param0);
    int v3 = 15 + (v0 * 10) / FX32_ONE;
    GXRgb v1 = GX_RGB(29, v3, 0);

    GX_LoadOBJPltt((u16 *)&v1, 5 * 2, 2);
    GX_LoadOBJPltt((u16 *)&v1, (5 + 16) * 2, 2);
}

int ov59_021D23FC(void)
{
    int i, v1 = 0;

    for (i = 0; i < 5; i++) {
        TrainerInfo *trainerInfo = CommInfo_TrainerInfo(i);

        if (trainerInfo != NULL) {
            v1++;
        }
    }

    return v1;
}

BOOL ov59_021D2418(Window *param0, int unused, u32 param2, UnkStruct_020961E8 *param3)
{
    int i;
    const int v1 = CommSys_CurNetId();
    String *v2 = NULL;

    if (!ov59_021D254C(param3)) {
        return 0;
    }

    Window_FillTilemap(&param0[0], 0x0);

    for (i = 0; i < 5; i++) {
        if (param3->unk_3C8[i][0] != NULL) {
            u16 v3 = TrainerInfo_ID_LowHalf(param3->unk_3C8[i][0]);

            TrainerInfo_NameString(param3->unk_3C8[i][0], param3->unk_2C[i]);
            StringTemplate_SetNumber(param3->unk_24, 0, v3, 5, 2, 1);

            v2 = MessageUtil_ExpandedString(param3->unk_24, param3->unk_28, 1, HEAP_ID_51);

            if (v1 == i) {
                Text_AddPrinterWithParamsAndColor(&param0[0], FONT_SYSTEM, param3->unk_2C[i], 5, 1 + i * 18, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(2, 3, 0), NULL);
                Text_AddPrinterWithParamsAndColor(&param0[0], FONT_SYSTEM, v2, 5 + 13 * 5, 1 + i * 18, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(2, 3, 0), NULL);
            } else {
                Text_AddPrinterWithParamsAndColor(&param0[0], FONT_SYSTEM, param3->unk_2C[i], 5, 1 + i * 18, TEXT_SPEED_NO_TRANSFER, param2, NULL);
                Text_AddPrinterWithParamsAndColor(&param0[0], FONT_SYSTEM, v2, 5 + 13 * 5, 1 + i * 18, TEXT_SPEED_NO_TRANSFER, param2, NULL);
            }

            String_Free(v2);
        }
    }

    Window_CopyToVRAM(&param0[0]);

    return 1;
}

void ov59_021D2524(UnkStruct_020961E8 *unused)
{
}

int ov59_021D2528(void)
{
    int v0, v1;

    for (v1 = 0, v0 = 0; v0 < 5; v0++) {
        if (CommInfo_TrainerInfo(v0) != NULL) {
            v1++;
        }
    }

    return v1;
}

int ov59_021D2544(void)
{
    return ov59_021D2528();
}

BOOL ov59_021D254C(UnkStruct_020961E8 *param0);

void ov59_021D2628(UnkStruct_020961E8 *param0, int param1, int param2);

int ov59_021D26B8(int param0);

void ov59_021D26D8(UnkStruct_020961E8 *param0);

void ov59_021D26E8(UnkStruct_020961E8 *param0);

void ov59_021D27FC(UnkStruct_020961E8 *param0, NARC *param1);

extern const u16 Unk_ov59_021D3290[5];

void ov59_021D2860(NNSG2dCharacterData *param0[2], NNSG2dPaletteData *param1[2], int param2, int param3, int param4);

void ov59_021D28A4(UnkStruct_020961E8 *param0);

int ov59_021D28D4(UnkStruct_020961E8 *param0);

void ov59_021D28D8(UnkStruct_020961E8 *param0, int param1);

int ov59_021D292C(UnkStruct_020961E8 *param0, int param1);

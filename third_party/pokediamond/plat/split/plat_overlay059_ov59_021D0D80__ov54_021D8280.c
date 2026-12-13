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

int ov59_021D1B74(UnkStruct_020961E8 *param0, int param1)
{
    param0->unk_4AC2 = 0;
    ov59_021D1994(param0);

    return param1;
}

int ov59_021D1B8C(UnkStruct_020961E8 *param0, int param1)
{
    if ((param0->unk_4AC0 != CommSys_ConnectedCount()) || (param0->unk_4AC0 != ov59_021D2528())) {
        param0->unk_4AC2 = 0;
        param0->unk_3A8 = 8;
        ov59_021D1994(param0);
        return param1;
    }

    param0->unk_4AC2++;

    if (param0->unk_4AC2 > 30) {
        UnkStruct_02096274 v0;

        MI_CpuClear8(&v0, sizeof(UnkStruct_02096274));

        v0.unk_02 = 1;
        v0.unk_00 = CommSys_CurNetId();

        CommSys_SendData(112, &v0, sizeof(UnkStruct_02096274));

        param0->unk_4AC2 = 0;
        param0->unk_3A8 = 9;
    }

    ov59_021D1994(param0);
    return param1;
}

int ov59_021D1C14(UnkStruct_020961E8 *param0, int param1)
{
    param0->unk_4AB8 = 0;

    ov59_021D19B0(param0, 0);
    ov59_021D1994(param0);

    return param1;
}

int ov59_021D1C34(UnkStruct_020961E8 *param0, int param1)
{
    param0->unk_384 = Menu_MakeYesNoChoice(param0->unk_00, &Unk_ov59_021D3288, 1 + (18 + 12), 11, 51);
    param0->unk_3A8 = 23;

    ov59_021D1994(param0);

    return param1;
}

int ov59_021D1C64(UnkStruct_020961E8 *param0, int param1)
{
    if ((ov59_021D2528() != param0->unk_4AAC) || (param0->unk_4AB4 != 0)) {
        if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_KEY_UP | PAD_KEY_DOWN)) {
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
        }

        ov59_021D1994(param0);
        return param1;
    }

    u32 v1 = Menu_ProcessInputAndHandleExit(param0->unk_384, 51);

    if (v1 != 0xffffffff) {
        if (v1 == 0xfffffffe) {
            int v2 = 0;

            CommSys_SendData(117, &v2, 1);
            ov59_021D28D8(param0, 1);
            ov59_021D19B0(param0, 0);
        } else {
            if (CommSys_CurNetId() == 0) {
                param0->unk_3A8 = 24;
                param0->unk_4ABA = ov59_021D2528();
            } else {
                GF_ASSERT(FALSE);
            }
        }

        param0->unk_384 = NULL;
    }

    ov59_021D1994(param0);

    return param1;
}

int ov59_021D1D14(UnkStruct_020961E8 *param0, int param1)
{
    if (param0->unk_4ABB == 0) {
        if (CommSys_SendData(115, NULL, 0) == 1) {
            param0->unk_4ABB = 1;
        }
    }

    return param1;
}

void ov59_021D1D40(UnkStruct_020961E8 *param0)
{
    MessageLoader_GetString(param0->unk_28, 18, param0->unk_48);
    ov59_021D1784(&param0->unk_36C, param0->unk_48, TEXT_SPEED_INSTANT);
    Sprite_SetAnim(param0->unk_28C[0], 37);

    param0->unk_0C.unk_00 = 1;
}

int ov59_021D1D70(UnkStruct_020961E8 *param0, int param1)
{
    if ((CommSys_CurNetId() == 0) && (CommSys_ConnectedCount() != param0->unk_4ABA)) {
        (void)0;
    }

    if (CommSys_ConnectedCount() == param0->unk_4A98) {
        param0->unk_3A8 = 26;

        for (int i = 0; i < 5; i++) {
            (void)0;
        }
    }

    return param1;
}

int ov59_021D1DA0(UnkStruct_020961E8 *param0, int param1)
{
    ov59_021D313C(param0->saveData, param0->unk_FD8);

    param0->unk_3A8 = 27;

    return param1;
}

int ov59_021D1DC8(UnkStruct_020961E8 *param0, int param1)
{
    gSystem.inhibitReset = 1;

    void *journalEntryOnlineEvent = JournalEntry_CreateEventMixedRecords(51);

    JournalEntry_SaveData(param0->unk_08->journalEntry, journalEntryOnlineEvent, JOURNAL_ONLINE_EVENT);
    GameRecords_IncrementTrainerScore(param0->unk_08->records, TRAINER_SCORE_EVENT_UNK_20);
    sub_02038ED4(&param0->unk_404);

    param0->unk_3A8 = 28;
    return param1;
}

int ov59_021D1E0C(UnkStruct_020961E8 *param0, int param1)
{
    if ((CommSys_CurNetId() == 0) && (CommSys_ConnectedCount() != param0->unk_4ABA)) {
        (void)0;
    }

    if (sub_02038EDC(param0->unk_08->saveData, 2, &param0->unk_404)) {
        Sound_StopEffect(1624, 8);
        ov59_021D2628(param0, 13, 0);
        ov59_021D19B0(param0, 29);
        Sprite_SetAnim(param0->unk_28C[0], 0);

        param0->unk_0C.unk_00 = 0;
        param0->unk_3B4 = 0;
        gSystem.inhibitReset = 0;
        param0->unk_4AA4 = 0;
    }

    return param1;
}

int ov59_021D1E7C(UnkStruct_020961E8 *param0, const int param1)
{
    if (param0->unk_3B4++ > 60) {
        param0->unk_3A8 = 15;
    }

    return param1;
}

int ov59_021D1E98(UnkStruct_020961E8 *param0, const int param1)
{
    ov59_021D2628(param0, 5, 0);
    ov59_021D19B0(param0, 10);
    ov59_021D1994(param0);

    return param1;
}

int ov59_021D1EB8(UnkStruct_020961E8 *param0, int param1)
{
    if (++param0->unk_3B4 > 60) {
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 16, 1, HEAP_ID_51);
        param1 = 3;
    }

    ov59_021D1994(param0);
    return param1;
}

int ov59_021D1EF4(UnkStruct_020961E8 *param0, int param1)
{
    param0->unk_384 = Menu_MakeYesNoChoice(param0->unk_00, &Unk_ov59_021D3288, 1 + (18 + 12), 11, 51);
    param0->unk_3A8 = 12;

    ov59_021D1994(param0);

    return param1;
}

int ov59_021D1F24(UnkStruct_020961E8 *param0, int param1)
{
    if ((param0->unk_4AAC != ov59_021D2528()) || (param0->unk_4AB4 != 0)) {
        if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_KEY_UP | PAD_KEY_DOWN)) {
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
        }

        ov59_021D1994(param0);
        return param1;
    }

    int v0 = Menu_ProcessInputAndHandleExit(param0->unk_384, 51);

    if (v0 != 0xffffffff) {
        if (v0 == 0xfffffffe) {
            int v1 = 0;

            param0->unk_3A8 = 0;

            CommSys_SendData(117, &v1, 1);
            ov59_021D28D8(param0, 1);
        } else {
            param0->unk_3A8 = 13;
            CommSys_SendData(113, NULL, 0);
            StringTemplate_SetPlayerName(param0->unk_24, 0, CommInfo_TrainerInfo(0));
        }

        param0->unk_384 = NULL;
    }

    ov59_021D1994(param0);
    return param1;
}

int ov59_021D1FD0(UnkStruct_020961E8 *param0, int param1)
{
    if (CommSys_CurNetId() == 0) {
        ov59_021D2628(param0, 5, 0);
    } else {
        StringTemplate_SetPlayerName(param0->unk_24, 0, CommInfo_TrainerInfo(0));
        ov59_021D2628(param0, 16, 0);
    }

    ov59_021D19B0(param0, 14);
    param0->unk_3B4 = 0;

    ov59_021D1994(param0);

    return param1;
}

int ov59_021D2020(UnkStruct_020961E8 *param0, int param1)
{
    param0->unk_3B4++;

    if (param0->unk_3B4 > 45) {
        param0->unk_3A8 = 15;
    }

    ov59_021D1994(param0);
    return param1;
}

int ov59_021D2044(UnkStruct_020961E8 *param0, int param1)
{
    CommTiming_StartSync(201);
    param0->unk_3A8 = 16;
    ov59_021D1994(param0);

    return param1;
}

int ov59_021D2064(UnkStruct_020961E8 *param0, int param1)
{
    if (CommTiming_IsSyncState(201)) {
        CommManager_SetErrorHandling(0, 0);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 16, 1, HEAP_ID_51);

        param1 = 3;
    }

    ov59_021D1994(param0);
    return param1;
}

int ov59_021D20A4(UnkStruct_020961E8 *param0, int param1);

int ov59_021D20D0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D20F4(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2154(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2190(UnkStruct_020961E8 *param0, int param1);

void ov59_021D2204(UnkStruct_020961E8 *param0, int param1, u8 param2);

void ov59_021D22EC(UnkStruct_020961E8 *param0, int param1, u8 param2);

void ov59_021D23B0(u16 *param0);

int ov59_021D23FC(void);

BOOL ov59_021D2418(Window *param0, int unused, u32 param2, UnkStruct_020961E8 *param3);

void ov59_021D2524(UnkStruct_020961E8 *unused);

int ov59_021D2528(void);

int ov59_021D2544(void);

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

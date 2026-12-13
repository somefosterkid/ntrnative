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

int ov58_021D0F08(ApplicationManager *appMan, int *param1)
{
    UnkStruct_02095EAC *v0 = ApplicationManager_Data(appMan);

    if ((CommSys_CurNetId() == 0) && (v0->unk_9418 != 0)) {
        v0->unk_9418 &= WirelessManager_GetConnectedBitmap();
    }

    v0->unk_364 = *param1;

    ov58_021D2CB8(v0, *param1);

    switch (*param1) {
    case 0:
        if (IsScreenFadeDone()) {
            if (CommSys_CurNetId() != 0) {
                if (ov58_021D2A30() >= 2) {
                    CommSys_SendData(128, NULL, 0);
                    *param1 = 1;
                }
                break;
            } else {
                *param1 = 1;
            }
        }
        break;
    case 1:
        if (Unk_ov58_021D3180[v0->unk_368].unk_00 != NULL) {
            *param1 = Unk_ov58_021D3180[v0->unk_368].unk_00(v0, *param1);
        }

        ov58_021D28E4(v0->unk_2DC, 0, TEXT_COLOR(14, 13, 15), v0);

        if (CommSys_CurNetId() == 0) {
            int v1 = ov58_021D2B5C(v0);

            if (*param1 == 1) {
                *param1 = v1;
            }
        }

        ov58_021D2888(&v0->unk_43D8);
        break;
    case 2:
        if ((Unk_ov58_021D3180[v0->unk_368].unk_00 != NULL) && Unk_ov58_021D3180[v0->unk_368].unk_04) {
            *param1 = Unk_ov58_021D3180[v0->unk_368].unk_00(v0, *param1);
        }
        break;
    case 3:
        if (IsScreenFadeDone()) {
            return 1;
        }
        break;
    }

    SpriteList_Update(v0->unk_34);

    return 0;
}

int ov58_021D1018(ApplicationManager *appMan, int *param1)
{
    UnkStruct_02095EAC *v0 = ApplicationManager_Data(appMan);
    UnkStruct_0203DDFC *v1 = (UnkStruct_0203DDFC *)ApplicationManager_Args(appMan);
    int v2;
    void *journalEntryOnlineEvent;

    switch (*param1) {
    case 0:
        journalEntryOnlineEvent = JournalEntry_CreateEventDrewPictures(39);

        JournalEntry_SaveData(v1->unk_04, journalEntryOnlineEvent, JOURNAL_ONLINE_EVENT);
        SetVBlankCallback(NULL, NULL);
        SpriteTransfer_ResetCharTransfer(v0->unk_1D4[0][0]);
        SpriteTransfer_ResetCharTransfer(v0->unk_1D4[1][0]);
        SpriteTransfer_ResetPlttTransfer(v0->unk_1D4[0][1]);
        SpriteTransfer_ResetPlttTransfer(v0->unk_1D4[1][1]);

        for (v2 = 0; v2 < 4; v2++) {
            SpriteResourceCollection_Delete(v0->unk_1C4[v2]);
        }

        SpriteList_Delete(v0->unk_34);
        RenderOam_Free();
        CharTransfer_Free();
        PlttTransfer_Free();

        ov58_021D19D4(v0);
        ov58_021D13F0(v0->unk_00);

        DisableTouchPad();
        MessageLoader_Free(v0->unk_10);
        StringTemplate_Free(v0->unk_0C);
        (*param1)++;
        break;
    case 1:
        CommManager_SetMaxNumConnections(1);
        CommManager_UnionRestartSearch();
        sub_0205C2C8(v1->unk_00);

        GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);

        UnionRoom_SetStatus(UR_STATUS_NONE);
        sub_02033ED4(0);
        (*param1)++;
        break;
    case 2:
        if (v0->unk_9464) {
            if (WirelessManager_GetConnectedBitmap() == 1) {
                (*param1)++;
            }
        } else {
            (*param1)++;
        }
        break;
    case 3:
        CommManager_SetMaxNumConnections(2);

        ov58_021D13B4(v0);

        Heap_Free(v0->unk_08);
        ApplicationManager_FreeData(appMan);
        SetVBlankCallback(NULL, NULL);
        Heap_Destroy(HEAP_ID_DRAWING);
        CommManager_SetMaxNumConnections(2);

        return 1;
    }

    return 0;
}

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

int ov58_021D22D8(UnkStruct_02095EAC *param0, int param1);

int ov58_021D22DC(UnkStruct_02095EAC *param0, int param1);

int ov58_021D22FC(UnkStruct_02095EAC *param0, int param1);

int ov58_021D2320(UnkStruct_02095EAC *param0, int param1);

int ov58_021D2380(UnkStruct_02095EAC *param0, int param1);

int ov58_021D23C8(UnkStruct_02095EAC *param0, int param1);

void ov58_021D2434(UnkStruct_02095EAC *param0, int param1, u8 param2);

extern const u8 Unk_ov58_021D2F34[3][8][24];

void ov58_021D2528(Window *param0, void *param1, int param2, int param3, int param4, int param5, int param6, int param7, int param8, int param9);

void ov58_021D25A8(Window *param0, const u8 *param1, int param2, int param3, int *param4, int *param5, int param6, int param7);

void ov58_021D2720(UnkStruct_ov58_021D2820 *param0, UnkStruct_ov58_021D2754 *param1);

void ov58_021D2754(Window *param0, UnkStruct_ov58_021D2820 *param1, UnkStruct_ov58_021D2754 *param2, int param3);

void ov58_021D2820(UnkStruct_02095EAC *param0);

void ov58_021D2888(u16 *param0);

int ov58_021D28C8(void);

void ov58_021D28E4(Window *param0, int param1, u32 param2, UnkStruct_02095EAC *param3);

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

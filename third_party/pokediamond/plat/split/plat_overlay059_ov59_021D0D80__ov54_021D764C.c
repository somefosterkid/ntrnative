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

int ov59_021D0F00(ApplicationManager *appMan, int *param1)
{
    UnkStruct_020961E8 *v0 = ApplicationManager_Data(appMan);

    if ((CommSys_CurNetId() == 0) && (v0->unk_4AB4 != 0)) {
        v0->unk_4AB4 &= WirelessManager_GetConnectedBitmap();
    }

    switch (*param1) {
    case 0:
        if (IsScreenFadeDone()) {
            *param1 = 1;

            if (CommSys_CurNetId() != 0) {
                if (ov59_021D2528() > 2) {
                    CommSys_SendData(114, NULL, 0);
                }
            }
        }
        break;
    case 1:
        if (Unk_ov59_021D3480[v0->unk_3A8] != NULL) {
            *param1 = (*Unk_ov59_021D3480[v0->unk_3A8])(v0, *param1);
        }

        if (v0->unk_4AA4 == 0) {
            ov59_021D2418(v0->unk_2FC, 0, TEXT_COLOR(1, 3, 0), v0);
        }

        ov59_021D26E8(v0);

        if (CommSys_CurNetId() == 0) {
            int v1 = ov59_021D292C(v0, 1);

            if (*param1 == 1) {
                *param1 = v1;
            }
        }
        break;
    case 2:
        if (Unk_ov59_021D3480[v0->unk_3A8] != NULL) {
            *param1 = (*Unk_ov59_021D3480[v0->unk_3A8])(v0, *param1);
        }
        break;
    case 3:
        if (IsScreenFadeDone()) {
            return 1;
        }
        break;
    }

    SpriteList_Update(v0->unk_50);

    return 0;
}

int ov59_021D0FF4(ApplicationManager *appMan, int *unused)
{
    UnkStruct_020961E8 *v0 = ApplicationManager_Data(appMan);

    SysTask_Done(v0->unk_20);
    SpriteTransfer_ResetCharTransfer(v0->unk_1F0[2][0]);
    SpriteTransfer_ResetPlttTransfer(v0->unk_1F0[2][1]);

    for (int i = 0; i < 4; i++) {
        SpriteResourceCollection_Delete(v0->unk_1E0[i]);
    }

    SpriteList_Delete(v0->unk_50);
    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();

    ov59_021D17C8(v0);
    ov59_021D1354(v0->unk_00);

    CommManager_SetMaxNumConnections(2);
    CommManager_UnionRestartSearch();
    sub_0205C2C8(v0->unk_08->unk_04);
    MessageLoader_Free(v0->unk_28);
    StringTemplate_Free(v0->unk_24);

    ov59_021D131C(v0);
    ApplicationManager_FreeData(appMan);

    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);

    UnionRoom_SetStatus(UR_STATUS_NONE);
    SetVBlankCallback(NULL, NULL);
    Heap_Destroy(HEAP_ID_51);

    return 1;
}

extern const u8 Unk_ov59_021D329A[5][2];

void ov59_021D109C(SysTask *sysTask, void *param1)
{
    UnkStruct_020961E8 *v0 = (UnkStruct_020961E8 *)param1;
    UnkStruct_ov59_021D109C *v1 = &v0->unk_0C;

    if (v1->unk_00) {
        if (v1->unk_08 > Unk_ov59_021D329A[v1->unk_04][0]) {
            u16 *v2;

            v1->unk_08 = 0;
            v1->unk_04++;

            if (Unk_ov59_021D329A[v1->unk_04][1] == 0xff) {
                v1->unk_04 = 0;
            }

            v2 = (u16 *)v1->unk_10->pRawData;
            GX_LoadOBJPltt(&v2[16 * Unk_ov59_021D329A[v1->unk_04][1]], 0, 32);
        } else {
            v0->unk_0C.unk_08++;
        }

        ov59_021D23B0(&v0->unk_408);
    }
}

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

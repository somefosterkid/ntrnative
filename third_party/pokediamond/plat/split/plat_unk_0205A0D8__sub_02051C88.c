#include "unk_0205A0D8.h"

#include <nitro.h>
#include <string.h>

#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "applications/pokemon_summary_screen/main.h"
#include "field/field_system.h"
#include "functypes/funcptr_0205AB10.h"
#include "overlay005/fieldmap.h"

#include "bag.h"
#include "battle_regulation.h"
#include "bg_window.h"
#include "colored_arrow.h"
#include "comm_manager.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "dexmode_checker.h"
#include "field_comm_manager.h"
#include "field_message.h"
#include "field_system.h"
#include "field_task.h"
#include "heap.h"
#include "map_object.h"
#include "message.h"
#include "party.h"
#include "player_avatar.h"
#include "pokemon.h"
#include "render_window.h"
#include "ribbon_save_data.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "trainer_case.h"
#include "trainer_info.h"
#include "unk_020363E8.h"
#include "unk_0203D1B8.h"
#include "unk_020655F4.h"

#include "constdata/const_020F410C.h"

typedef struct {
    PokemonSummary *unk_00;
    PartyMenu *partyMenu;
    UnkFuncPtr_0205AB10 *unk_08;
    String *unk_0C;
    String *unk_10;
    Window unk_14;
    FieldSystem *fieldSystem;
    StringTemplate *unk_28;
    MessageLoader *unk_2C;
    int unk_30;
    int unk_34;
    int unk_38;
    u8 unk_3C;
    u8 unk_3D[6];
    u8 unk_43;
    u8 unk_44;
    u8 *unk_48;
    u8 *unk_4C;
    Party *unk_50;
    Window unk_54;
    Window unk_64;
    TrainerInfo *unk_74;
    ColoredArrow *unk_78;
    Window *unk_7C;
    u8 unk_80;
    s8 unk_81;
    u8 unk_82;
    u8 unk_83;
    u8 unk_84;
    u8 unk_85;
    u16 unk_86;
    u8 unk_88;
    u8 unk_89;
} UnkStruct_0205A0D8;

typedef struct {
    u32 unk_00;
} UnkStruct_0205AD20;

typedef struct {
    String *unk_00;
    String *unk_04;
    Window unk_08;
    StringTemplate *unk_18;
    MessageLoader *unk_1C;
    int unk_20;
    int unk_24;
    int unk_28;
} UnkStruct_0205B2D4;

void sub_0205AC28(UnkStruct_0205A0D8 *param0);
void sub_0205AC80(UnkStruct_0205A0D8 *param0, BOOL param1);
BOOL sub_0205ACC8(UnkStruct_0205A0D8 *param0);
BOOL sub_0205AD10(UnkStruct_0205A0D8 *param0);
void sub_0205ADF8(UnkStruct_0205A0D8 *param0, int param1);
int sub_0205AFE4(UnkStruct_0205A0D8 *param0);
void sub_0205B0B4(UnkStruct_0205A0D8 *param0);
BOOL sub_0205AD34(UnkStruct_0205A0D8 *param0);
BOOL sub_0205AD70(UnkStruct_0205A0D8 *param0);
void sub_0205ADAC(UnkStruct_0205A0D8 *param0);
void sub_0205AD80(UnkStruct_0205A0D8 *param0);
int sub_0205AA50(UnkStruct_0205A0D8 *param0, const String *param1);
void sub_0205AAA0(UnkStruct_0205A0D8 *param0, BOOL param1);
void sub_0205AF18(UnkStruct_0205A0D8 *param0, int param1);
BOOL sub_0205AD20(UnkStruct_0205A0D8 *param0);

void sub_0205A0D8(UnkStruct_0205A0D8 *param0, FieldSystem *fieldSystem, Party *param2, int slot, int param4, enum HeapID heapID);

void sub_0205A164(UnkStruct_0205A0D8 *param0, enum HeapID heapID);

BOOL sub_0205A258(UnkStruct_0205A0D8 *param0, FieldSystem *fieldSystem);

BOOL sub_0205A2B0(UnkStruct_0205A0D8 *param0, FieldSystem *fieldSystem);

BOOL sub_0205A2DC(UnkStruct_0205A0D8 *param0);

BOOL sub_0205A2FC(void);

BOOL sub_0205A324(FieldTask *param0);

int sub_0205AA50(UnkStruct_0205A0D8 *param0, const String *param1);

void sub_0205AAA0(UnkStruct_0205A0D8 *param0, BOOL param1);

void sub_0205AB10(FieldSystem *fieldSystem, UnkFuncPtr_0205AB10 *param1);

void sub_0205AC28(UnkStruct_0205A0D8 *param0);

UnkStruct_0205A0D8 *sub_0205AC74(FieldSystem *fieldSystem);

void sub_0205AC80(UnkStruct_0205A0D8 *param0, BOOL param1);

BOOL sub_0205ACC8(UnkStruct_0205A0D8 *param0);

BOOL sub_0205AD10(UnkStruct_0205A0D8 *param0);

BOOL sub_0205AD20(UnkStruct_0205A0D8 *param0);

BOOL sub_0205AD34(UnkStruct_0205A0D8 *param0);

BOOL sub_0205AD70(UnkStruct_0205A0D8 *param0);

void sub_0205AD80(UnkStruct_0205A0D8 *param0);

void sub_0205ADAC(UnkStruct_0205A0D8 *param0);

void sub_0205ADF8(UnkStruct_0205A0D8 *param0, int param1);

void sub_0205AF18(UnkStruct_0205A0D8 *param0, int param1)
{
    Window *v0 = &(param0->unk_64);

    if (Window_IsInUse(v0) == 0) {
        int v1;

        Window_Add(param0->fieldSystem->bgConfig, v0, 3, 20, 11, 11, 6, 13, 90);
        LoadStandardWindowGraphics(param0->fieldSystem->bgConfig, 3, 1, 11, 0, HEAP_ID_FIELD1);
        Window_FillTilemap(v0, 15);

        for (v1 = 0; v1 < 3; v1++) {
            MessageLoader_GetString(param0->unk_2C, 22 + v1, param0->unk_0C);
            Text_AddPrinterWithParams(v0, FONT_SYSTEM, param0->unk_0C, 16, v1 * 16, TEXT_SPEED_NO_TRANSFER, NULL);
        }
    }

    param0->unk_80 = 3;
    param0->unk_7C = v0;
    param0->unk_81 = param1;

    Window_FillRectWithColor(v0, 15, 0, 0, 16, v0->height * 8);
    ColoredArrow_Print(param0->unk_78, param0->unk_7C, 0, param1 * 16);
    Window_DrawStandardFrame(param0->unk_7C, 0, 1, 11);
}

int sub_0205AFE4(UnkStruct_0205A0D8 *param0)
{
    do {
        if (gSystem.pressedKeys & PAD_KEY_UP) {
            param0->unk_81 = ((param0->unk_81 == 0) ? (param0->unk_80 - 1) : (param0->unk_81 - 1));
            break;
        }

        if (gSystem.pressedKeys & PAD_KEY_DOWN) {
            param0->unk_81 = (param0->unk_81 == (param0->unk_80 - 1)) ? 0 : (param0->unk_81 + 1);
            break;
        }

        if (gSystem.pressedKeys & PAD_BUTTON_A) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);

            if (param0->unk_81 < (param0->unk_80 - 1)) {
                return 1;
            } else {
                return 2;
            }
        }

        if (gSystem.pressedKeys & PAD_BUTTON_B) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            return 2;
        }

        return 0;
    } while (0);

    Sound_PlayEffect(SE_CONFIRM_sseq_3);
    Window_FillRectWithColor(param0->unk_7C, 15, 0, 0, 16, param0->unk_7C->height * 8);
    ColoredArrow_Print(param0->unk_78, param0->unk_7C, 0, param0->unk_81 * 16);
    Window_LoadTiles(param0->unk_7C);

    return 0;
}

void sub_0205B0B4(UnkStruct_0205A0D8 *param0)
{
    Window_EraseStandardFrame(param0->unk_7C, 1);
}

void sub_0205B0C0(int param0, int param1, void *param2, void *param3)
{
    UnkStruct_0205A0D8 *v0 = sub_0205AC74(param3);

    if (v0->unk_86 != param0) {
        v0->unk_89 |= 2;
    }
}

int sub_0205B0E4(void)
{
    return Pokemon_GetStructSize() * 3 + sizeof(UnkStruct_0205AD20);
}

u8 *sub_0205B0F4(int param0, void *param1, int param2)
{
    UnkStruct_0205A0D8 *v0 = sub_0205AC74(param1);

    if (v0->unk_86 != param0) {
        return v0->unk_48;
    } else {
        return NULL;
    }
}

void sub_0205B110(int param0, int param1, void *param2, void *param3)
{
    UnkStruct_0205A0D8 *v0 = sub_0205AC74(param3);

    if (v0->unk_86 != param0) {
        v0->unk_85 = *((u8 *)param2);
        v0->unk_89 |= 2;
    }
}

BOOL sub_0205B140(FieldTask *param0)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    UnkStruct_0205B2D4 *v1 = FieldTask_GetEnv(param0);
    TrainerCase *v2 = (TrainerCase *)FieldCommManager_GetTrainerCase(v1->unk_24, NULL, 0);

    switch (v1->unk_28) {
    case 0:
        v1->unk_18 = StringTemplate_Default(HEAP_ID_FIELD1);
        v1->unk_1C = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x9, HEAP_ID_FIELD1);
        v1->unk_00 = String_Init(100 * 2, HEAP_ID_FIELD1);
        v1->unk_04 = String_Init(100 * 2, HEAP_ID_FIELD1);

        MessageLoader_GetString(v1->unk_1C, 2 + v2->cardLevel, v1->unk_00);
        StringTemplate_SetPlayerName(v1->unk_18, 0, CommInfo_TrainerInfo(v1->unk_24));
        StringTemplate_Format(v1->unk_18, v1->unk_04, v1->unk_00);
        FieldMessage_AddWindow(fieldSystem->bgConfig, &v1->unk_08, 3);
        FieldMessage_DrawWindow(&v1->unk_08, SaveData_GetOptions(fieldSystem->saveData));

        v1->unk_20 = FieldMessage_Print(&v1->unk_08, v1->unk_04, SaveData_GetOptions(fieldSystem->saveData), 1);
        v1->unk_28++;
        break;
    case 1:
        if (FieldMessage_FinishedPrinting(v1->unk_20)) {
            if (gSystem.pressedKeys & PAD_BUTTON_A) {
                MessageLoader_Free(v1->unk_1C);
                StringTemplate_Free(v1->unk_18);
                String_Free(v1->unk_00);
                String_Free(v1->unk_04);
                Window_EraseMessageBox(&v1->unk_08, 0);
                Window_Remove(&v1->unk_08);
                FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_OUT);
                v1->unk_28++;
            }
        }
        break;
    case 2:
        if (IsScreenFadeDone()) {
            v1->unk_28++;
        }
        break;
    case 3:
        sub_02038680(fieldSystem, v2);
        v1->unk_28++;
        break;
    case 4:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            v1->unk_28++;
        }
        break;
    case 5:
        FieldSystem_StartFieldMap(fieldSystem);
        v1->unk_28++;
        break;
    case 6:
        if (!sub_020464A4(fieldSystem)) {
            FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_IN);
            CommPlayerMan_Restart();
            v1->unk_28++;
        }
        break;
    case 7:
        CommPlayerMan_ResumeFieldSystem();
        Heap_Free(v1);
        return 1;
    default:
        return 1;
    }

    return 0;
}

void sub_0205B2D4(FieldSystem *fieldSystem)
{
    int v0;
    int v1 = CommSys_CurNetId();
    int v2 = CommPlayer_GetXInFrontOfPlayer(v1);
    int v3 = CommPlayer_GetZInFrontOfPlayer(v1);

    for (v0 = 0; v0 < CommSys_ConnectedCount(); v0++) {
        if (v0 == v1) {
            continue;
        }

        if ((v2 == CommPlayer_GetXIfActive(v0)) && (v3 == CommPlayer_GetZIfActive(v0))) {
            UnkStruct_0205B2D4 *v4 = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(UnkStruct_0205B2D4));

            v4->unk_24 = v0;
            v4->unk_28 = 0;

            FieldSystem_CreateTask(fieldSystem, sub_0205B140, v4);
            FieldSystem_PauseProcessing();
            break;
        }
    }
}

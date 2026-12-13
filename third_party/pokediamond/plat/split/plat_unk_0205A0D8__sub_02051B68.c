#include "pch/global_pch.h"
#define ColoredArrow_Print ListMenuUpdateCursorObj
#define LoadStandardWindowGraphics LoadUserFrameGfx1
#define MessageLoader_Free DestroyMsgData
#define MessageLoader_GetString ReadMsgDataIntoString
#define MessageLoader_Init NewMsgDataFromNarc
#define Pokemon_GetStructSize sub_020690C4
#define Pokemon_GetValue GetMonData
#define Text_AddPrinterWithParams AddTextPrinterParameterized
#define Window_Add AddWindowParameterized
#define Window_DrawStandardFrame DrawFrameAndWindow1
#define Window_FillRectWithColor FillWindowPixelRect
#define Window_FillTilemap FillWindowPixelBuffer
#define Window_IsInUse WindowIsInUse
#define DP_TEXT_BANK_SPECIES_NAME 362 // pl_msg.narc index of the species name bank in D/P (Platinum: TEXT_BANK_SPECIES_NAME)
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
void sub_02051B68(UnkStruct_0205A0D8 *param0, int param1);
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

void sub_02051B68(UnkStruct_0205A0D8 *param0, int param1)
{
    Window *v0 = &(param0->unk_54);

    if (Window_IsInUse(v0) == 0) {
        int v1, v2, v3;
        MessageLoader *v4;

        v4 = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_SPECIES_NAME, HEAP_ID_FIELD1);
        v3 = Pokemon_GetStructSize();

        Window_Add(param0->fieldSystem->bgConfig, v0, 3, 21, 9, 10, 8, 13, 10);
        LoadStandardWindowGraphics(param0->fieldSystem->bgConfig, 3, 1, 11, 0, HEAP_ID_FIELD1);
        Window_FillTilemap(v0, 15);

        for (v1 = 0; v1 < 3; v1++) {
            v2 = Pokemon_GetValue((Pokemon *)(&param0->unk_48[v1 * v3]), MON_DATA_SPECIES, NULL);

            MessageLoader_GetString(v4, v2, param0->unk_0C);
            Text_AddPrinterWithParams(v0, FONT_SYSTEM, param0->unk_0C, 16, v1 * 16, TEXT_SPEED_NO_TRANSFER, NULL);
        }

        MessageLoader_GetString(param0->unk_2C, 21, param0->unk_0C);
        Text_AddPrinterWithParams(v0, FONT_SYSTEM, param0->unk_0C, 16, v1 * 16, TEXT_SPEED_NO_TRANSFER, NULL);
        MessageLoader_Free(v4);
    }

    Window_FillRectWithColor(v0, 15, 0, 0, 16, v0->height * 8);
    ColoredArrow_Print(param0->unk_78, &param0->unk_54, 0, param1 * 16);
    Window_DrawStandardFrame(&param0->unk_54, 0, 1, 11);

    param0->unk_81 = param1;
    param0->unk_80 = 3 + 1;
    param0->unk_7C = v0;
}

void sub_0205AF18(UnkStruct_0205A0D8 *param0, int param1);

int sub_0205AFE4(UnkStruct_0205A0D8 *param0);

void sub_0205B0B4(UnkStruct_0205A0D8 *param0);

void sub_0205B0C0(int param0, int param1, void *param2, void *param3);

int sub_0205B0E4(void);

u8 *sub_0205B0F4(int param0, void *param1, int param2);

void sub_0205B110(int param0, int param1, void *param2, void *param3);

BOOL sub_0205B140(FieldTask *param0);

void sub_0205B2D4(FieldSystem *fieldSystem);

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
#include "dpcall/sub_02058768.h"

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

BOOL sub_0205A324(FieldTask *param0)
{
    UnkStruct_0205A0D8 *v0 = FieldTask_GetEnv(param0);
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);

    switch (v0->unk_34) {
    case 0:
        v0->unk_43--;

        if (v0->unk_43 == 0) {
            v0->unk_34 = 1;
            CommPlayer_SetBattleDir();
        }
        break;
    case 1:
        MessageLoader_GetString(v0->unk_2C, 1, v0->unk_0C);
        v0->unk_30 = sub_0205AA50(v0, v0->unk_0C);
        v0->unk_34 = 2;
        break;
    case 2:
        if (FieldMessage_FinishedPrinting(v0->unk_30)) {
            CommTiming_StartSync(93);
            v0->unk_34 = 3;
        }
        break;
    case 3:
        if (CommTiming_IsSyncState(93)) {
            v0->unk_34 = 7;
            sub_02058768(v0->fieldSystem->mapObjMan);
            v0->unk_08(1, v0->unk_50);
        } else if (gSystem.pressedKeys & PAD_BUTTON_B) {
            v0->unk_34 = 4;
            CommTiming_StartSync(92);
            v0->unk_43 = 5;
        }
        break;
    case 4:
        if (CommTiming_IsSyncState(93)) {
            v0->unk_34 = 7;
            sub_02058768(v0->fieldSystem->mapObjMan);
            v0->unk_08(1, v0->unk_50);
        }

        v0->unk_43--;

        if (v0->unk_43 == 0) {
            v0->unk_34 = 8;
        }
        break;
    case 7:
        sub_0205AC28(v0);
        Heap_Free(v0);
        return 1;
    case 5:
        sub_0205AC28(v0);
        Heap_Free(v0);
        CommPlayerMan_ResumeFieldSystem();
        return 1;
    case 8:
        if (CommTiming_IsSyncState(93)) {
            v0->unk_34 = 5;
            v0->unk_08(1, v0->unk_50);
        } else {
            v0->unk_08(0, v0->unk_50);
            v0->unk_34 = 5;
        }
        break;
    case 9:
        v0->unk_34 = 10;
        v0->unk_44 = 5;
        break;
    case 10:
        if (v0->unk_44 != 0) {
            v0->unk_44--;
        } else {
            if (LocalMapObj_CheckAnimationFinished(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar))) {
                v0->unk_34 = 11;
            }
        }
        break;
    case 11:
        CommPlayer_SetBattleDir();
        MessageLoader_GetString(v0->unk_2C, 13, v0->unk_0C);

        v0->unk_30 = sub_0205AA50(v0, v0->unk_0C);
        v0->unk_34 = 12;
        break;
    case 12:
        if (FieldMessage_FinishedPrinting(v0->unk_30)) {
            v0->unk_34 = 13;
        }
        break;
    case 13:
        FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_OUT);
        v0->unk_34 = 14;
        break;
    case 14:
        v0->unk_43--;

        if (v0->unk_43 == 0) {
            CommPlayer_SetBattleDir();
            v0->unk_34 = 15;
        }
        break;
    case 15:
        sub_0205AAA0(v0, 0);
        sub_0205A164(v0, HEAP_ID_FIELD2);
        v0->unk_34 = 16;
        break;
    case 16:
        if (sub_0205A258(v0, v0->fieldSystem)) {
            switch (v0->unk_38) {
            case 0:
                v0->unk_34 = 20;
                break;
            case 1:
                v0->unk_34 = 19;
                break;
            case 2:
                v0->unk_34 = 17;
                break;
            }
        }
        break;
    case 17:
        sub_0205A0D8(v0, v0->fieldSystem, SaveData_GetParty(v0->fieldSystem->saveData), v0->unk_3C, 0, HEAP_ID_FIELD2);
        v0->unk_34 = 18;
        break;
    case 18:
        if (sub_0205A2B0(v0, v0->fieldSystem)) {
            v0->unk_34 = 15;
        }
        break;
    case 19:
        FieldSystem_StartFieldMap(v0->fieldSystem);

        if (v0->unk_88 != 3) {
            v0->unk_43 = 5;
            v0->unk_34 = 21;
        } else {
            v0->unk_34 = 26;
        }
        break;
    case 21:
        CommManager_SetParty(v0->unk_3D);

        if (sub_0205A2DC(v0)) {
            v0->unk_43 = 5;
            v0->unk_34 = 0;
        }
        break;
    case 20:
        FieldSystem_StartFieldMap(v0->fieldSystem);

        if (v0->unk_88 != 3) {
            v0->unk_34 = 22;
        } else {
            v0->unk_34 = 26;
        }
        break;
    case 22:
        if (sub_0205A2DC(v0)) {
            v0->unk_34 = 8;
        }
        break;
    case 23:
        v0->unk_44--;

        if (v0->unk_44 == 0) {
            v0->unk_34 = 24;
        }
        break;
    case 24:
        CommPlayer_SetBattleDir();
        MessageLoader_GetString(v0->unk_2C, 19, v0->unk_0C);
        v0->unk_30 = sub_0205AA50(v0, v0->unk_0C);
        v0->unk_34 = 25;
        break;
    case 25:
        if (FieldMessage_FinishedPrinting(v0->unk_30)) {
            v0->unk_34 = 13;
        }
        break;
    case 26:
        if (sub_0205A2DC(v0)) {
            if (sub_0205A2FC()) {
                v0->unk_34 = 5;
            } else {
                v0->unk_82 = (v0->unk_38 != 0);
                sub_0205AC80(v0, v0->unk_82);
                CommTiming_StartSync(0);
                StringTemplate_SetPlayerName(v0->unk_28, 0, v0->unk_74);
                MessageLoader_GetString(v0->unk_2C, 14, v0->unk_0C);
                StringTemplate_Format(v0->unk_28, v0->unk_10, v0->unk_0C);
                v0->unk_30 = sub_0205AA50(v0, v0->unk_10);
                v0->unk_34 = 27;
            }
        }
        break;
    case 27:
        if (FieldMessage_FinishedPrinting(v0->unk_30)) {
            if (sub_0205A2FC()) {
                v0->unk_34 = 5;
            } else if (CommTiming_IsSyncState(0)) {
                sub_0205ACC8(v0);
                v0->unk_34 = 28;
            }
        }
        break;
    case 28:
        if (sub_0205AD10(v0)) {
            CommTiming_StartSync(1);
            v0->unk_34 = 29;
        }
        break;
    case 29:
        if (CommTiming_IsSyncState(1)) {
            v0->unk_83 = sub_0205AD20(v0);

            if (v0->unk_82 && v0->unk_83) {
                MessageLoader_GetString(v0->unk_2C, 20, v0->unk_0C);
                v0->unk_30 = sub_0205AA50(v0, v0->unk_0C);
                v0->unk_34 = 30;
            } else {
                v0->unk_34 = 42;
            }
        }
        break;
    case 30:
        if (FieldMessage_FinishedPrinting(v0->unk_30)) {
            v0->unk_89 = 0;
            MessageLoader_GetString(v0->unk_2C, 17, v0->unk_0C);
            v0->unk_30 = sub_0205AA50(v0, v0->unk_0C);
            v0->unk_84 = 0;
            v0->unk_34 = 31;
        }
        break;
    case 31:
        if (FieldMessage_FinishedPrinting(v0->unk_30)) {
            sub_0205AD80(v0);
            sub_0205ADF8(v0, v0->unk_84);
            v0->unk_34 = 32;
        }
        break;
    case 32:
        switch (sub_0205AFE4(v0)) {
        case 1:
            sub_0205B0B4(v0);
            v0->unk_84 = v0->unk_81;
            v0->unk_34 = 36;
            break;
        case 2:
            sub_0205B0B4(v0);
            v0->unk_84 = 255;
            MessageLoader_GetString(v0->unk_2C, 15, v0->unk_0C);
            v0->unk_30 = sub_0205AA50(v0, v0->unk_0C);
            CommTiming_StartSync(2);
            v0->unk_34 = 39;
            break;
        }
        break;
    case 36:
        BufferBoxMonSpeciesName(v0->unk_28, 1, Pokemon_GetBoxPokemon(Party_GetPokemonBySlotIndex(v0->unk_50, v0->unk_84)));
        MessageLoader_GetString(v0->unk_2C, 18, v0->unk_0C);
        StringTemplate_Format(v0->unk_28, v0->unk_10, v0->unk_0C);
        v0->unk_30 = sub_0205AA50(v0, v0->unk_10);
        v0->unk_34 = 37;
        break;
    case 37:
        if (FieldMessage_FinishedPrinting(v0->unk_30)) {
            sub_0205AF18(v0, 0);
            v0->unk_34 = 38;
        }
        break;
    case 38:
        switch (sub_0205AFE4(v0)) {
        case 2:
            sub_0205B0B4(v0);
            MessageLoader_GetString(v0->unk_2C, 17, v0->unk_0C);
            v0->unk_30 = sub_0205AA50(v0, v0->unk_0C);
            v0->unk_34 = 31;
            break;
        case 1:
            if (v0->unk_81 == 1) {
                sub_0205B0B4(v0);
                MessageLoader_GetString(v0->unk_2C, 14, v0->unk_0C);
                StringTemplate_Format(v0->unk_28, v0->unk_10, v0->unk_0C);
                v0->unk_30 = sub_0205AA50(v0, v0->unk_10);
                CommTiming_StartSync(2);
                v0->unk_34 = 39;
            } else {
                FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_OUT);
                v0->unk_34 = 33;
            }
            break;
        }
        break;
    case 33:
        if (IsScreenFadeDone()) {
            sub_0205AAA0(v0, 0);
            sub_0205A0D8(v0, v0->fieldSystem, v0->unk_50, v0->unk_84, 1, HEAP_ID_FIELD2);
            v0->unk_34 = 34;
        }
        break;
    case 34:
        if (sub_0205A2B0(v0, v0->fieldSystem)) {
            FieldSystem_StartFieldMap(v0->fieldSystem);
            v0->unk_34 = 35;
        }
        break;
    case 35:
        if (sub_0205A2DC(v0)) {
            v0->unk_34 = 36;
        }
        break;
    case 39:
        if (FieldMessage_FinishedPrinting(v0->unk_30)) {
            if (CommTiming_IsSyncState(2)) {
                sub_0205AD34(v0);
                v0->unk_34 = 41;
            }
        }
        break;
    case 41:
        if (sub_0205AD70(v0)) {
            if (v0->unk_84 == 255) {
                CommTiming_StartSync(4);
                v0->unk_34 = 44;
            } else if (v0->unk_85 == 255) {
                v0->unk_34 = 42;
            } else {
                sub_0205ADAC(v0);
                CommTiming_StartSync(93);
                v0->unk_34 = 2;
            }
        }
        break;
    case 42:
        MessageLoader_GetString(v0->unk_2C, 15, v0->unk_0C);
        v0->unk_30 = sub_0205AA50(v0, v0->unk_0C);
        v0->unk_43 = 0;
        v0->unk_34 = 43;
        break;
    case 43:
        if (FieldMessage_FinishedPrinting(v0->unk_30)) {
            if (++(v0->unk_43) > 60) {
                CommTiming_StartSync(4);
                v0->unk_34 = 44;
            }
        }
        break;
    case 44:
        if (CommTiming_IsSyncState(4)) {
            Window_EraseMessageBox(&(v0->unk_14), 0);
            v0->unk_08(0, NULL);
            v0->unk_34 = 5;
        }
        break;
    }

    return 0;
}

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

void sub_0205AF18(UnkStruct_0205A0D8 *param0, int param1);

int sub_0205AFE4(UnkStruct_0205A0D8 *param0);

void sub_0205B0B4(UnkStruct_0205A0D8 *param0);

void sub_0205B0C0(int param0, int param1, void *param2, void *param3);

int sub_0205B0E4(void);

u8 *sub_0205B0F4(int param0, void *param1, int param2);

void sub_0205B110(int param0, int param1, void *param2, void *param3);

BOOL sub_0205B140(FieldTask *param0);

void sub_0205B2D4(FieldSystem *fieldSystem);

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

void sub_0205AC28(UnkStruct_0205A0D8 *param0)
{
    if (param0->unk_50) {
        Heap_Free(param0->unk_50);
    }

    if (param0->unk_4C) {
        Heap_Free(param0->unk_4C);
    }

    if (param0->unk_48) {
        Heap_Free(param0->unk_48);
    }

    MessageLoader_Free(param0->unk_2C);
    StringTemplate_Free(param0->unk_28);
    String_Free(param0->unk_0C);
    String_Free(param0->unk_10);
    ColoredArrow_Free(param0->unk_78);

    sub_0205AAA0(param0, 1);
}

UnkStruct_0205A0D8 *sub_0205AC74(FieldSystem *fieldSystem)
{
    return FieldTask_GetEnv(fieldSystem->task);
}

void sub_0205AC80(UnkStruct_0205A0D8 *param0, BOOL param1)
{
    Party *v0;
    UnkStruct_0205AD20 *v1;
    u8 *v2;
    int v3, v4;

    v0 = SaveData_GetParty(param0->fieldSystem->saveData);
    v2 = param0->unk_4C;
    v4 = Pokemon_GetStructSize();
    v1 = (UnkStruct_0205AD20 *)(v2 + v4 * 3);
    v1->unk_00 = param1;

    if (v1->unk_00) {
        for (v3 = 0; v3 < 3; v3++) {
            MI_CpuCopy8(Party_GetPokemonBySlotIndex(v0, param0->unk_3D[v3] - 1), v2, v4);
            v2 += v4;
        }
    }
}

BOOL sub_0205ACC8(UnkStruct_0205A0D8 *param0)
{
    if (param0->unk_89 & 1) {
        return 1;
    } else {
        BOOL v0;
        u8 *v1;
        u32 v2;

        v1 = param0->unk_4C;
        v2 = sub_0205B0E4();

        if (param0->unk_86 == 0) {
            v0 = CommSys_SendDataHugeServer(106, v1, v2);
        } else {
            v0 = CommSys_SendDataHuge(106, v1, v2);
        }

        if (v0) {
            param0->unk_89 |= 1;
        }

        return v0;
    }
}

BOOL sub_0205AD10(UnkStruct_0205A0D8 *param0)
{
    if (param0->unk_89 == 3) {
        return 1;
    }

    return 0;
}

BOOL sub_0205AD20(UnkStruct_0205A0D8 *param0)
{
    UnkStruct_0205AD20 *v0 = (UnkStruct_0205AD20 *)((u8 *)(param0->unk_48) + (Pokemon_GetStructSize() * 3));
    return v0->unk_00;
}

BOOL sub_0205AD34(UnkStruct_0205A0D8 *param0)
{
    BOOL v0;

    if (param0->unk_86 == 0) {
        v0 = CommSys_SendDataServer(107, &(param0->unk_84), 1);
    } else {
        v0 = CommSys_SendData(107, &(param0->unk_84), 1);
    }

    if (v0) {
        param0->unk_89 |= 1;
    }

    return v0;
}

BOOL sub_0205AD70(UnkStruct_0205A0D8 *param0)
{
    if (param0->unk_89 == 3) {
        return 1;
    }

    return 0;
}

void sub_0205AD80(UnkStruct_0205A0D8 *param0)
{
    u32 v0;
    int v1;

    v0 = Pokemon_GetStructSize();
    Party_InitWithCapacity(param0->unk_50, 3);

    for (v1 = 0; v1 < 3; v1++) {
        Party_AddPokemon(param0->unk_50, (Pokemon *)(&param0->unk_48[v1 * v0]));
    }
}

void sub_0205ADAC(UnkStruct_0205A0D8 *param0)
{
    u32 v0;
    u8 *v1, *v2;
    int v3;

    v0 = Pokemon_GetStructSize();
    v1 = &param0->unk_4C[param0->unk_85 * v0];
    v2 = &param0->unk_48[param0->unk_84 * v0];

    MI_CpuCopy8(v2, v1, v0);

    Party_InitWithCapacity(param0->unk_50, 3);

    for (v3 = 0; v3 < 3; v3++) {
        Party_AddPokemon(param0->unk_50, (Pokemon *)(&param0->unk_4C[v3 * v0]));
    }
}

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

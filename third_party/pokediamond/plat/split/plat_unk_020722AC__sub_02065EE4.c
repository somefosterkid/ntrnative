#include <nitro.h>
#include <string.h>

#include "applications/mail.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "field/field_system.h"
#include "overlay005/map_prop_animation.h"
#include "overlay005/ov5_021D431C.h"
#include "overlay006/pc_animation.h"

#include "bag.h"
#include "bg_window.h"
#include "field_system.h"
#include "field_task.h"
#include "font.h"
#include "game_options.h"
#include "heap.h"
#include "item.h"
#include "list_menu.h"
#include "mail.h"
#include "menu.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "render_text.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "scroll_prompts.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "unk_0203D1B8.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 trainerGender;
    u8 mailType;
    u16 item;
    String *unk_08;
} UnkStruct_02072EB8;

typedef struct {
    u32 unk_00;
    u32 unk_04;
} UnkStruct_020F0524;

typedef struct {
    StringTemplate *unk_00;
    String *unk_04;
    String *unk_08;
    String *unk_0C;
    String *unk_10[6];
} UnkStruct_02072334_sub1;

typedef struct {
    enum HeapID heapID;
    int *unk_04;
    SysTask *unk_08;
    SysTaskFunc unk_0C;
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    u8 unk_16;
    u8 unk_17;
    u8 unk_18;
    u8 unk_19;
    u8 unk_1A;
    u8 unk_1B;
    UnkStruct_02072EB8 unk_1C[20];
    MessageLoader *unk_10C;
    UnkStruct_02072334_sub1 unk_110;
    u8 unk_138;
    u8 unk_139;
    u8 unk_13A;
    u8 unk_13B_0 : 4;
    u8 unk_13B_4 : 2;
    u8 unk_13B_6 : 2;
    u16 unk_13C;
    u16 unk_13E;
    ListMenuTemplate unk_140;
    ListMenu *unk_160;
    StringList *unk_164;
    Menu *unk_168;
    FieldSystem *fieldSystem;
    BgConfig *unk_170;
    Window unk_174;
    Window unk_184;
    Window unk_194;
    ScrollPrompts *unk_1A4;
    MailAppArgs *unk_1A8;
    Mailbox *mailbox;
    Bag *bag;
    PartyMenu *partyMenu;
} UnkStruct_02072334;

typedef struct {
    int unk_00;
    int unk_04;
} UnkStruct_020736D8;

void sub_020736D8(FieldTask *param0);
void sub_020722AC(void *param0, int *param1);
void sub_02072334(UnkStruct_02072334 *param0);
void sub_02072364(SysTask *param0, void *param1);
void sub_02072370(SysTask *param0, void *param1);
void sub_02072390(SysTask *param0, void *param1);
void sub_02072418(SysTask *param0, void *param1);
void sub_02072470(SysTask *param0, void *param1);
void sub_02072518(SysTask *param0, void *param1);
void sub_02072534(SysTask *param0, void *param1);
void sub_02072550(SysTask *param0, void *param1);
void sub_020725D0(SysTask *param0, void *param1);
void sub_020726B4(SysTask *param0, void *param1);
void sub_02072754(SysTask *param0, void *param1);
void sub_020727F8(SysTask *param0, void *param1);
void sub_02072878(SysTask *param0, void *param1);
void sub_02072EA4(UnkStruct_02072334 *param0, SysTaskFunc param1, SysTaskFunc param2);
void sub_02072EB8(UnkStruct_02072EB8 *param0, u8 param1);
void sub_02072ED0(UnkStruct_02072EB8 *param0, u8 param1, enum HeapID heapID);
void sub_02072F04(UnkStruct_02072EB8 *param0, u8 param1);
void sub_020729B4(UnkStruct_02072334 *param0);
void sub_02072BBC(ListMenu *param0, u32 param1, u8 param2);
void sub_02072C0C(ListMenu *param0, u32 param1, u8 param2);
void sub_02072C98(UnkStruct_02072334 *param0, u8 param1, u8 param2);
void sub_02072DA4(ListMenu *param0, u32 param1, u8 param2);
void sub_02072DB8(UnkStruct_02072334 *param0);
void sub_02072E4C(UnkStruct_02072334 *param0);
void sub_02072F30(UnkStruct_02072334 *param0, SaveData *saveData, enum HeapID heapID);
void sub_02073020(UnkStruct_02072334 *param0, u8 param1);
BOOL sub_02073060(UnkStruct_02072334 *param0);
void sub_020730B8(UnkStruct_02072334 *param0, u8 param1, BOOL param2);
void sub_02073130(UnkStruct_02072334 *param0);
void sub_020731A4(UnkStruct_02072334 *param0);
void sub_020731F4(UnkStruct_02072334 *param0);
void sub_02073294(UnkStruct_02072334 *param0);
void sub_020732C4(UnkStruct_02072334 *param0, int param1, u8 param2, u8 param3, int param4);
void sub_02073398(UnkStruct_02072334 *param0);
BOOL sub_020733B4(UnkStruct_02072334 *param0);
void sub_020733E0(UnkStruct_02072334 *param0);
int sub_0207340C(UnkStruct_02072334 *param0);
int sub_02073438(UnkStruct_02072334 *param0, int param1);
int sub_02073480(UnkStruct_02072334 *param0);
int sub_020734F4(UnkStruct_02072334 *param0, u8 param1);
int sub_02073524(UnkStruct_02072334 *param0, int mode);
int sub_020735E8(UnkStruct_02072334 *param0);

extern const ListMenuTemplate Unk_020F0504;

extern const UnkStruct_020F0524 Unk_020F0524[4];

void sub_020722AC(void *param0, int *param1);

void sub_02072334(UnkStruct_02072334 *param0);

void sub_02072364(SysTask *param0, void *param1);

void sub_02072370(SysTask *param0, void *param1);

void sub_02072390(SysTask *param0, void *param1);

void sub_02072418(SysTask *param0, void *param1);

void sub_02072470(SysTask *param0, void *param1);

void sub_02072518(SysTask *param0, void *param1);

void sub_02072534(SysTask *param0, void *param1);

void sub_02072550(SysTask *param0, void *param1);

void sub_020725D0(SysTask *param0, void *param1);

void sub_020726B4(SysTask *param0, void *param1);

void sub_02072754(SysTask *param0, void *param1);

void sub_020727F8(SysTask *param0, void *param1);

void sub_02072878(SysTask *param0, void *param1);

void sub_020729B4(UnkStruct_02072334 *param0);

void sub_02072BBC(ListMenu *param0, u32 param1, u8 param2);

void sub_02072C0C(ListMenu *param0, u32 param1, u8 param2);

void sub_02072C98(UnkStruct_02072334 *param0, u8 param1, u8 param2);

void sub_02072DA4(ListMenu *param0, u32 param1, u8 param2)
{
    if (!param2) {
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
    }
}

void sub_02072DB8(UnkStruct_02072334 *param0)
{
    u16 v0, v1;

    ListMenu_Free(param0->unk_160, &v0, &v1);
    StringList_Free(param0->unk_164);

    Window_ClearAndCopyToVRAM(&(param0->unk_194));
    Window_EraseStandardFrame(&(param0->unk_194), 0);
    Window_Remove(&(param0->unk_194));

    Window_ClearAndCopyToVRAM(&(param0->unk_174));
    Window_EraseStandardFrame(&(param0->unk_174), 0);
    Window_Remove(&(param0->unk_174));

    param0->unk_13C = v0;
    param0->unk_13E = v1;

    if (param0->unk_1A4 != NULL) {
        ScrollPrompts_Free(param0->unk_1A4);
        param0->unk_1A4 = NULL;
    }

    Bg_ScheduleTilemapTransfer(param0->unk_170, 3);
}

void sub_02072E4C(UnkStruct_02072334 *param0)
{
    u16 v0, v1;

    Window_ClearAndCopyToVRAM(&(param0->unk_174));
    Window_EraseStandardFrame(&(param0->unk_174), 0);
    ListMenu_Free(param0->unk_160, &v0, &v1);
    StringList_Free(param0->unk_164);
    Window_Remove(&(param0->unk_174));
    sub_02073398(param0);
    Bg_ScheduleTilemapTransfer(param0->unk_170, 3);
}

void sub_02072EA4(UnkStruct_02072334 *param0, SysTaskFunc param1, SysTaskFunc param2)
{
    SysTask_SetCallback(param0->unk_08, param1);

    param0->unk_10 = 0;
    param0->unk_0C = param2;
}

void sub_02072EB8(UnkStruct_02072EB8 *param0, u8 param1)
{
    param0->unk_00 = param1;
    param0->unk_01 = 0;
    param0->unk_02 = 0;
    param0->unk_03 = 0;

    if (param0->unk_08 != NULL) {
        String_Clear(param0->unk_08);
    }
}

void sub_02072ED0(UnkStruct_02072EB8 *param0, u8 param1, enum HeapID heapID)
{
    u8 v0 = 0;

    for (v0 = 0; v0 < param1; v0++) {
        param0[v0].unk_08 = String_Init(8, heapID);
        sub_02072EB8(param0, v0);
    }
}

void sub_02072F04(UnkStruct_02072EB8 *param0, u8 param1)
{
    u8 v0 = 0;

    for (v0 = 0; v0 < param1; v0++) {
        if (param0[v0].unk_08 != NULL) {
            String_Free(param0[v0].unk_08);
        }
    }
}

void sub_02072F30(UnkStruct_02072334 *param0, SaveData *saveData, enum HeapID heapID)
{
    u8 i = 0, v1 = 0, v2 = 0xFF, v3 = 0;
    int v4;
    Mailbox *mailbox;
    Mail *mail;
    UnkStruct_02072EB8 *v7, *v8;

    mailbox = SaveData_GetMailbox(saveData);

    param0->mailbox = mailbox;
    param0->bag = SaveData_GetBag(saveData);

    mail = Mail_New(heapID);

    for (i = 0; i < MAILBOX_SIZE; i++) {
        Mailbox_GetMailAtSlot(mailbox, MAIL_CONTEXT_MAILBOX, i, mail);

        v7 = &(param0->unk_1C[i]);
        v8 = &(param0->unk_1C[param0->unk_19]);

        sub_02072EB8(v7, i);

        v7->unk_00 = i;

        if (!Mail_IsValid(mail)) {
            continue;
        }

        v7->unk_01 = 1;
        v7->trainerGender = Mail_GetTrainerGender(mail);
        v7->mailType = Mail_GetMailType(mail);
        v7->item = Item_ForMailType(v7->mailType);

        String_CopyChars(v7->unk_08, Mail_GetTrainerName(mail));

        v7->unk_02 = param0->unk_19;
        v8->unk_03 = v7->unk_00;

        param0->unk_19 = v7->unk_00;
        param0->unk_1B++;

        if (param0->unk_1A == 0xFF) {
            param0->unk_1A = i;
        }
    }

    param0->unk_1C[param0->unk_19].unk_03 = param0->unk_1A;
    param0->unk_1C[param0->unk_1A].unk_02 = param0->unk_19;

    Heap_Free(mail);
}

void sub_02073020(UnkStruct_02072334 *param0, u8 param1)
{
    UnkStruct_02072EB8 *v0 = &(param0->unk_1C[param1]);

    param0->unk_1C[v0->unk_02].unk_03 = v0->unk_03;
    param0->unk_1C[v0->unk_03].unk_02 = v0->unk_02;
    param0->unk_1C[param1].unk_01 = 0;
    param0->unk_13B_4 = 1;
}

BOOL sub_02073060(UnkStruct_02072334 *param0)
{
    UnkStruct_02072EB8 *v0;
    BOOL canFitItem;

    v0 = &(param0->unk_1C[param0->unk_18]);
    canFitItem = Bag_CanFitItem(param0->bag, v0->item, 1, param0->heapID);

    if (canFitItem) {
        Bag_TryAddItem(param0->bag, v0->item, 1, param0->heapID);
    }

    Mailbox_ClearMailAtSlot(param0->mailbox, MAIL_CONTEXT_MAILBOX, param0->unk_18);
    sub_02073020(param0, param0->unk_18);
    sub_02072EB8(v0, param0->unk_18);

    return canFitItem;
}

void sub_020730B8(UnkStruct_02072334 *param0, u8 param1, BOOL param2)
{
    UnkStruct_02072EB8 *v0;
    Party *v1;
    Pokemon *v2;

    v0 = &(param0->unk_1C[param0->unk_18]);

    if (!v0->unk_01) {
        return;
    }

    v1 = SaveData_GetParty(FieldSystem_GetSaveData(param0->fieldSystem));
    v2 = Party_GetPokemonBySlotIndex(v1, param1);

    Mail_TransferFromMailboxToMon(param0->mailbox, param0->unk_18, v2, param0->heapID);

    if (param2) {
        if (Bag_CanFitItem(param0->bag, v0->item, 1, param0->heapID)) {
            Bag_TryAddItem(param0->bag, v0->item, 1, param0->heapID);
        }
    }

    sub_02073020(param0, param0->unk_18);
    sub_02072EB8(v0, param0->unk_18);
}

void sub_02073130(UnkStruct_02072334 *param0);

void sub_020731A4(UnkStruct_02072334 *param0);

void sub_020731F4(UnkStruct_02072334 *param0);

void sub_02073294(UnkStruct_02072334 *param0);

void sub_020732C4(UnkStruct_02072334 *param0, int param1, u8 param2, u8 param3, int param4);

void sub_02073398(UnkStruct_02072334 *param0);

BOOL sub_020733B4(UnkStruct_02072334 *param0);

void sub_020733E0(UnkStruct_02072334 *param0);

int sub_0207340C(UnkStruct_02072334 *param0);

int sub_02073438(UnkStruct_02072334 *param0, int param1);

int sub_02073480(UnkStruct_02072334 *param0);

int sub_020734F4(UnkStruct_02072334 *param0, u8 param1);

int sub_02073524(UnkStruct_02072334 *param0, int mode);

int sub_020735E8(UnkStruct_02072334 *param0);

BOOL sub_02073694(FieldTask *param0);

void sub_020736D8(FieldTask *param0);

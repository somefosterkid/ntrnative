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

void sub_02072DA4(ListMenu *param0, u32 param1, u8 param2);

void sub_02072DB8(UnkStruct_02072334 *param0);

void sub_02072E4C(UnkStruct_02072334 *param0);

void sub_02072EA4(UnkStruct_02072334 *param0, SysTaskFunc param1, SysTaskFunc param2);

void sub_02072EB8(UnkStruct_02072EB8 *param0, u8 param1);

void sub_02072ED0(UnkStruct_02072EB8 *param0, u8 param1, enum HeapID heapID);

void sub_02072F04(UnkStruct_02072EB8 *param0, u8 param1);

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

int sub_0207340C(UnkStruct_02072334 *param0)
{
    switch (Menu_ProcessInputAndHandleExit(param0->unk_168, param0->heapID)) {
    case 0:
        return 1;
    case 0xfffffffe:
        return 0;
    }

    return -1;
}

int sub_02073438(UnkStruct_02072334 *param0, int param1)
{
    switch (param0->unk_12) {
    case 0:
        StartScreenFade(FADE_BOTH_SCREENS, param1, param1, 0x0, 6, 1, param0->heapID);
        param0->unk_12++;
        break;
    case 1:
        if (!IsScreenFadeDone()) {
            break;
        }

        param0->unk_12 = 0;
        return 1;
    }

    return 0;
}

int sub_02073480(UnkStruct_02072334 *param0)
{
    switch (param0->unk_12) {
    case 0:
        FieldSystem_StartFieldMap(param0->fieldSystem);
        param0->unk_12++;
        break;
    case 1:
        if (!sub_020464A4(param0->fieldSystem)) {
            break;
        }

        ov06_0224C678(param0->fieldSystem, 90);
        ov06_0224C6E8(param0->fieldSystem, 90);
        param0->unk_12++;
        break;
    case 2:
        if (!MapPropOneShotAnimationManager_IsAnimationLoopFinished(param0->fieldSystem->mapPropOneShotAnimMan, 90)) {
            break;
        }

        param0->unk_12 = 0;
        return 1;
    }

    return 0;
}

int sub_020734F4(UnkStruct_02072334 *param0, u8 param1)
{
    FieldSystem_UnloadAnimation(param0->fieldSystem, 90);

    if (param1 == 0) {
        sub_02072DB8(param0);
    } else {
        sub_02072E4C(param0);
    }

    sub_02073294(param0);
    return 1;
}

int sub_02073524(UnkStruct_02072334 *param0, int mode)
{
    PartyMenu *partyMenu;

    switch (param0->unk_12) {
    case 0:
        partyMenu = Heap_Alloc(param0->heapID, sizeof(PartyMenu));
        MI_CpuClear8(partyMenu, sizeof(PartyMenu));

        partyMenu->party = SaveData_GetParty(FieldSystem_GetSaveData(param0->fieldSystem));
        partyMenu->bag = SaveData_GetBag(FieldSystem_GetSaveData(param0->fieldSystem));
        partyMenu->options = SaveData_GetOptions(FieldSystem_GetSaveData(param0->fieldSystem));
        partyMenu->mailbox = SaveData_GetMailbox(param0->fieldSystem->saveData);
        partyMenu->type = PARTY_MENU_TYPE_BASIC;
        partyMenu->mode = mode;
        partyMenu->usedItemID = param0->unk_1C[param0->unk_18].item;

        if (mode == PARTY_MENU_MODE_GIVE_MAIL) {
            partyMenu->selectedMonSlot = param0->unk_17;
        }

        FieldSystem_StartChildProcess(param0->fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
        param0->partyMenu = partyMenu;
        param0->unk_12++;
        break;
    case 1:
        if (FieldSystem_IsRunningApplication(param0->fieldSystem)) {
            break;
        }

        param0->unk_12 = 0;
        return 1;
    }

    return 0;
}

int sub_020735E8(UnkStruct_02072334 *param0)
{
    int v0 = 0;

    switch (param0->unk_12) {
    case 0:
        if (param0->unk_1C[param0->unk_18].unk_01) {
            param0->unk_1A8 = FieldSystem_LaunchMailApp_Read(param0->fieldSystem, MAIL_CONTEXT_MAILBOX, param0->unk_18, param0->heapID);
        } else {
            param0->unk_1A8 = FieldSystem_LaunchMailApp_Write(param0->fieldSystem, MAIL_CONTEXT_MAILBOX, param0->unk_17, param0->unk_1C[param0->unk_18].mailType, param0->heapID);
        }

        param0->unk_12++;
        break;
    case 1:
        if (FieldSystem_IsRunningApplication(param0->fieldSystem)) {
            break;
        }

        if (MailApp_WasMailWritten(param0->unk_1A8)) {
            param0->unk_1C[param0->unk_18].unk_01 = 1;
            MailApp_CopyWrittenMailToMailboxSlot(param0->unk_1A8, MAIL_CONTEXT_MAILBOX, param0->unk_1C[param0->unk_18].unk_00);

            v0 = 2;
        } else {
            v0 = 1;
        }

        MailAppArgs_Free(param0->unk_1A8);
        param0->unk_12 = 0;
        return v0;
    }

    return 0;
}

BOOL sub_02073694(FieldTask *param0)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    UnkStruct_020736D8 *v1 = FieldTask_GetEnv(param0);

    switch (v1->unk_04) {
    case 0:
        sub_020722AC(fieldSystem, &(v1->unk_00));
        v1->unk_04++;
        break;
    case 1:
        if (!v1->unk_00) {
            return 0;
        }

        Heap_Free(v1);
        return 1;
    }

    return 0;
}

void sub_020736D8(FieldTask *param0)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    UnkStruct_020736D8 *v1 = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(UnkStruct_020736D8));

    v1->unk_00 = 0;
    v1->unk_04 = 0;

    FieldTask_InitCall(fieldSystem->task, sub_02073694, v1);
}

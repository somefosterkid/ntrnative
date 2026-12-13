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

void sub_02072334(UnkStruct_02072334 *param0)
{
    SysTask_Done(param0->unk_08);
    *(param0->unk_04) = 1;
    sub_020731A4(param0);
    sub_02072F04(param0->unk_1C, 20);
    Heap_Free(param0);
    Heap_Destroy(param0->heapID);
}

void sub_02072364(SysTask *param0, void *param1)
{
    UnkStruct_02072334 *v0 = (UnkStruct_02072334 *)param1;
    sub_02072334(v0);
}

void sub_02072370(SysTask *param0, void *param1)
{
    UnkStruct_02072334 *v0 = (UnkStruct_02072334 *)param1;

    sub_020731F4(v0);
    sub_020729B4(v0);
    SysTask_SetCallback(param0, sub_02072390);
}

void sub_02072390(SysTask *param0, void *param1)
{
    UnkStruct_02072334 *v0 = (UnkStruct_02072334 *)param1;
    s32 v1 = ListMenu_ProcessInput(v0->unk_160);

    if (v0->unk_1A4 != NULL) {
        ScrollPrompts_UpdateAnim(v0->unk_1A4);
    }

    if (gSystem.pressedKeys & PAD_BUTTON_B) {
        sub_02072EA4(v0, sub_02072518, sub_02072364);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        return;
    }

    if (gSystem.pressedKeys & PAD_BUTTON_A) {
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        switch (v1) {
        case 0xffffffff:
        case 0xfffffffe:
        case 0xFFFF:
            sub_02072EA4(v0, sub_02072518, sub_02072364);
            break;
        default:
            v0->unk_18 = v1;
            sub_02072EA4(v0, sub_02072518, sub_02072418);
            break;
        }
    }

    return;
}

void sub_02072418(SysTask *param0, void *param1)
{
    UnkStruct_02072334 *v0 = (UnkStruct_02072334 *)param1;

    switch (v0->unk_10) {
    case 0:
        sub_020731F4(v0);
        sub_02072C98(v0, 0, 0);
        sub_020732C4(v0, 0, v0->unk_16, 0, 1);
        ++v0->unk_10;
        break;
    case 1:
        if (!sub_020733B4(v0)) {
            break;
        }

        SysTask_SetCallback(param0, sub_02072470);
        v0->unk_10 = 0;
        break;
    }

    return;
}

void sub_02072470(SysTask *param0, void *param1)
{
    UnkStruct_02072334 *v0 = (UnkStruct_02072334 *)param1;
    s32 v1 = ListMenu_ProcessInput(v0->unk_160);

    if (gSystem.pressedKeys & PAD_BUTTON_B) {
        sub_02072EA4(v0, sub_02072534, sub_02072370);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        return;
    }

    if (gSystem.pressedKeys & PAD_BUTTON_A) {
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        switch (v1) {
        case 0xffffffff:
        case 0xfffffffe:
        case 3:
            sub_02072EA4(v0, sub_02072534, sub_02072370);
            break;
        case 1:
            sub_02072EA4(v0, sub_020725D0, NULL);
            break;
        case 2:
            sub_02072EA4(v0, sub_02072754, sub_020727F8);
            break;
        case 0:
        default:
            SysTask_SetCallback(param0, sub_02072550);
            break;
        }
    }

    return;
}

void sub_02072518(SysTask *param0, void *param1)
{
    UnkStruct_02072334 *v0 = (UnkStruct_02072334 *)param1;

    sub_02072DB8(v0);
    sub_02073294(v0);
    SysTask_SetCallback(param0, v0->unk_0C);
}

void sub_02072534(SysTask *param0, void *param1)
{
    UnkStruct_02072334 *v0 = (UnkStruct_02072334 *)param1;

    sub_02072E4C(v0);
    sub_02073294(v0);
    SysTask_SetCallback(param0, v0->unk_0C);
}

void sub_02072550(SysTask *param0, void *param1)
{
    int v0;
    UnkStruct_02072334 *v1 = (UnkStruct_02072334 *)param1;

    switch (v1->unk_10) {
    case 0:
        if (!sub_02073438(v1, 0)) {
            return;
        }

        sub_020734F4(v1, 1);
        break;
    case 1:
        if (!sub_020735E8(v1)) {
            return;
        }

        break;
    case 2:
        if (!sub_02073480(v1)) {
            return;
        }

        break;
    case 3:
        if (!sub_02073438(v1, 1)) {
            return;
        }

        sub_020731F4(v1);
        sub_020729B4(v1);
        v1->unk_10 = 0;
        SysTask_SetCallback(param0, sub_02072390);
        return;
    }

    v1->unk_10++;
    return;
}

void sub_020725D0(SysTask *param0, void *param1)
{
    int v0;
    UnkStruct_02072334 *v1 = (UnkStruct_02072334 *)param1;

    switch (v1->unk_10) {
    case 0:
        sub_020732C4(v1, 1, v1->unk_16, 0, 1);
        break;
    case 1:
        if (!sub_020733B4(v1)) {
            return;
        }

        sub_020733E0(v1);
        break;
    case 2:
        v0 = sub_0207340C(v1);

        if (v0 < 0) {
            return;
        }

        if (v0) {
            sub_020732C4(v1, 2, v1->unk_16, 0, 0);
            v1->unk_10 = 4;
        } else {
            v1->unk_10 = 3;
        }
        return;
    case 3:
        sub_02073398(v1);
        sub_02072EA4(v1, sub_02072534, sub_02072370);
        v1->unk_10 = 0;
        return;
    case 4:
        if (!sub_020733B4(v1)) {
            return;
        }

        sub_020733E0(v1);
        break;
    case 5:
        v0 = sub_0207340C(v1);

        if (v0 < 0) {
            return;
        }

        if (v0) {
            sub_02072EA4(v1, sub_02072878, NULL);
        } else {
            sub_02072EA4(v1, sub_020726B4, sub_02072534);
        }

        sub_02073398(v1);
        v1->unk_10 = 0;
        return;
    }

    v1->unk_10++;
    return;
}

void sub_020726B4(SysTask *param0, void *param1)
{
    int v0;
    UnkStruct_02072334 *v1 = (UnkStruct_02072334 *)param1;

    switch (v1->unk_10) {
    case 0:
        if (v1->unk_0C == NULL) {
            sub_020731F4(v1);
            sub_02072C98(v1, 0, 1);
        }

        if (sub_02073060(v1)) {
            sub_020732C4(v1, 3, v1->unk_16, 0, 1);
        } else {
            sub_020732C4(v1, 4, v1->unk_16, 0, 1);
        }
        break;
    case 1:
        if (!sub_020733B4(v1)) {
            return;
        }
        break;
    case 2:
        if (!(gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            return;
        }

        sub_02073398(v1);
        sub_02072EA4(v1, sub_02072534, sub_02072370);

        v1->unk_10 = 0;
        return;
    }

    v1->unk_10++;
    return;
}

void sub_02072754(SysTask *param0, void *param1)
{
    u8 v0;
    PartyMenu *partyMenu;
    UnkStruct_02072334 *v2 = (UnkStruct_02072334 *)param1;

    switch (v2->unk_10) {
    case 0:
        if (!sub_02073438(v2, 0)) {
            return;
        }

        sub_020734F4(v2, 1);
        break;
    case 1:
        if (!sub_02073524(v2, PARTY_MENU_MODE_MAILBOX)) {
            return;
        }
        break;
    case 2:
        if (!sub_02073480(v2)) {
            return;
        }
        break;
    case 3:
        if (!sub_02073438(v2, 1)) {
            return;
        }

        v0 = v2->partyMenu->selectedMonSlot;
        Heap_Free(v2->partyMenu);

        if (v0 == 7) {
            sub_02072EA4(v2, v2->unk_0C, NULL);
            v2->unk_10 = 0;
            return;
        }

        sub_020730B8(v2, v0, 0);
        sub_02072EA4(v2, sub_02072370, NULL);
        v2->unk_10 = 0;
        return;
    }

    v2->unk_10++;
    return;
}

void sub_020727F8(SysTask *param0, void *param1)
{
    int v0;
    UnkStruct_02072334 *v1 = (UnkStruct_02072334 *)param1;

    switch (v1->unk_10) {
    case 0:
        sub_020731F4(v1);
        sub_02072C98(v1, 0, 2);
        sub_020732C4(v1, 5, v1->unk_16, 0, 1);
        break;
    case 1:
        if (!sub_020733B4(v1)) {
            return;
        }
        break;
    case 2:
        if (!(gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            return;
        }

        sub_02073398(v1);
        sub_02072EA4(v1, sub_02072534, sub_02072370);
        v1->unk_10 = 0;
        return;
    }

    v1->unk_10++;
    return;
}

void sub_02072878(SysTask *param0, void *param1)
{
    int v0;
    u8 v1, v2;
    PartyMenu *partyMenu;
    UnkStruct_02072334 *v4 = (UnkStruct_02072334 *)param1;

    switch (v4->unk_10) {
    case 0:
        if (!sub_02073438(v4, 0)) {
            return;
        }

        sub_020734F4(v4, 1);

        if (Bag_GetItemQuantity(v4->bag, v4->unk_1C[v4->unk_18].item, v4->heapID) > 0) {
            v4->unk_13B_6 = 1;
        } else {
            v4->unk_13B_6 = 0;
        }
        break;
    case 1:

        if (!sub_02073524(v4, PARTY_MENU_MODE_GIVE_ITEM)) {
            return;
        }

        v1 = v4->partyMenu->selectedMonSlot;
        v2 = v4->partyMenu->menuSelectionResult;

        Heap_Free(v4->partyMenu);

        if ((v2 != 6) || (v1 == 7)) {
            v4->unk_0C = sub_020726B4;
            v4->unk_10 = 4;
            return;
        }

        v4->unk_17 = v1;
        v4->unk_1C[v4->unk_18].unk_01 = 0;
        break;
    case 2:
        v0 = sub_020735E8(v4);
        if (!v0) {
            return;
        }

        if (v0 == 1) {
            v4->unk_0C = sub_020726B4;
            v4->unk_10 = 4;
            return;
        }

        v4->unk_0C = sub_02072370;
        break;
    case 3:
        if (!sub_02073524(v4, PARTY_MENU_MODE_GIVE_MAIL)) {
            return;
        }

        Heap_Free(v4->partyMenu);
        sub_020730B8(v4, v4->unk_17, v4->unk_13B_6);
        v4->unk_13B_6 = 0;
        break;
    case 4:
        if (!sub_02073480(v4)) {
            return;
        }
        break;
    case 5:
        if (!sub_02073438(v4, 1)) {
            return;
        }

        sub_02072EA4(v4, v4->unk_0C, NULL);
        v4->unk_10 = 0;
        return;
    }

    ++v4->unk_10;
}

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

int sub_0207340C(UnkStruct_02072334 *param0);

int sub_02073438(UnkStruct_02072334 *param0, int param1);

int sub_02073480(UnkStruct_02072334 *param0);

int sub_020734F4(UnkStruct_02072334 *param0, u8 param1);

int sub_02073524(UnkStruct_02072334 *param0, int mode);

int sub_020735E8(UnkStruct_02072334 *param0);

BOOL sub_02073694(FieldTask *param0);

void sub_020736D8(FieldTask *param0);

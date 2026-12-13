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
static void sub_02072334(UnkStruct_02072334 *param0);
static void sub_02072364(SysTask *param0, void *param1);
static void sub_02072370(SysTask *param0, void *param1);
static void sub_02072390(SysTask *param0, void *param1);
static void sub_02072418(SysTask *param0, void *param1);
static void sub_02072470(SysTask *param0, void *param1);
static void sub_02072518(SysTask *param0, void *param1);
static void sub_02072534(SysTask *param0, void *param1);
static void sub_02072550(SysTask *param0, void *param1);
static void sub_020725D0(SysTask *param0, void *param1);
static void sub_020726B4(SysTask *param0, void *param1);
static void sub_02072754(SysTask *param0, void *param1);
static void sub_020727F8(SysTask *param0, void *param1);
static void sub_02072878(SysTask *param0, void *param1);
static void sub_02072EA4(UnkStruct_02072334 *param0, SysTaskFunc param1, SysTaskFunc param2);
static void sub_02072EB8(UnkStruct_02072EB8 *param0, u8 param1);
static void sub_02072ED0(UnkStruct_02072EB8 *param0, u8 param1, enum HeapID heapID);
static void sub_02072F04(UnkStruct_02072EB8 *param0, u8 param1);
void sub_020729B4(UnkStruct_02072334 *param0);
void sub_02072BBC(ListMenu *param0, u32 param1, u8 param2);
void sub_02072C0C(ListMenu *param0, u32 param1, u8 param2);
static void sub_02072C98(UnkStruct_02072334 *param0, u8 param1, u8 param2);
static void sub_02072DA4(ListMenu *param0, u32 param1, u8 param2);
static void sub_02072DB8(UnkStruct_02072334 *param0);
static void sub_02072E4C(UnkStruct_02072334 *param0);
static void sub_02072F30(UnkStruct_02072334 *param0, SaveData *saveData, enum HeapID heapID);
static void sub_02073020(UnkStruct_02072334 *param0, u8 param1);
static BOOL sub_02073060(UnkStruct_02072334 *param0);
static void sub_020730B8(UnkStruct_02072334 *param0, u8 param1, BOOL param2);
static void sub_02073130(UnkStruct_02072334 *param0);
static void sub_020731A4(UnkStruct_02072334 *param0);
static void sub_020731F4(UnkStruct_02072334 *param0);
static void sub_02073294(UnkStruct_02072334 *param0);
static void sub_020732C4(UnkStruct_02072334 *param0, int param1, u8 param2, u8 param3, int param4);
static void sub_02073398(UnkStruct_02072334 *param0);
static BOOL sub_020733B4(UnkStruct_02072334 *param0);
static void sub_020733E0(UnkStruct_02072334 *param0);
static int sub_0207340C(UnkStruct_02072334 *param0);
static int sub_02073438(UnkStruct_02072334 *param0, int param1);
static int sub_02073480(UnkStruct_02072334 *param0);
static int sub_020734F4(UnkStruct_02072334 *param0, u8 param1);
static int sub_02073524(UnkStruct_02072334 *param0, int mode);
static int sub_020735E8(UnkStruct_02072334 *param0);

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

void sub_020729B4(UnkStruct_02072334 *param0)
{
    u8 v0 = 0, v1 = 0;
    UnkStruct_02072EB8 *v2;
    static const WindowTemplate v3[2] = {
        { 0x3, 0x13, 0x1, 0xC, 0x10, 0xD, 0x295 },
        { 0x3, 0x1, 0x1, 0x9, 0x2, 0xD, 0x283 }
    };

    param0->unk_1A4 = ScrollPrompts_New(param0->heapID);

    ScrollPrompts_SetPosition(param0->unk_1A4, 200, 10, 138);
    ScrollPrompts_SetDrawFlag(param0->unk_1A4, SCROLL_PROMPT_TOP_ARROW, TRUE);
    ScrollPrompts_SetDrawFlag(param0->unk_1A4, SCROLL_PROMPT_BOTTOM_ARROW, TRUE);
    Window_AddFromTemplate(param0->unk_170, &(param0->unk_174), &v3[0]);
    Window_AddFromTemplate(param0->unk_170, &(param0->unk_194), &v3[1]);
    Window_FillTilemap(&param0->unk_174, (15 << 4) | 15);
    Window_FillTilemap(&param0->unk_194, (15 << 4) | 15);

    param0->unk_164 = StringList_New(param0->unk_1B + 1, param0->heapID);

    for (v0 = 0; v0 < 20; v0++) {
        v2 = &(param0->unk_1C[v0]);

        if (!v2->unk_01) {
            continue;
        }

        StringList_AddFromString(param0->unk_164, v2->unk_08, v2->unk_00);
        v1++;
    }

    StringList_AddFromString(param0->unk_164, param0->unk_110.unk_08, 0xFFFF);
    v1++;

    MI_CpuCopy8((void *)&Unk_020F0504, (void *)&(param0->unk_140), sizeof(ListMenuTemplate));

    param0->unk_140.window = &(param0->unk_174);
    param0->unk_140.choices = param0->unk_164;
    param0->unk_140.parent = (void *)param0;
    param0->unk_140.count = v1;
    param0->unk_140.yOffset = 6;
    param0->unk_140.cursorCallback = sub_02072C0C;
    param0->unk_140.printCallback = sub_02072BBC;

    if (param0->unk_13B_4) {
        if (param0->unk_13C == 0) {
            if ((param0->unk_13E != 0) && (param0->unk_13E >= (v1 - 1))) {
                --param0->unk_13E;
            }
        } else {
            if (param0->unk_13C + 7 >= v1) {
                --param0->unk_13C;
            }
        }

        param0->unk_13B_4 = 0;
    }

    param0->unk_160 = ListMenu_New(&(param0->unk_140), param0->unk_13C, param0->unk_13E, param0->heapID);

    Window_DrawStandardFrame(&param0->unk_174, 0, 1024 - (18 + 12) - 9, 11);
    Text_AddPrinterWithParamsAndColor(&param0->unk_194, FONT_SYSTEM, param0->unk_110.unk_0C, 2, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 15), NULL);
    Window_DrawStandardFrame(&param0->unk_194, 0, 1024 - (18 + 12) - 9, 11);
    Bg_ScheduleTilemapTransfer(param0->unk_170, 3);

    param0->unk_13B_0 = 0;
}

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

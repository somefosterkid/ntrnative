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

void sub_020731A4(UnkStruct_02072334 *param0)
{
    int v0;

    for (v0 = 0; v0 < 6; v0++) {
        String_Free(param0->unk_110.unk_10[v0]);
    }

    String_Free(param0->unk_110.unk_0C);
    String_Free(param0->unk_110.unk_08);
    String_Free(param0->unk_110.unk_04);
    StringTemplate_Free(param0->unk_110.unk_00);
    MessageLoader_Free(param0->unk_10C);
}

void sub_020731F4(UnkStruct_02072334 *param0)
{
    param0->unk_170 = FieldSystem_GetBgConfig(param0->fieldSystem);

    LoadMessageBoxGraphics(param0->unk_170, BG_LAYER_MAIN_3, 1024 - (18 + 12), 10, param0->unk_14, param0->heapID);
    LoadStandardWindowGraphics(param0->unk_170, BG_LAYER_MAIN_3, 1024 - (18 + 12) - 9, 11, 0, param0->heapID);

    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(13), param0->heapID);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(12), param0->heapID);

    Window_Add(param0->unk_170, &param0->unk_184, 3, 2, 19, 27, 4, 12, (1024 - (18 + 12) - 9) - 27 * 4);
    Window_FillTilemap(&param0->unk_184, 0);
}

void sub_02073294(UnkStruct_02072334 *param0)
{
    Window_ClearAndCopyToVRAM(&param0->unk_184);
    Window_Remove(&param0->unk_184);

    MI_CpuClear8(&param0->unk_184, sizeof(Window));
    param0->unk_170 = NULL;
}

void sub_020732C4(UnkStruct_02072334 *param0, int param1, u8 param2, u8 param3, int param4)
{
    String *v0;

    if (param4) {
        Window_DrawMessageBoxWithScrollCursor(&param0->unk_184, 1, 1024 - (18 + 12), 10);
    }

    Window_FillRectWithColor(&param0->unk_184, (15 << 4) | 15, 0, 0, 27 * 8, 4 * 8);
    RenderControlFlags_SetCanABSpeedUpPrint(TRUE);
    RenderControlFlags_SetAutoScrollFlags(AUTO_SCROLL_DISABLED);

    if (param1 == 0) {
        String_Clear(param0->unk_110.unk_04);
        StringTemplate_SetString(param0->unk_110.unk_00, 0, param0->unk_1C[param0->unk_18].unk_08, 2, 1, GAME_LANGUAGE);
        StringTemplate_Format(param0->unk_110.unk_00, param0->unk_110.unk_04, param0->unk_110.unk_10[param1]);

        v0 = param0->unk_110.unk_04;
    } else {
        v0 = param0->unk_110.unk_10[param1];
    }

    param0->unk_138 = Text_AddPrinterWithParamsAndColor(&param0->unk_184, FONT_MESSAGE, v0, 0, 0, param2, TEXT_COLOR(1, 2, 15), NULL);
    Window_CopyToVRAM(&param0->unk_184);
    param0->unk_139 = param3;
}

void sub_02073398(UnkStruct_02072334 *param0)
{
    Window_EraseMessageBox(&param0->unk_184, 1);
    Window_ClearAndCopyToVRAM(&param0->unk_184);
}

BOOL sub_020733B4(UnkStruct_02072334 *param0)
{
    if (Text_IsPrinterActive(param0->unk_138)) {
        return 0;
    }

    if (param0->unk_139) {
        sub_02073398(param0);
    }

    return 1;
}

void sub_020733E0(UnkStruct_02072334 *param0);

int sub_0207340C(UnkStruct_02072334 *param0);

int sub_02073438(UnkStruct_02072334 *param0, int param1);

int sub_02073480(UnkStruct_02072334 *param0);

int sub_020734F4(UnkStruct_02072334 *param0, u8 param1);

int sub_02073524(UnkStruct_02072334 *param0, int mode);

int sub_020735E8(UnkStruct_02072334 *param0);

BOOL sub_02073694(FieldTask *param0);

void sub_020736D8(FieldTask *param0);

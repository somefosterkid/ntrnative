#include "pch/global_pch.h"
#include "underground/pc.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "constants/map_object.h"

#include "field/field_system.h"
#include "underground/base_decoration.h"
#include "underground/item_list_menu.h"
#include "underground/manager.h"
#include "underground/menus.h"
#include "underground/mining.h"
#include "underground/player.h"
#include "underground/records.h"
#include "underground/secret_bases.h"
#include "underground/spheres.h"
#include "underground/text_printer.h"
#include "underground/traps.h"
#include "underground/vendors.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "coordinates.h"
#include "field_system.h"
#include "field_task.h"
#include "heap.h"
#include "list_menu.h"
#include "location.h"
#include "menu.h"
#include "message.h"
#include "player_avatar.h"
#include "render_window.h"
#include "save_player.h"
#include "screen_fade.h"
#include "scroll_prompts.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_flags.h"
#include "underground.h"
#include "unk_02033200.h"
#include "vars_flags.h"

#include "res/text/bank/underground_capture_flag.h"
#include "res/text/bank/underground_common.h"
#include "res/text/bank/underground_pc.h"

#define DP_UG_PC_MENU_BASE_TILE 761 // Platinum: 2 (InitMenu), 2 + 14 * 16 (InitRadarMenu)


#define DP_TEXT_BANK_UNDERGROUND_PC 580 // Platinum: 639


enum UndergroundPCMenuState {
    UG_PC_MENU_STATE_INIT = 0,
    UG_PC_MENU_STATE_MAIN,
    UG_PC_MENU_STATE_EXIT,
    UG_PC_MENU_STATE_DECORATE,
    UG_PC_MENU_STATE_INIT_CHECK_FLAGS = 6,
    UG_PC_MENU_STATE_CHECK_FLAGS,
    UG_PC_MENU_STATE_INIT_RADAR_MENU,
    UG_PC_MENU_STATE_RADAR_MENU_MAIN,
    UG_PC_MENU_STATE_START_TREASURE_RADAR,
    UG_PC_MENU_STATE_TREASURE_RADAR_NOT_AVAILABLE,
    UG_PC_MENU_STATE_START_SPHERE_RADAR,
    UG_PC_MENU_STATE_SPHERE_RADAR_NOT_AVAILABLE,
    UG_PC_MENU_STATE_START_TRAP_RADAR,
    UG_PC_MENU_STATE_TRAP_RADAR_NOT_AVAILABLE,
    UG_PC_MENU_STATE_EXIT_RADAR_ON_BUTTON_PRESS,
    UG_PC_MENU_STATE_INIT_STORE_GOODS,
    UG_PC_MENU_STATE_STORE_GOODS,
    UG_PC_MENU_STATE_STORE_GOODS_WAIT_FOR_MESSAGE,
    UG_PC_MENU_STATE_INIT_WITHDRAW_GOODS,
    UG_PC_MENU_STATE_WITHDRAW_GOODS,
    UG_PC_MENU_STATE_WITHDRAW_GOODS_WAIT_FOR_MESSAGE,
    UG_PC_MENU_STATE_WAIT_FOR_MESSAGE,
};

enum UndergroundPCMenuOption {
    UG_PC_MENU_OPTION_DECORATE = 0,
    UG_PC_MENU_OPTION_STORE_GOODS,
    UG_PC_MENU_OPTION_RECEIVE_GOODS,
    UG_PC_MENU_OPTION_CHECK_FLAGS,
    UG_PC_MENU_OPTION_USE_RADAR,
};

enum RadarMenuOption {
    RADAR_MENU_OPTION_TREASURE = 0,
    RADAR_MENU_OPTION_SPHERE,
    RADAR_MENU_OPTION_TRAP,
};

enum TakeFlagPromptState {
    TAKE_FLAG_PROMPT_STATE_INIT = 0,
    TAKE_FLAG_PROMPT_STATE_MAIN,
    TAKE_FLAG_PROMPT_STATE_EXIT,
};

enum DecorateState {
    DECORATE_STATE_FADE = 0,
    DECORATE_STATE_UPDATE_CAMERA,
    DECORATE_STATE_START,
    DECORATE_STATE_MAIN,
    DECORATE_STATE_REVERT_CAMERA,
    DECORATE_STATE_END,
};

typedef struct PCInteraction {
    u8 playerNetID;
    u8 pcNetID;
    u8 canTakeFlag;
} PCInteraction;

typedef struct DecorateContext {
    int state;
    int dummy;
    u8 unused;
} DecorateContext;

typedef struct TakeFlagPromptContext {
    int state;
    FieldSystem *fieldSystem;
    Menu *menu;
    PCInteraction pcInteraction;
    SysTask *sysTask;
} TakeFlagPromptContext;

void UndergroundPC_StartTakeFlagPromptTask(FieldSystem *fieldSystem, PCInteraction *pcInteraction);
void UndergroundPC_OpenPCMenu(FieldSystem *fieldSystem);
void UndergroundPC_UpdateCursorPos(UndergroundMenu *menu);

extern const WindowTemplate sYesNoWindowTemplate;


void UndergroundPC_InitMenu(UndergroundMenu *menu, int startBankEntry, int optionCount, CursorCallback cursorCallback, int unused)
{
    int trueOptionCount = optionCount + 1;
    BOOL radarEnabled = TRUE;

    if (UndergroundRecord_GetFlagRank(SaveData_GetUndergroundRecord(menu->fieldSystem->saveData)) < BASE_FLAG_GOLD) {
        radarEnabled = FALSE;
        trueOptionCount -= 1;
    }

    UndergroundMenu_EraseCurrentMenu(menu);

    menu->menuOptions = StringList_New(trueOptionCount, HEAP_ID_FIELD1);

    Window_Add(menu->fieldSystem->bgConfig, &menu->primaryWindow, BG_LAYER_MAIN_3, 17, 3, 14, trueOptionCount * 2, 13, DP_UG_PC_MENU_BASE_TILE);
    Window_DrawStandardFrame(&menu->primaryWindow, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);

    MessageLoader *loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_PC, HEAP_ID_FIELD1);

    for (int i = 0; i < trueOptionCount; i++) {
        if (i == trueOptionCount - 1) {
            StringList_AddFromMessageBank(menu->menuOptions, loader, startBankEntry + (UndergroundPC_Text_Exit - UndergroundPC_Text_Decorate), MENU_CANCEL);
        } else {
            StringList_AddFromMessageBank(menu->menuOptions, loader, startBankEntry + i, i);
        }
    }

    MessageLoader_Free(loader);

    ListMenuTemplate template;
    MI_CpuCopy8(UndergroundTextPrinter_GetListMenuTemplate(), &template, sizeof(ListMenuTemplate));

    template.count = trueOptionCount;
    template.maxDisplay = trueOptionCount;
    template.choices = menu->menuOptions;
    template.window = &menu->primaryWindow;

    if (cursorCallback) {
        template.cursorCallback = cursorCallback;
    }

    template.parent = menu;
    UndergroundMenu_MoveListCursorPosInBounds(menu, trueOptionCount, template.count);
    menu->listMenu = ListMenu_New(&template, menu->listMenuListPos, menu->listMenuCursorPos, HEAP_ID_FIELD1);
}

void UndergroundPC_InitRadarMenu(UndergroundMenu *menu, int startBankEntry, int optionCount, CursorCallback cursorCallback, int unused)
{
    int trueOptionCount = optionCount + 1;

    UndergroundMenu_EraseCurrentMenu(menu);

    menu->menuOptions = StringList_New(trueOptionCount, HEAP_ID_FIELD1);

    Window_Add(menu->fieldSystem->bgConfig, &menu->primaryWindow, BG_LAYER_MAIN_3, 17, 3, 14, trueOptionCount * 2, 13, DP_UG_PC_MENU_BASE_TILE - 14 * 16);
    Window_DrawStandardFrame(&menu->primaryWindow, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);

    MessageLoader *loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_PC, HEAP_ID_FIELD1);

    for (int i = 0; i < trueOptionCount; i++) {
        if (i == optionCount) {
            StringList_AddFromMessageBank(menu->menuOptions, loader, startBankEntry + i, MENU_CANCEL);
        } else {
            StringList_AddFromMessageBank(menu->menuOptions, loader, startBankEntry + i, i);
        }
    }

    MessageLoader_Free(loader);

    ListMenuTemplate template;
    MI_CpuCopy8(UndergroundTextPrinter_GetListMenuTemplate(), &template, sizeof(ListMenuTemplate));

    template.count = optionCount + 1;
    template.maxDisplay = trueOptionCount;
    template.choices = menu->menuOptions;
    template.window = &menu->primaryWindow;

    if (cursorCallback) {
        template.cursorCallback = cursorCallback;
    }

    template.parent = menu;
    UndergroundMenu_MoveListCursorPosInBounds(menu, trueOptionCount, template.count);
    menu->listMenu = ListMenu_New(&template, menu->listMenuListPos, menu->listMenuCursorPos, HEAP_ID_FIELD1);
}

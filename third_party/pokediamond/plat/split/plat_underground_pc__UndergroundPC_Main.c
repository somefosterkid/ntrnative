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


BOOL UndergroundPC_DecorateTask(FieldTask *task);
void UndergroundPC_PrintMenuItemDescription(ListMenu *listMenu, u32 menuItemIdx, u8 unused);
void UndergroundPC_PrintRadarMenuItemDescription(ListMenu *listMenu, u32 menuItemIdx, u8 unused);

void UndergroundPC_Main(SysTask *sysTask, void *data)
{
    UndergroundMenu *menu = data;
    DecorateContext *decorateCtx;

    switch (menu->state) {
    case UG_PC_MENU_STATE_INIT:
        menu->listMenuCursorPos = UndergroundMan_GetStoredCursorPos(UNDERGROUND_MENU_KEY_PC);
        menu->listMenuListPos = UndergroundMan_GetStoredListPos(UNDERGROUND_MENU_KEY_PC);
        menu->listMenuPos = menu->listMenuCursorPos;
        UndergroundPC_InitMenu(menu, UndergroundPC_Text_Decorate, 5, UndergroundPC_PrintMenuItemDescription, 0);
        menu->state = UG_PC_MENU_STATE_MAIN;
        break;
    case UG_PC_MENU_STATE_MAIN:
        UndergroundPC_HandleMenu(sysTask, menu);
        break;
    case UG_PC_MENU_STATE_EXIT:
        CommPlayerMan_ResumeFieldSystem();
        UndergroundMan_ClearCurrentSysTaskInfo();
        UndergroundPC_ExitPCMenu(sysTask, menu);
        break;
    case UG_PC_MENU_STATE_INIT_CHECK_FLAGS:
        UndergroundMenu_EraseCurrentMenu(menu);
        UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetMiscTextPrinter());
        menu->checkFlagsCtx = UndergroundRecords_ShowCheckFlagsScreen(menu->fieldSystem->bgConfig, SaveData_GetTrainerInfo(FieldSystem_GetSaveData(menu->fieldSystem)), SaveData_GetUnderground(FieldSystem_GetSaveData(menu->fieldSystem)), NULL, NULL);
        menu->state = UG_PC_MENU_STATE_CHECK_FLAGS;
        break;
    case UG_PC_MENU_STATE_CHECK_FLAGS:
        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
            UndergroundRecords_ExitCheckFlagsScreen(menu->checkFlagsCtx);
            menu->checkFlagsCtx = NULL;
            menu->state = UG_PC_MENU_STATE_INIT;
        }
        break;
    case UG_PC_MENU_STATE_INIT_RADAR_MENU:
        UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetMiscTextPrinter());
        menu->listMenuCursorPos = UndergroundMan_GetStoredCursorPos(UNDERGROUND_MENU_KEY_PC_RADAR);
        menu->listMenuListPos = UndergroundMan_GetStoredListPos(UNDERGROUND_MENU_KEY_PC_RADAR);
        menu->listMenuPos = menu->listMenuCursorPos;
        UndergroundPC_InitRadarMenu(menu, UndergroundPC_Text_TreasureSearch, 3, UndergroundPC_PrintRadarMenuItemDescription, 1);
        menu->state = UG_PC_MENU_STATE_RADAR_MENU_MAIN;
        break;
    case UG_PC_MENU_STATE_RADAR_MENU_MAIN:
        UndergroundPC_HandleRadarMenu(sysTask, menu);
        break;
    case UG_PC_MENU_STATE_START_TREASURE_RADAR:
        UndergroundMenu_EraseCurrentMenu(menu);
        UndergroundMan_SetTreasureRadarActive();
        TreasureRadar_Start();
        BrightnessController_StartTransition(1, -6, 0, GX_BLEND_PLANEMASK_BG0, BRIGHTNESS_MAIN_SCREEN);
        UndergroundTextPrinter_PrintText(UndergroundMan_GetMiscTextPrinter(), UndergroundPC_Text_TreasureRadarBootedUp, FALSE, NULL);
        menu->state = UG_PC_MENU_STATE_EXIT_RADAR_ON_BUTTON_PRESS;
        break;
    case UG_PC_MENU_STATE_TREASURE_RADAR_NOT_AVAILABLE:
        UndergroundTextPrinter_PrintText(UndergroundMan_GetMiscTextPrinter(), UndergroundPC_Text_TreasureRadarEntranceClosed, FALSE, NULL);
        menu->state = UG_PC_MENU_STATE_EXIT_RADAR_ON_BUTTON_PRESS;
        break;
    case UG_PC_MENU_STATE_START_SPHERE_RADAR:
        UndergroundMenu_EraseCurrentMenu(menu);
        UndergroundMan_SetSphereRadarActive();
        SphereRadar_Start();
        BrightnessController_StartTransition(1, -6, 0, GX_BLEND_PLANEMASK_BG0, BRIGHTNESS_MAIN_SCREEN);
        UndergroundTextPrinter_PrintText(UndergroundMan_GetMiscTextPrinter(), UndergroundPC_Text_SphereRadarBootedUp, FALSE, NULL);
        menu->state = UG_PC_MENU_STATE_EXIT_RADAR_ON_BUTTON_PRESS;
        break;
    case UG_PC_MENU_STATE_SPHERE_RADAR_NOT_AVAILABLE:
        UndergroundTextPrinter_PrintText(UndergroundMan_GetMiscTextPrinter(), UndergroundPC_Text_SphereRadarEntranceClosed, FALSE, NULL);
        menu->state = UG_PC_MENU_STATE_EXIT_RADAR_ON_BUTTON_PRESS;
        break;
    case UG_PC_MENU_STATE_START_TRAP_RADAR:
        UndergroundMenu_EraseCurrentMenu(menu);
        UndergroundMan_SetTrapRadarActive();
        TrapRadar_Start();
        BrightnessController_StartTransition(1, -6, 0, GX_BLEND_PLANEMASK_BG0, BRIGHTNESS_MAIN_SCREEN);
        UndergroundTextPrinter_PrintText(UndergroundMan_GetMiscTextPrinter(), UndergroundPC_Text_TrapRadarBootedUp, FALSE, NULL);
        menu->state = UG_PC_MENU_STATE_EXIT_RADAR_ON_BUTTON_PRESS;
        break;
    case UG_PC_MENU_STATE_TRAP_RADAR_NOT_AVAILABLE:
        UndergroundTextPrinter_PrintText(UndergroundMan_GetMiscTextPrinter(), UndergroundPC_Text_TrapRadarEntranceClosed, FALSE, NULL);
        menu->state = UG_PC_MENU_STATE_EXIT_RADAR_ON_BUTTON_PRESS;
        break;
    case UG_PC_MENU_STATE_EXIT_RADAR_ON_BUTTON_PRESS:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetMiscTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
                BrightnessController_StartTransition(1, 0, -6, GX_BLEND_PLANEMASK_BG0, BRIGHTNESS_MAIN_SCREEN);
                UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetMiscTextPrinter());

                if (CommServerClient_IsInClosedSecretBase()) {
                    UndergroundMan_DeactivateRadar();
                } else {
                    UndergroundMan_SetNormalRadarActive();
                }

                TrapRadar_Exit();
                TreasureRadar_Exit();
                SphereRadar_Exit();

                menu->state = UG_PC_MENU_STATE_INIT_RADAR_MENU;
            }
        }
        break;
    case UG_PC_MENU_STATE_DECORATE:
        if (menu->fieldSystem->task == NULL) {
            decorateCtx = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(DecorateContext));
            MI_CpuClear8(decorateCtx, sizeof(DecorateContext));
            decorateCtx->state = 0;
            decorateCtx->dummy = 0;
            FieldSystem_CreateTask(menu->fieldSystem, UndergroundPC_DecorateTask, decorateCtx);
        }

        UndergroundPC_ExitPCMenu(sysTask, menu);
        break;
    case UG_PC_MENU_STATE_INIT_STORE_GOODS:
        menu->listMenuCursorPos = UndergroundMan_GetStoredCursorPos(UNDERGROUND_MENU_KEY_STORE_GOODS);
        menu->listMenuListPos = UndergroundMan_GetStoredListPos(UNDERGROUND_MENU_KEY_STORE_GOODS);
        UndergroundMenu_OpenStoreGoodsMenu(menu);
        UndergroundMenu_PrintMenuDescription(menu, UndergroundPC_Text_GoodsOnHand);
        menu->state = UG_PC_MENU_STATE_STORE_GOODS;
        break;
    case UG_PC_MENU_STATE_STORE_GOODS:
        UndergroundPC_HandleStoreGoodsMenu(sysTask, menu);
        break;
    case UG_PC_MENU_STATE_STORE_GOODS_WAIT_FOR_MESSAGE:
        if (UndergroundPC_IsMessageClosed(menu)) {
            menu->state = UG_PC_MENU_STATE_INIT_STORE_GOODS;
        }
        break;
    case UG_PC_MENU_STATE_INIT_WITHDRAW_GOODS:
        menu->listMenuCursorPos = UndergroundMan_GetStoredCursorPos(UNDERGROUND_MENU_KEY_WITHDRAW_GOODS);
        menu->listMenuListPos = UndergroundMan_GetStoredListPos(UNDERGROUND_MENU_KEY_WITHDRAW_GOODS);
        UndergroundMenu_OpenWithdrawGoodsMenu(menu);
        UndergroundMenu_PrintMenuDescription(menu, UndergroundPC_Text_GoodsInPC);
        menu->state = UG_PC_MENU_STATE_WITHDRAW_GOODS;
        break;
    case UG_PC_MENU_STATE_WITHDRAW_GOODS:
        UndergroundPC_HandleWithdrawGoodsMenu(sysTask, menu);
        break;
    case UG_PC_MENU_STATE_WITHDRAW_GOODS_WAIT_FOR_MESSAGE:
        if (UndergroundPC_IsMessageClosed(menu)) {
            menu->state = UG_PC_MENU_STATE_INIT_WITHDRAW_GOODS;
        }
        break;
    case UG_PC_MENU_STATE_WAIT_FOR_MESSAGE:
        if (UndergroundPC_IsMessageClosed(menu)) {
            menu->state = UG_PC_MENU_STATE_INIT;
        }
        break;
    }
}

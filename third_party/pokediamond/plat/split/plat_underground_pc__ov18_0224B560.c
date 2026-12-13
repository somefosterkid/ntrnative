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

int UndergroundPC_GetPCOwnerNetIDAtCoordinates(CoordinatesU16 *coordinates, int dir);

BOOL UndergroundPC_TryUsePC(int netID, CoordinatesU16 *coordinates);

void UndergroundPC_ResumeFieldSystem(int unused);

void UndergroundPC_ProcessPCInteraction(int unused0, int unused1, void *data, void *data2);

int CommPacketSizeOf_PCInteraction(void);

BOOL UndergroundPC_TryDepositGood(int slot, UndergroundMenu *menu);

int UndergroundPC_TryWithdrawGood(int slot, UndergroundMenu *menu);

void UndergroundPC_PrintMenuItemDescription(ListMenu *listMenu, u32 menuItemIdx, u8 unused);

void UndergroundPC_PrintRadarMenuItemDescription(ListMenu *listMenu, u32 menuItemIdx, u8 unused);

BOOL UndergroundPC_HandleMenu(SysTask *sysTask, void *data);

void UndergroundPC_InitMenu(UndergroundMenu *menu, int startBankEntry, int optionCount, CursorCallback cursorCallback, int unused);

void UndergroundPC_InitRadarMenu(UndergroundMenu *menu, int startBankEntry, int optionCount, CursorCallback cursorCallback, int unused);

BOOL UndergroundPC_HandleRadarMenu(SysTask *sysTask, void *data)
{
    UndergroundMenu *menu = data;

    u32 input = ListMenu_ProcessInput(menu->listMenu);

    u16 listPos, cursorPos;
    ListMenu_GetListAndCursorPos(menu->listMenu, &listPos, &cursorPos);

    UndergroundMan_StoreCursorAndListPos(UNDERGROUND_MENU_KEY_PC_RADAR, cursorPos, listPos);
    UndergroundPC_UpdateCursorPos(menu);

    switch (input) {
    case MENU_NOTHING_CHOSEN:
        return FALSE;
    case MENU_CANCEL:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        menu->state = UG_PC_MENU_STATE_INIT;
        break;
    case RADAR_MENU_OPTION_TREASURE:
        if (CommServerClient_IsInClosedSecretBase()) {
            menu->state = UG_PC_MENU_STATE_TREASURE_RADAR_NOT_AVAILABLE;
        } else {
            menu->state = UG_PC_MENU_STATE_START_TREASURE_RADAR;
        }
        break;
    case RADAR_MENU_OPTION_SPHERE:
        if (CommServerClient_IsInClosedSecretBase()) {
            menu->state = UG_PC_MENU_STATE_SPHERE_RADAR_NOT_AVAILABLE;
        } else {
            menu->state = UG_PC_MENU_STATE_START_SPHERE_RADAR;
        }
        break;
    case RADAR_MENU_OPTION_TRAP:
        if (CommServerClient_IsInClosedSecretBase()) {
            menu->state = UG_PC_MENU_STATE_TRAP_RADAR_NOT_AVAILABLE;
        } else {
            menu->state = UG_PC_MENU_STATE_START_TRAP_RADAR;
        }
        break;
    default:
        menu->state = UG_PC_MENU_STATE_EXIT;
        break;
    }

    return TRUE;
}

BOOL UndergroundPC_HandleStoreGoodsMenu(SysTask *sysTask, void *data);

BOOL UndergroundPC_HandleWithdrawGoodsMenu(SysTask *sysTask, void *data);

BOOL UndergroundPC_IsMessageClosed(UndergroundMenu *unused);

void UndergroundPC_MoveCamera(BOOL isDecorating, FieldSystem *fieldSystem);

BOOL UndergroundPC_DecorateTask(FieldTask *task);

void UndergroundPC_ExitPCMenu(SysTask *sysTask, UndergroundMenu *menu);

void UndergroundPC_Main(SysTask *sysTask, void *data);

void UndergroundPC_OpenPCMenu(FieldSystem *fieldSystem);

void UndergroundPC_TakeFlagPromptTask(SysTask *sysTask, void *data);

void UndergroundPC_EndFlagPromptTask(SysTask *sysTask, void *data);

void UndergroundPC_StartTakeFlagPromptTask(FieldSystem *fieldSystem, PCInteraction *pcInteraction);

void UndergroundPC_ProcessTakeFlagAttempt(int unused0, int unused1, void *data, void *unused3);

void UndergroundPC_ProcessTakenFlag(int unused0, int unused1, void *data, void *unused3);

void UndergroundPC_UpdateCursorPos(UndergroundMenu *menu);

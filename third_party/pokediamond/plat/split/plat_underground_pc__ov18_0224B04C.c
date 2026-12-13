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

int UndergroundPC_GetPCOwnerNetIDAtCoordinates(CoordinatesU16 *coordinates, int dir)
{
    int netID;
    int x = coordinates->x;
    int z = coordinates->z;
    int modifier = 0;

    if (dir != DIR_NONE && dir != DIR_NORTH) {
        return NETID_NONE;
    }

    if (z == PC_COORDINATE_Z) {
        modifier = 0;
    } else if (z == PC_COORDINATE_Z + SECRET_BASE_DEPTH) {
        modifier = MAX_CONNECTED_PLAYERS; // bug: would lead to out of bounds array access
    } else {
        return NETID_NONE;
    }

    if (x == PC_COORDINATE_X || x == PC_COORDINATE_X + 1) {
        return 0;
    }

    for (netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        if (x == PC_COORDINATE_X + SECRET_BASE_WIDTH || x == PC_COORDINATE_X + 1 + SECRET_BASE_WIDTH) {
            return netID + modifier;
        }

        x -= SECRET_BASE_WIDTH;
    }

    return NETID_NONE;
}

BOOL UndergroundPC_TryUsePC(int netID, CoordinatesU16 *coordinates)
{
    int pcNetID = UndergroundPC_GetPCOwnerNetIDAtCoordinates(coordinates, CommPlayer_DirServer(netID));

    if (CommPlayer_Dir(pcNetID) == DIR_NONE) {
        pcNetID = NETID_NONE;
    }

    if (pcNetID != NETID_NONE) {
        CommPlayerMan_SetMovementEnabled(netID, FALSE);

        PCInteraction pcInteraction;
        pcInteraction.pcNetID = pcNetID;
        pcInteraction.playerNetID = netID;
        pcInteraction.canTakeFlag = FALSE;

        if (pcNetID != netID) {
            if (!UndergroundPlayer_IsHoldingFlag(netID)) {
                pcInteraction.canTakeFlag = TRUE;
            }
        } else {
            if (UndergroundPlayer_IsHoldingFlag(netID)) {
                u8 flagEventType = FLAG_EVENT_REGISTER;
                UndergroundPlayer_ProcessFlagEventType(netID, 1, &flagEventType, NULL);
                return TRUE;
            }
        }

        CommSys_SendDataFixedSizeServer(83, &pcInteraction);
        return TRUE;
    }

    return FALSE;
}

void UndergroundPC_ResumeFieldSystem(int unused)
{
    CommPlayerMan_ResumeFieldSystemWithContextBit(PAUSE_BIT_LINK_PC);
}

void UndergroundPC_ProcessPCInteraction(int unused0, int unused1, void *data, void *data2)
{
    PCInteraction *pcInteraction = data;
    FieldSystem *fieldSystem = data2;

    if (!CommSys_IsSendingMovementData()) {
        return;
    }

    if (pcInteraction->playerNetID == CommSys_CurNetId()) {
        if (pcInteraction->pcNetID == CommSys_CurNetId()) {
            Sound_PlayEffect(SEQ_SE_DP_PC_ON_sseq);
            CommPlayerMan_PauseFieldSystem();
            UndergroundPC_OpenPCMenu(fieldSystem);
        } else {
            CommPlayerMan_PauseFieldSystemWithContextBit(PAUSE_BIT_LINK_PC);

            if (pcInteraction->canTakeFlag) {
                UndergroundPC_StartTakeFlagPromptTask(fieldSystem, pcInteraction);
            } else {
                UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_YouAlreadyHaveFlag, TRUE, UndergroundPC_ResumeFieldSystem);
            }
        }
    }
}

int CommPacketSizeOf_PCInteraction(void)
{
    return sizeof(PCInteraction);
}

BOOL UndergroundPC_TryDepositGood(int slot, UndergroundMenu *menu)
{
    Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(menu->fieldSystem));
    enum Good goodID = Underground_GetGoodAtSlotBag(underground, slot);

    if (Underground_TryAddGoodPC(underground, goodID)) {
        Underground_RemoveGoodAtSlotBag(underground, slot);
        return TRUE;
    }

    return FALSE;
}

int UndergroundPC_TryWithdrawGood(int slot, UndergroundMenu *menu)
{
    Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(menu->fieldSystem));

    if (Underground_IsGoodAtSlotPlacedInBase(underground, slot)) {
        return -1;
    }

    enum Good goodID = Underground_GetGoodAtSlotPC(underground, slot);

    if (UndergroundInventory_TryAddGoodBag(goodID)) {
        Underground_RemoveGoodAtSlotPC(underground, slot);
        return TRUE;
    }

    return FALSE;
}

void UndergroundPC_PrintMenuItemDescription(ListMenu *listMenu, u32 menuItemIdx, u8 unused)
{
    ListMenu_GetAttribute(listMenu, LIST_MENU_PARENT);
    int index = menuItemIdx;

    if (menuItemIdx == MENU_CANCEL) {
        index = UndergroundPC_Text_ExitDescription - UndergroundPC_Text_DecorateDescription;
    }

    UndergroundTextPrinter_PrintTextInstant(UndergroundMan_GetMiscTextPrinter(), UndergroundPC_Text_DecorateDescription + index, FALSE, NULL);
}

void UndergroundPC_PrintRadarMenuItemDescription(ListMenu *listMenu, u32 menuItemIdx, u8 unused)
{
    ListMenu_GetAttribute(listMenu, LIST_MENU_PARENT);
    int index = menuItemIdx;

    if (menuItemIdx == MENU_CANCEL) {
        index = UndergroundPC_Text_CancelDescription - UndergroundPC_Text_TreasureSearchDescription;
    }

    UndergroundTextPrinter_PrintTextInstant(UndergroundMan_GetMiscTextPrinter(), UndergroundPC_Text_TreasureSearchDescription + index, FALSE, NULL);
}

BOOL UndergroundPC_HandleMenu(SysTask *sysTask, void *data)
{
    UndergroundMenu *menu = data;

    u32 input = ListMenu_ProcessInput(menu->listMenu);
    u16 listPos, cursorPos;
    ListMenu_GetListAndCursorPos(menu->listMenu, &listPos, &cursorPos);

    UndergroundMan_StoreCursorAndListPos(UNDERGROUND_MENU_KEY_PC, cursorPos, listPos);
    UndergroundPC_UpdateCursorPos(menu);

    switch (input) {
    case MENU_NOTHING_CHOSEN:
        return FALSE;
    case MENU_CANCEL:
        Sound_PlayEffect(SEQ_SE_DP_PC_LOGOFF_sseq);
        menu->state = UG_PC_MENU_STATE_EXIT;
        break;
    case UG_PC_MENU_OPTION_DECORATE:
        Underground *underground = SaveData_GetUnderground(menu->fieldSystem->saveData);

        if (Underground_GetGoodsCountPC(underground) == 0) {
            UndergroundTextPrinter_PrintText(UndergroundMan_GetMiscTextPrinter(), UndergroundPC_Text_StoreGoodsBeforeDecorating, FALSE, NULL);
            menu->state = UG_PC_MENU_STATE_WAIT_FOR_MESSAGE;
        } else if (CommServerClient_IsInClosedSecretBase()) {
            UndergroundMan_ClearCurrentSysTaskInfo();
            menu->state = UG_PC_MENU_STATE_DECORATE;
        } else {
            UndergroundTextPrinter_PrintText(UndergroundMan_GetMiscTextPrinter(), UndergroundPC_Text_CantDecorateWithEntranceOpen, FALSE, NULL);
            menu->state = UG_PC_MENU_STATE_WAIT_FOR_MESSAGE;
        }
        break;
    case UG_PC_MENU_OPTION_USE_RADAR:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        menu->state = UG_PC_MENU_STATE_INIT_RADAR_MENU;
        break;
    case UG_PC_MENU_OPTION_CHECK_FLAGS:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        menu->state = UG_PC_MENU_STATE_INIT_CHECK_FLAGS;
        break;
    case UG_PC_MENU_OPTION_STORE_GOODS:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        menu->state = UG_PC_MENU_STATE_INIT_STORE_GOODS;
        break;
    case UG_PC_MENU_OPTION_RECEIVE_GOODS:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        menu->state = UG_PC_MENU_STATE_INIT_WITHDRAW_GOODS;
        break;
    default:
        break;
    }

    return TRUE;
}

void UndergroundPC_InitMenu(UndergroundMenu *menu, int startBankEntry, int optionCount, CursorCallback cursorCallback, int unused);

void UndergroundPC_InitRadarMenu(UndergroundMenu *menu, int startBankEntry, int optionCount, CursorCallback cursorCallback, int unused);

BOOL UndergroundPC_HandleRadarMenu(SysTask *sysTask, void *data);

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

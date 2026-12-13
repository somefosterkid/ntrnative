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

BOOL UndergroundPC_HandleRadarMenu(SysTask *sysTask, void *data);

BOOL UndergroundPC_HandleStoreGoodsMenu(SysTask *sysTask, void *data);

BOOL UndergroundPC_HandleWithdrawGoodsMenu(SysTask *sysTask, void *data);

BOOL UndergroundPC_IsMessageClosed(UndergroundMenu *unused);

void UndergroundPC_MoveCamera(BOOL isDecorating, FieldSystem *fieldSystem);

BOOL UndergroundPC_DecorateTask(FieldTask *task);

void UndergroundPC_ExitPCMenu(SysTask *sysTask, UndergroundMenu *menu);

void UndergroundPC_Main(SysTask *sysTask, void *data);

void UndergroundPC_OpenPCMenu(FieldSystem *fieldSystem);

void UndergroundPC_TakeFlagPromptTask(SysTask *sysTask, void *data)
{
    TakeFlagPromptContext *ctx = data;

    switch (ctx->state) {
    case TAKE_FLAG_PROMPT_STATE_INIT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            ctx->menu = Menu_MakeYesNoChoice(ctx->fieldSystem->bgConfig, &sYesNoWindowTemplate, BASE_TILE_STANDARD_WINDOW_FRAME, 11, HEAP_ID_FIELD1);
            ctx->state = TAKE_FLAG_PROMPT_STATE_MAIN;
        }
        break;
    case TAKE_FLAG_PROMPT_STATE_MAIN:
        int input = Menu_ProcessInputAndHandleExit(ctx->menu, HEAP_ID_FIELD1);

        if (input == MENU_NOTHING_CHOSEN) {
            return;
        } else if (input == MENU_YES) {
            CommSys_SendDataFixedSize(89, &ctx->pcInteraction);
        } else {
            CommPlayerMan_ResumeFieldSystemWithContextBit(PAUSE_BIT_LINK_PC);
            UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
        }

        ctx->state = TAKE_FLAG_PROMPT_STATE_EXIT;
        ctx->menu = NULL;
        break;
    case TAKE_FLAG_PROMPT_STATE_EXIT:
        Heap_Free(ctx);
        UndergroundMan_ClearCurrentSysTaskInfo();
        SysTask_Done(sysTask);
        break;
    }
}

void UndergroundPC_EndFlagPromptTask(SysTask *sysTask, void *data)
{
    TakeFlagPromptContext *ctx = data;

    if (ctx->menu) {
        Menu_DestroyForExit(ctx->menu, HEAP_ID_FIELD1);
    }

    Heap_Free(ctx);
    SysTask_Done(sysTask);
}

void UndergroundPC_StartTakeFlagPromptTask(FieldSystem *fieldSystem, PCInteraction *pcInteraction)
{
    TakeFlagPromptContext *ctx = Heap_Alloc(HEAP_ID_FIELD1, sizeof(UndergroundMenu));

    MI_CpuFill8(ctx, 0, sizeof(TakeFlagPromptContext));

    ctx->state = TAKE_FLAG_PROMPT_STATE_INIT;
    ctx->fieldSystem = fieldSystem;
    ctx->sysTask = SysTask_Start(UndergroundPC_TakeFlagPromptTask, ctx, 10000);

    UndergroundTextPrinter_SetPlayerNameIndex0(UndergroundMan_GetCommonTextPrinter(), CommInfo_TrainerInfo(pcInteraction->pcNetID));
    UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_TakeFlagPrompt, FALSE, NULL);

    ctx->pcInteraction.playerNetID = pcInteraction->playerNetID;
    ctx->pcInteraction.pcNetID = pcInteraction->pcNetID;
    ctx->pcInteraction.canTakeFlag = pcInteraction->canTakeFlag;

    UndergroundMan_SetCurrentSysTask(ctx, ctx->sysTask, UndergroundPC_EndFlagPromptTask);
}

void UndergroundPC_ProcessTakeFlagAttempt(int unused0, int unused1, void *data, void *unused3)
{
    PCInteraction *pcInteraction = data;

    if (UndergroundPlayer_TryTakeFlagFromBase(pcInteraction->playerNetID, pcInteraction->pcNetID)) {
        CommSys_SendDataFixedSizeServer(90, pcInteraction);
    }
}

void UndergroundPC_ProcessTakenFlag(int unused0, int unused1, void *data, void *unused3)
{
    PCInteraction *pcInteraction = data;

    if (CommSys_CurNetId() == pcInteraction->playerNetID) {
        UndergroundTextPrinter_SetPlayerNameIndex0(UndergroundMan_GetCaptureFlagTextPrinter(), CommInfo_TrainerInfo(pcInteraction->pcNetID));
        UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_YouObtainedFlag, TRUE, UndergroundPC_ResumeFieldSystem);
        Sound_PlayBGM(SEQ_HATANIGE_sseq);
    }

    UndergroundPlayer_TryTakeFlagFromBase(pcInteraction->playerNetID, pcInteraction->pcNetID);
    SecretBases_QueueObtainedFlagMessage(pcInteraction->playerNetID, pcInteraction->pcNetID);
}

void UndergroundPC_UpdateCursorPos(UndergroundMenu *menu)
{
    u16 prevPos = menu->listMenuPos;
    ListMenu_CalcTrueCursorPos(menu->listMenu, &menu->listMenuPos);

    if (prevPos != menu->listMenuPos) {
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
    }
}

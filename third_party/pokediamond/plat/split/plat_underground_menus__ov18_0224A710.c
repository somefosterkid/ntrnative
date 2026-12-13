#include "underground/menus.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "constants/start_menu.h"
#include "generated/traps.h"

#include "field/field_system.h"
#include "overlay005/sprite_resource_manager.h"
#include "underground/item_list_menu.h"
#include "underground/manager.h"
#include "underground/mining.h"
#include "underground/player.h"
#include "underground/records.h"
#include "underground/secret_bases.h"
#include "underground/spheres.h"
#include "underground/text_printer.h"
#include "underground/traps.h"
#include "underground/vendors.h"

#include "bag.h"
#include "bg_window.h"
#include "brightness_controller.h"
#include "comm_player_manager.h"
#include "communication_system.h"
#include "field_map_change.h"
#include "field_system.h"
#include "font.h"
#include "gx_layers.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "player_avatar.h"
#include "render_window.h"
#include "save_player.h"
#include "scroll_prompts.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "trainer_info.h"
#include "underground.h"

#include "res/graphics/start_menu/start_menu.naix"
#include "res/text/bank/underground_capture_flag.h"
#include "res/text/bank/underground_common.h"
#include "res/text/bank/underground_goods.h"
#include "res/text/bank/underground_items.h"
#include "res/text/bank/underground_traps.h"

enum UndergroundSelectedMenuType {
    UNDERGROUND_MENU_SELECTED_SPHERE_TRAP = 1,
    UNDERGROUND_MENU_SELECTED_GOOD,
    UNDERGROUND_MENU_SELECTED_TREASURE,
};

enum UndergroundSelectedMenuOption {
    UNDERGROUND_MENU_OPTION_BURY = 1,
    UNDERGROUND_MENU_OPTION_TRASH,
    UNDERGROUND_MENU_OPTION_PUT_IN_BAG,
};

enum UndergroundMenuState {
    UNDERGROUND_MENU_STATE_INIT = 0,
    UNDERGROUND_MENU_STATE_START,
    UNDERGROUND_MENU_STATE_CLOSE,
    UNDERGROUND_MENU_STATE_CLOSE_LEAVE_PAUSED,
    UNDERGROUND_MENU_STATE_UNUSED,
    UNDERGROUND_MENU_STATE_TRAPS,
    UNDERGROUND_MENU_STATE_SPHERES,
    UNDERGROUND_MENU_STATE_TREASURES,
    UNDERGROUND_MENU_STATE_GOODS,
    UNDERGROUND_MENU_STATE_GIVE_GIFT,
    UNDERGROUND_MENU_STATE_TRAINER_RECORDS,
    UNDERGROUND_MENU_STATE_GO_UP_SELECTED,
    UNDERGROUND_MENU_STATE_WAIT_FOR_CONFIRM,
    UNDERGROUND_MENU_STATE_CLOSE_AFTER_TEXT,
    UNDERGROUND_MENU_STATE_CHANGE_STATE_AFTER_TEXT,
    UNDERGROUND_MENU_STATE_RETURN_TO_SURFACE,
    UNDERGROUND_MENU_STATE_SPHERE_SELECTED,
    UNDERGROUND_MENU_STATE_TREASURE_SELECTED,
    UNDERGROUND_MENU_STATE_TRAP_SELECTED,
    UNDERGROUND_MENU_STATE_GOOD_SELECTED,
};

#define UNDERGROUND_MENU_MAX_DISPLAY 6

#define UNDERGROUND_TRAP_DESCRIPTIONS_START UndergroundTraps_Text_MoveTrapUpDescription
#define UNDERGROUND_ITEM_DESCRIPTIONS_START UndergroundItems_Text_PrismSphereDescription
#define UNDERGROUND_GOOD_DESCRIPTIONS_START UndergroundGoods_Text_CloseDescription

typedef void (*SelectedOptionCallback)(UndergroundMenu *);
typedef void (*OpenMenuFn)(UndergroundMenu *);

typedef struct {
    Underground *underground;
    u8 selectedSlot;
    u8 selectedID;
} UndergroundMenuContext;

typedef struct ItemSelectedOption {
    u32 bankEntry;
    u32 index;
} ItemSelectedOption;

void UndergroundMenu_FreeSprites(UndergroundMenu *menu);
void UndergroundMenu_AnimateSprites(UndergroundMenu *menu);
void UndergroundMenu_SetStartMenuCursorPos(Sprite *sprite, u32 pos);
void UndergroundMenu_SetIconAnimationAndPalette(Sprite *sprite, u16 anim, u16 palette);
void UndergroundMenu_ChangeActiveMenuIcon(UndergroundMenu *menu, u16 oldIndex, u16 index);
void UndergroundMenu_TryTransitionIconAnimationToWiggle(Sprite *sprite);
void UndergroundMenu_Main(SysTask *sysTask, void *data);
BOOL UndergroundMenu_HandleStartMenu(SysTask *sysTask, void *data);
void UndergroundMenu_InitTrapsMenu(UndergroundMenu *menu, MoveItemCallback moveItemCallback);
BOOL UndergroundMenu_HandleTrapsMenu(SysTask *sysTask, void *data);
void UndergroundMenu_InitSpheresMenu(UndergroundMenu *menu, MoveItemCallback moveItemCallback);
BOOL UndergroundMenu_HandleSpheresMenu(SysTask *sysTask, void *data);
BOOL UndergroundMenu_HandleSphereSelectedMenu(SysTask *sysTask, void *data);
void UndergroundMenu_OpenSpheresMenu(UndergroundMenu *menu);
void UndergroundMenu_InitTreasuresMenu(UndergroundMenu *menu, MoveItemCallback moveItemCallback);
BOOL UndergroundMenu_HandleTreasuresMenu(SysTask *sysTask, void *data);
BOOL UndergroundMenu_HandleTreasureSelectedMenu(SysTask *sysTask, void *data);
void UndergroundMenu_CloseCallback(UndergroundMenu *menu);
void UndergroundMenu_GoUpCallback(UndergroundMenu *menu);
void UndergroundMenu_OpenTrainerRecords(UndergroundMenu *menu);
BOOL UndergroundMenu_HandleTrapSelectedMenu(SysTask *sysTask, void *data);
BOOL UndergroundMenu_HandleGoodSelectedMenu(SysTask *sysTask, void *data);
void UndergroundMenu_MainHoldingFlag(SysTask *sysTask, void *data);
void UndergroundMenu_InitGoodsMenu(UndergroundMenu *menu, MoveItemCallback moveItemCallback);
BOOL UndergroundMenu_HandleGoodsMenu(SysTask *sysTask, void *data);
BOOL UndergroundMenu_HandleGiftMenu(SysTask *sysTask, void *data);
void UndergroundMenu_ConfirmReturnToSurface(SysTask *sysTask, void *data);
void UndergroundMenu_CheckForReturnYesNo(SysTask *sysTask, void *data);
void UndergroundMenu_Free(SysTask *sysTask, UndergroundMenu *menu, BOOL leaveFieldSystemPaused);

extern UndergroundMenuContext *ctx;

extern const WindowTemplate sYesNoWindowTemplate;

// clang-format off
void UndergroundMenu_OpenTrapsMenu(UndergroundMenu *menu);
void UndergroundMenu_OpenGoodsMenu(UndergroundMenu *menu);
void UndergroundMenu_OpenTreasuresMenu(UndergroundMenu *menu);
static const struct {
    u32 bankEntry;
    SelectedOptionCallback callback;
} sUndergroundMenuOptions[] = {
    [UNDERGROUND_START_MENU_OPTION_TRAPS]     = { .bankEntry = UndergroundCommon_Text_Traps,          .callback = UndergroundMenu_OpenTrapsMenu      },
    [UNDERGROUND_START_MENU_OPTION_SPHERES]   = { .bankEntry = UndergroundCommon_Text_Spheres,        .callback = UndergroundMenu_OpenSpheresMenu    },
    [UNDERGROUND_START_MENU_OPTION_GOODS]     = { .bankEntry = UndergroundCommon_Text_Goods,          .callback = UndergroundMenu_OpenGoodsMenu      },
    [UNDERGROUND_START_MENU_OPTION_TREASURES] = { .bankEntry = UndergroundCommon_Text_Treasures,      .callback = UndergroundMenu_OpenTreasuresMenu  },
    [UNDERGROUND_START_MENU_OPTION_TRAINER]   = { .bankEntry = UndergroundCommon_Text_PlayerTemplate, .callback = UndergroundMenu_OpenTrainerRecords },
    [UNDERGROUND_START_MENU_OPTION_GO_UP]     = { .bankEntry = UndergroundCommon_Text_GoUp,           .callback = UndergroundMenu_GoUpCallback       },
    [UNDERGROUND_START_MENU_OPTION_CLOSE]     = { .bankEntry = UndergroundCommon_Text_Close,          .callback = UndergroundMenu_CloseCallback      }
};
// clang-format on

extern const ListMenuTemplate sListMenuTemplate;

extern const SpriteTemplate sSpriteTemplates[];

void UndergroundMenu_InitStartMenuSprites(UndergroundMenu *menu, u8 *optionList, u32 menuOptionCount);

void UndergroundMenu_FreeSprites(UndergroundMenu *menu);

void UndergroundMenu_AnimateSprites(UndergroundMenu *menu);

void UndergroundMenu_SetStartMenuCursorPos(Sprite *sprite, u32 pos);

void UndergroundMenu_SetIconAnimationAndPalette(Sprite *sprite, u16 anim, u16 palette);

void UndergroundMenu_ChangeActiveMenuIcon(UndergroundMenu *menu, u16 oldIndex, u16 index);

void UndergroundMenu_TryTransitionIconAnimationToWiggle(Sprite *sprite);

void UndergroundMenuContext_Init(Underground *underground);

void UndergroundMenuContext_Free(void);

int UndergroundMenu_GetTrapCount(void *menu);

int UndergroundMenu_GetGoodsCountPC(void *menu);

int UndergroundMenu_GetGoodAtSlotPC(int slot, void *menu);

int UndergroundMenu_GetGoodsCountBag(void *menu);

int UndergroundMenu_GetGoodAtSlotBag(int slot, void *menu);

void UndergroundMenu_RemoveSelectedGoodBag(enum Good goodID);

int UndergroundMenu_GetSphereCount(void *menu);

int UndergroundMenu_GetTrapAtSlot(int slot, void *menu);

int UndergroundMenu_GetSphereTypeAtSlot(int slot, void *menu);

int UndergroundMenu_GetSphereSizeAtSlot(int slot, void *menu);

int UndergroundMenu_GetTreasureCount(void *menu);

int UndergroundMenu_GetTreasureAtSlot(int slot, void *menu);

BOOL UndergroundInventory_TryAddSphere(enum SphereType sphereType, int sphereSize);

BOOL UndergroundInventory_TryAddTreasure(int treasureID);

BOOL UndergroundInventory_TryAddTrap(enum Trap trapID);

BOOL UndergroundInventory_TryAddGoodBag(enum Good goodID);

void UndergroundMenu_Start(ExitCallback exitCallback, FieldSystem *fieldSystem);

#define ADD_OPTION(__menuOption)             \
    do {                                     \
        listOut[optionCount] = __menuOption; \
        optionCount++;                       \
    } while (0)

u32 UndergroundMenu_MakeStartMenuOptionList(u8 *listOut);

void UndergroundMenu_InitStartMenu(UndergroundMenu *menu);

void UndergroundMenu_Main(SysTask *sysTask, void *data);

BOOL UndergroundMenu_HandleStartMenu(SysTask *sysTask, void *data);

void UndergroundMenu_EraseCurrentMenu(UndergroundMenu *menu);

extern ItemSelectedOption sSphereTrapOptions[3];

extern ItemSelectedOption sGoodOptions[2];

extern ItemSelectedOption sTreasureOptions[3];

void UndergroundMenu_InitItemSelectedMenu(UndergroundMenu *menu, int menuType);

void UndergroundMenu_CloseItemSelectedMenu(UndergroundMenu *menu);

void UndergroundMenu_ReturnToStartMenu(UndergroundMenu *menu);

void UndergroundMenu_RemoveSelectedTrap(enum Trap trapID);

void UndergroundMenu_PrintTrapDescription(ListMenu *listMenu, u32 index, u8 onInit);

void UndergroundMenu_OpenSellTrapsMenu(UndergroundMenu *menu);

void UndergroundMenu_OpenTrapsMenu(UndergroundMenu *menu);

void UndergroundMenu_InitTrapsMenu(UndergroundMenu *menu, MoveItemCallback moveItemCallback);

BOOL UndergroundMenu_HandleTrapsMenu(SysTask *sysTask, void *data);

BOOL UndergroundMenu_HandleTrapSelectedMenu(SysTask *sysTask, void *data);

void UndergroundMenu_RemoveSelectedSphere(enum SphereType sphereType);

void UndergroundMenu_PrintSphereDescription(ListMenu *listMenu, u32 index, u8 onInit);

void UndergroundMenu_OpenPayWithSpheresMenu(UndergroundMenu *menu);

void UndergroundMenu_OpenSpheresMenu(UndergroundMenu *menu);

void UndergroundMenu_InitSpheresMenu(UndergroundMenu *menu, MoveItemCallback moveItemCallback);

BOOL UndergroundMenu_HandleSpheresMenu(SysTask *sysTask, void *data);

BOOL UndergroundMenu_HandleSphereSelectedMenu(SysTask *sysTask, void *data);

void UndergroundMenu_PrintTreasureDescription(ListMenu *listMenu, u32 index, u8 onInit);

void UndergroundMenu_OpenSellTreasuresMenu(UndergroundMenu *menu);

void UndergroundMenu_OpenTreasuresMenu(UndergroundMenu *menu);

void UndergroundMenu_InitTreasuresMenu(UndergroundMenu *menu, MoveItemCallback moveItemCallback);

BOOL UndergroundMenu_HandleTreasuresMenu(SysTask *sysTask, void *data);

BOOL UndergroundMenu_HandleTreasureSelectedMenu(SysTask *sysTask, void *data);

void UndergroundMenu_CloseCallback(UndergroundMenu *menu);

void UndergroundMenu_GoUpCallback(UndergroundMenu *menu);

void UndergroundMenu_ConfirmReturnToSurface(SysTask *sysTask, void *data)
{
    UndergroundMenu *menu = data;

    if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
        menu->yesNoMenu = Menu_MakeYesNoChoice(menu->fieldSystem->bgConfig, &sYesNoWindowTemplate, BASE_TILE_STANDARD_WINDOW_FRAME, 11, HEAP_ID_FIELD1);
        menu->state = UNDERGROUND_MENU_STATE_WAIT_FOR_CONFIRM;
    }
}

void UndergroundMenu_CheckForReturnYesNo(SysTask *sysTask, void *data)
{
    UndergroundMenu *menu = data;
    int result = Menu_ProcessInputAndHandleExit(menu->yesNoMenu, HEAP_ID_FIELD1);

    if (result == MENU_NOTHING_CHOSEN) {
        return;
    } else if (result == MENU_YES) {
        menu->state = UNDERGROUND_MENU_STATE_RETURN_TO_SURFACE;
    } else {
        UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
        UndergroundMenu_ReturnToStartMenu(menu);
    }

    menu->yesNoMenu = NULL;
}

void UndergroundMenu_ReturnToStartMenuCallback(void *data)
{
    UndergroundMenu *menu = data;
    UndergroundMenu_ReturnToStartMenu(menu);
}

void UndergroundMenu_OpenTrainerRecords(UndergroundMenu *menu)
{
    UndergroundMenu_EraseCurrentMenu(menu);
    UndergroundRecords_RetrieveTrainerScore();
    UndergroundRecords_ShowTrainerCase(menu->fieldSystem->bgConfig, SaveData_GetTrainerInfo(FieldSystem_GetSaveData(menu->fieldSystem)), UndergroundMenu_ReturnToStartMenuCallback, menu, TRUE);
    menu->state = UNDERGROUND_MENU_STATE_TRAINER_RECORDS;
}

void UndergroundMenu_StartHoldingFlag(ExitCallback exitCallback, FieldSystem *fieldSystem)
{
    UndergroundMenu *menu = Heap_Alloc(HEAP_ID_FIELD1, sizeof(UndergroundMenu));

    MI_CpuFill8(menu, 0, sizeof(UndergroundMenu));

    menu->fieldSystem = fieldSystem;
    menu->exitCallback = exitCallback;
    menu->state = UNDERGROUND_MENU_STATE_INIT;
    menu->string = String_Init(50 * 2, HEAP_ID_FIELD1);
    menu->fmtString = String_Init(50 * 2, HEAP_ID_FIELD1);
    menu->template = StringTemplate_Default(HEAP_ID_FIELD1);

    CommPlayerMan_PauseFieldSystem();

    UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_PromptThrowAwayFlag, FALSE, NULL);
    menu->sysTask = SysTask_Start(UndergroundMenu_MainHoldingFlag, menu, 10000);
    UndergroundMan_SetCurrentSysTask(menu, menu->sysTask, UndergroundMenu_ResetBrightnessAndExit);
}

void UndergroundMenu_ConfirmThrowAwayFlag(UndergroundMenu *menu)
{
    if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCaptureFlagTextPrinter())) {
        menu->yesNoMenu = Menu_MakeYesNoChoice(menu->fieldSystem->bgConfig, &sYesNoWindowTemplate, BASE_TILE_STANDARD_WINDOW_FRAME, 11, HEAP_ID_FIELD1);
        menu->state = UNDERGROUND_MENU_STATE_START;
    }
}

void UndergroundMenu_CheckForThrowAwayYesNo(UndergroundMenu *menu)
{
    int input = Menu_ProcessInputAndHandleExit(menu->yesNoMenu, HEAP_ID_FIELD1);

    if (input == MENU_NOTHING_CHOSEN) {
        return;
    } else if (input == MENU_YES) {
        menu->state = UNDERGROUND_MENU_STATE_CLOSE_LEAVE_PAUSED;
    } else {
        menu->state = UNDERGROUND_MENU_STATE_CLOSE;
    }

    menu->yesNoMenu = NULL;
}

void UndergroundMenu_Free(SysTask *sysTask, UndergroundMenu *menu, BOOL leaveFieldSystemPaused)
{
    if (menu->yesNoMenu) {
        Menu_DestroyForExit(menu->yesNoMenu, HEAP_ID_FIELD1);
    }

    String_Free(menu->string);
    String_Free(menu->fmtString);
    StringTemplate_Free(menu->template);

    UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCaptureFlagTextPrinter());
    UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());

    if (menu->exitCallback != NULL) {
        menu->exitCallback(0);
    }

    menu->sysTask = NULL;

    if (menu->scrollPrompts) {
        ScrollPrompts_Free(menu->scrollPrompts);
    }

    Heap_Free(menu);

    if (!leaveFieldSystemPaused) {
        CommPlayerMan_ResumeFieldSystem();
    }

    SysTask_Done(sysTask);
}

void UndergroundMenu_MainHoldingFlag(SysTask *sysTask, void *data)
{
    UndergroundMenu *menu = data;

    if (!UndergroundPlayer_IsHoldingFlag(CommSys_CurNetId())) {
        if (menu->state == UNDERGROUND_MENU_STATE_INIT || menu->state == UNDERGROUND_MENU_STATE_START) {
            menu->state = UNDERGROUND_MENU_STATE_CLOSE;
        }
    }

    switch (menu->state) {
    case UNDERGROUND_MENU_STATE_INIT:
        UndergroundMenu_ConfirmThrowAwayFlag(data);
        break;
    case UNDERGROUND_MENU_STATE_START:
        UndergroundMenu_CheckForThrowAwayYesNo(data);
        break;
    case UNDERGROUND_MENU_STATE_CLOSE:
        UndergroundMan_ClearCurrentSysTaskInfo();
        UndergroundMenu_Free(sysTask, data, FALSE);
        return;
    case UNDERGROUND_MENU_STATE_CLOSE_LEAVE_PAUSED:
        UndergroundMan_ClearCurrentSysTaskInfo();
        UndergroundMenu_Free(sysTask, data, TRUE);
        u8 flagEventType = FLAG_EVENT_DISCARD;
        CommSys_SendDataFixedSize(84, &flagEventType);
        return;
    case UNDERGROUND_MENU_STATE_UNUSED:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCaptureFlagTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                menu->state = UNDERGROUND_MENU_STATE_CLOSE;
            }
        }
        break;
    }
}

void UndergroundMenu_PrintGoodDescription(ListMenu *listMenu, u32 index, u8 onInit)
{
    UndergroundMenu *menu = (UndergroundMenu *)ListMenu_GetAttribute(listMenu, LIST_MENU_PARENT);
    GetItemFunc getGood = menu->getItem;
    int bankEntry;
    enum Good goodID = getGood(index, menu);

    if (index == MENU_CANCEL) {
        bankEntry = UndergroundGoods_Text_CloseDescription;
    } else {
        bankEntry = UNDERGROUND_GOOD_DESCRIPTIONS_START + goodID - 1;
    }

    UndergroundTextPrinter_PrintTextInstant(UndergroundMan_GetItemNameTextPrinter(), bankEntry, FALSE, NULL);
}

void UndergroundMenu_ColorPlacedGoods(ListMenu *listMenu, u32 index, u8 yOffset)
{
    UndergroundMenu *menu = (UndergroundMenu *)ListMenu_GetAttribute(listMenu, LIST_MENU_PARENT);
    Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(menu->fieldSystem));

    if (!Underground_IsGoodAtSlotPlacedInBase(underground, index)) {
        ListMenu_SetAltTextColors(listMenu, 1, 15, 2);
    } else {
        ListMenu_SetAltTextColors(listMenu, 2, 15, 2);
    }
}

void UndergroundMenu_OpenSellGoodsMenu(UndergroundMenu *menu)
{
    menu->getItemCount = UndergroundMenu_GetGoodsCountBag;
    menu->getItem = UndergroundMenu_GetGoodAtSlotBag;
    menu->printCallback = NULL;

    UndergroundMenu_InitGoodsMenu(menu, NULL);
}

void UndergroundMenu_OpenGoodsMenu(UndergroundMenu *menu)
{
    menu->listMenuCursorPos = UndergroundMan_GetStoredCursorPos(UNDERGROUND_MENU_KEY_GOODS);
    menu->listMenuListPos = UndergroundMan_GetStoredListPos(UNDERGROUND_MENU_KEY_GOODS);
    menu->getItemCount = UndergroundMenu_GetGoodsCountBag;
    menu->getItem = UndergroundMenu_GetGoodAtSlotBag;
    menu->cursorCallback = UndergroundMenu_PrintGoodDescription;
    menu->printCallback = NULL;
    menu->itemSelectedMenuPos = menu->listMenuCursorPos;

    UndergroundMenu_InitGoodsMenu(menu, Underground_MoveGoodBag);
}

void UndergroundMenu_OpenStoreGoodsMenu(UndergroundMenu *menu)
{
    menu->getItemCount = UndergroundMenu_GetGoodsCountBag;
    menu->getItem = UndergroundMenu_GetGoodAtSlotBag;
    menu->cursorCallback = UndergroundMenu_PrintGoodDescription;
    menu->printCallback = NULL;

    UndergroundMenu_InitGoodsMenu(menu, Underground_MoveGoodBag);
}

void UndergroundMenu_OpenWithdrawGoodsMenu(UndergroundMenu *menu)
{
    menu->getItemCount = UndergroundMenu_GetGoodsCountPC;
    menu->getItem = UndergroundMenu_GetGoodAtSlotPC;
    menu->cursorCallback = UndergroundMenu_PrintGoodDescription;
    menu->printCallback = UndergroundMenu_ColorPlacedGoods;

    UndergroundMenu_InitGoodsMenu(menu, Underground_MoveGoodPC);
}

void UndergroundMenu_InitGoodsMenu(UndergroundMenu *menu, MoveItemCallback moveItemCallback);

BOOL UndergroundMenu_HandleGoodsMenu(SysTask *sysTask, void *data);

BOOL UndergroundMenu_HandleGoodSelectedMenu(SysTask *sysTask, void *data);

void UndergroundMenu_Exit(void *data, u32 input);

BOOL UndergroundMenu_HandleGiftMenu(SysTask *sysTask, void *data);

void *UndergroundMenu_StartGiftMenu(ExitCallback exitCallback, FieldSystem *fieldSystem);

void UndergroundMenu_MoveListCursorPosInBounds(UndergroundMenu *menu, int maxDisplay, int count);

void UndergroundMenu_ResetBrightnessAndExit(SysTask *sysTask, void *data);

void UndergroundMenu_UpdateScrollPrompts(UndergroundMenu *menu, int listPos, int count, int maxDisplay);

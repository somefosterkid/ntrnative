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

void UndergroundMenu_Main(SysTask *sysTask, void *data)
{
    UndergroundMenu *menu = data;

    switch (menu->state) {
    case UNDERGROUND_MENU_STATE_INIT:
        UndergroundMenu_InitStartMenu(menu);
        menu->state++;
        break;
    case UNDERGROUND_MENU_STATE_START:
        UndergroundMenu_HandleStartMenu(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_CLOSE:
        UndergroundMenu_EraseCurrentMenu(menu);
        UndergroundMan_ClearCurrentSysTaskInfo();
        UndergroundMenu_Free(sysTask, menu, FALSE);
        return;
    case UNDERGROUND_MENU_STATE_CLOSE_LEAVE_PAUSED:
        UndergroundMenu_EraseCurrentMenu(menu);
        UndergroundMan_ClearCurrentSysTaskInfo();
        UndergroundMenu_Free(sysTask, menu, TRUE);
        return;
    case UNDERGROUND_MENU_STATE_TRAPS:
        UndergroundMenu_HandleTrapsMenu(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_SPHERES:
        UndergroundMenu_HandleSpheresMenu(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_TREASURES:
        UndergroundMenu_HandleTreasuresMenu(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_GOODS:
        UndergroundMenu_HandleGoodsMenu(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_GIVE_GIFT:
        UndergroundMenu_HandleGiftMenu(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_TRAINER_RECORDS:
        break;
    case UNDERGROUND_MENU_STATE_GO_UP_SELECTED:
        UndergroundMenu_ConfirmReturnToSurface(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_WAIT_FOR_CONFIRM:
        UndergroundMenu_CheckForReturnYesNo(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_CLOSE_AFTER_TEXT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
                UndergroundMenu_Free(sysTask, menu, FALSE);
                UndergroundMan_ClearCurrentSysTaskInfo();
                return;
            }
        }
        break;
    case UNDERGROUND_MENU_STATE_CHANGE_STATE_AFTER_TEXT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                OpenMenuFn openNextMenu = (OpenMenuFn)menu->openMenuFn;

                openNextMenu(menu);
                menu->state = menu->nextState;
            }
        }
        break;
    case UNDERGROUND_MENU_STATE_RETURN_TO_SURFACE:
        UndergroundMenu_EraseCurrentMenu(menu);
        UndergroundMenu_Free(sysTask, menu, TRUE);
        UndergroundMan_ClearCurrentSysTaskInfo();
        FieldTask_SetUndergroundMapChange(menu->fieldSystem);
        return;
    case UNDERGROUND_MENU_STATE_TRAP_SELECTED:
        UndergroundMenu_HandleTrapSelectedMenu(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_SPHERE_SELECTED:
        UndergroundMenu_HandleSphereSelectedMenu(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_TREASURE_SELECTED:
        UndergroundMenu_HandleTreasureSelectedMenu(sysTask, data);
        break;
    case UNDERGROUND_MENU_STATE_GOOD_SELECTED:
        UndergroundMenu_HandleGoodSelectedMenu(sysTask, data);
        break;
    }
}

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

void UndergroundMenu_ConfirmReturnToSurface(SysTask *sysTask, void *data);

void UndergroundMenu_CheckForReturnYesNo(SysTask *sysTask, void *data);

void UndergroundMenu_ReturnToStartMenuCallback(void *data);

void UndergroundMenu_OpenTrainerRecords(UndergroundMenu *menu);

void UndergroundMenu_StartHoldingFlag(ExitCallback exitCallback, FieldSystem *fieldSystem);

void UndergroundMenu_ConfirmThrowAwayFlag(UndergroundMenu *menu);

void UndergroundMenu_CheckForThrowAwayYesNo(UndergroundMenu *menu);

void UndergroundMenu_Free(SysTask *sysTask, UndergroundMenu *menu, BOOL leaveFieldSystemPaused);

void UndergroundMenu_MainHoldingFlag(SysTask *sysTask, void *data);

void UndergroundMenu_PrintGoodDescription(ListMenu *listMenu, u32 index, u8 onInit);

void UndergroundMenu_ColorPlacedGoods(ListMenu *listMenu, u32 index, u8 yOffset);

void UndergroundMenu_OpenSellGoodsMenu(UndergroundMenu *menu);

void UndergroundMenu_OpenGoodsMenu(UndergroundMenu *menu);

void UndergroundMenu_OpenStoreGoodsMenu(UndergroundMenu *menu);

void UndergroundMenu_OpenWithdrawGoodsMenu(UndergroundMenu *menu);

void UndergroundMenu_InitGoodsMenu(UndergroundMenu *menu, MoveItemCallback moveItemCallback);

BOOL UndergroundMenu_HandleGoodsMenu(SysTask *sysTask, void *data);

BOOL UndergroundMenu_HandleGoodSelectedMenu(SysTask *sysTask, void *data);

void UndergroundMenu_Exit(void *data, u32 input);

BOOL UndergroundMenu_HandleGiftMenu(SysTask *sysTask, void *data);

void *UndergroundMenu_StartGiftMenu(ExitCallback exitCallback, FieldSystem *fieldSystem);

void UndergroundMenu_MoveListCursorPosInBounds(UndergroundMenu *menu, int maxDisplay, int count);

void UndergroundMenu_ResetBrightnessAndExit(SysTask *sysTask, void *data);

void UndergroundMenu_UpdateScrollPrompts(UndergroundMenu *menu, int listPos, int count, int maxDisplay);

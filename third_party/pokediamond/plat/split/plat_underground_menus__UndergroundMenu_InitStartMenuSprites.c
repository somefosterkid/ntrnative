#include "pch/global_pch.h"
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


void UndergroundMenu_InitStartMenuSprites(UndergroundMenu *menu, u8 *optionList, u32 menuOptionCount)
{
    SpriteResourceCapacities capacities = {
        .asStruct = {
            .charCapacity = 8,
            .plttCapacity = 1,
            .cellCapacity = 2,
            .animCapacity = 2,
            .mcellCapacity = 0,
            .manimCapacity = 0,
        }
    };

    SpriteResourceManager_SetCapacities(&menu->spriteManager, &capacities, UNDERGROUND_START_MENU_OPTION_COUNT + 1, HEAP_ID_FIELD2);
    SpriteResourceManager_AddPalette(&menu->spriteManager, NARC_INDEX_GRAPHIC__MENU_GRA, underground_menu_NCLR, FALSE, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 14528);
    SpriteResourceManager_AddCell(&menu->spriteManager, NARC_INDEX_GRAPHIC__MENU_GRA, cursor_cell_NCER, FALSE, 14528);
    SpriteResourceManager_AddAnimation(&menu->spriteManager, NARC_INDEX_GRAPHIC__MENU_GRA, cursor_anim_NANR, FALSE, 14528);
    SpriteResourceManager_AddTiles(&menu->spriteManager, NARC_INDEX_GRAPHIC__MENU_GRA, cursor_NCGR, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 14528);

    menu->sprites[CURSOR_SPRITE_INDEX] = SpriteResourceManager_CreateManagedSprite(&menu->spriteManager, &sSpriteTemplates[CURSOR_TEMPLATE]);

    UndergroundMenu_SetStartMenuCursorPos(menu->sprites[CURSOR_SPRITE_INDEX]->sprite, menu->menuCursorPos);

    SpriteResourceManager_AddCell(&menu->spriteManager, NARC_INDEX_GRAPHIC__MENU_GRA, underground_icons_cell_NCER, FALSE, 14529);
    SpriteResourceManager_AddAnimation(&menu->spriteManager, NARC_INDEX_GRAPHIC__MENU_GRA, underground_icons_anim_NANR, FALSE, 14529);
    SpriteResourceManager_AddTiles(&menu->spriteManager, NARC_INDEX_GRAPHIC__MENU_GRA, underground_icons_NCGR, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 14529);


    for (u32 i = 0; i < menuOptionCount; i++) {
        SpriteTemplate template = sSpriteTemplates[ICON_TEMPLATE];
        template.y += 24 * i;
        template.animIdx = optionList[i] * ICON_ANIM_COUNT;

        menu->sprites[i + 1] = SpriteResourceManager_CreateManagedSprite(&menu->spriteManager, &template);

        VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };
        Sprite_SetAffineScaleEx(menu->sprites[i + 1]->sprite, &scale, AFFINE_OVERWRITE_MODE_NORMAL);
    }

    UndergroundMenu_SetIconAnimationAndPalette(menu->sprites[menu->menuCursorPos + 1]->sprite, ICON_ANIM_WIGGLE, PALETTE_COLORED);
    menu->spriteCount = menuOptionCount + 1;
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);
}

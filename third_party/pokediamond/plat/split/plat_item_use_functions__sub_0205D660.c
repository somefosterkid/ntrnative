#include "item_use_functions.h"

#include "nitro/types.h"
#include <nitro.h>
#include <string.h>

#include "constants/savedata/vars_flags.h"

#include "struct_decls/map_object.h"

#include "applications/mail.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "applications/poffin_case/main.h"
#include "field/field_system.h"
#include "overlay005/fieldmap.h"
#include "overlay005/fishing.h"
#include "overlay005/ov5_021DFB54.h"
#include "overlay005/ov5_021F007C.h"
#include "overlay005/save_info_window.h"
#include "overlay005/struct_ov5_021F0468_decl.h"
#include "overlay006/field_warp.h"
#include "savedata/save_table.h"

#include "bag.h"
#include "bag_context.h"
#include "berry_patch_manager.h"
#include "bg_window.h"
#include "field_bgm.h"
#include "field_map_change.h"
#include "field_message.h"
#include "field_system.h"
#include "field_task.h"
#include "game_options.h"
#include "heap.h"
#include "item.h"
#include "item_use_functions.h"
#include "items.h"
#include "mail.h"
#include "map_header.h"
#include "map_header_data.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "party.h"
#include "player_avatar.h"
#include "player_move.h"
#include "pokedex.h"
#include "pokeradar.h"
#include "render_window.h"
#include "save_player.h"
#include "screen_fade.h"
#include "script_manager.h"
#include "sound.h"
#include "start_menu.h"
#include "string_gf.h"
#include "system.h"
#include "system_flags.h"
#include "system_vars.h"
#include "terrain_collision_manager.h"
#include "unk_0203C954.h"
#include "unk_0203D1B8.h"
#include "unk_0206B9D8.h"
#include "vars_flags.h"

#include "res/text/bank/location_names.h"

typedef struct ItemUseFuncDat {
    ItemMenuUseFunc useItemFromMenuFunc;
    ItemFieldUseFunc useItemInFieldFunc;
    ItemCheckUseFunc canUseItemFunc;
} ItemUseFuncDat;

void *FieldSystem_OpenTownMapItem(FieldSystem *fieldSystem);
static void ItemUseContext_InitForDistortionWorld(FieldSystem *fieldSystem, ItemUseContext *usageContext);
void UseHealingItemFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseTownMapFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseExplorerKitFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseBicycleFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseJournalFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseTMHMFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseMailFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseBerryFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UsePoffinCaseFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UsePalPadFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UsePokeRadarFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseSprayDuckFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseMulchFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseHoneyFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseVsSeekerFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseOldRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseGoodRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseSuperRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseEvoStoneFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseEscapeRopeFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseAzureFluteFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseVsRecorderFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseGracideaFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
BOOL UseBicycleInField(ItemFieldUseContext *usageContext);
BOOL UseJournalInField(ItemFieldUseContext *usageContext);
BOOL UseOldRodInField(ItemFieldUseContext *usageContext);
BOOL UseGoodRodInField(ItemFieldUseContext *usageContext);
BOOL UseSuperRodInField(ItemFieldUseContext *usageContext);
static BOOL UseBagMessageItem(ItemFieldUseContext *usageContext);
static BOOL UseTownMapInField(ItemFieldUseContext *usageContext);
BOOL UsePoffinCaseInField(ItemFieldUseContext *usageContext);
BOOL UsePalPadInField(ItemFieldUseContext *usageContext);
static BOOL UseExplorerKitInField(ItemFieldUseContext *usageContext);
BOOL UsePokeRadarInField(ItemFieldUseContext *usageContext);
BOOL UseSprayDuckInField(ItemFieldUseContext *usageContext);
BOOL UseVsSeekerInField(ItemFieldUseContext *usageContext);
static BOOL UseAzureFluteInField(ItemFieldUseContext *usageContext);
static BOOL UseVsRecorderInField(ItemFieldUseContext *usageContext);
static BOOL UseGracideaInField(ItemFieldUseContext *usageContext);
void *sub_02068BEC(void *some_param);
void *sub_02068B9C(void *some_param);
static void *sub_02068708(void *some_param);
void *sub_02068A28(void *some_param);
static void *sub_020691CC(void *some_param);
static void *OpenPartyMenuForGracidea(void *fieldSystem);
enum ItemUseCheckResult CanUseBicycle(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseExplorerKit(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseBerry(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUsePokeRadar(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseSprayDuck(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseMulch(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseVsSeeker(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseFishingRod(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseEscapeRope(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseAzureFlute(const ItemUseContext *usageContext);
BOOL MountOrUnmountBicycle(FieldTask *task);
static BOOL PrintRegisteredKeyItemUseMessage(FieldTask *task);
void RegisteredItem_CreateGoToAppTask(ItemFieldUseContext *usageContext, void *param1);
static BOOL RegisteredItem_GoToApp(FieldTask *task);
static BOOL WarpWithEscapeRope(FieldTask *task);
static BOOL sub_020685AC(FieldTask *task);
static void PrintRegisteredKeyItemError(ItemFieldUseContext *usageContext, u32 param1);

// clang-format off
extern const ItemUseFuncDat sItemUseFuncs[];
// clang-format on

u32 ItemUseFunction_Get(u16 funcType, u16 functionIdx);

void ItemUseContext_Init(FieldSystem *fieldSystem, ItemUseContext *ctxOut);

void ItemUseContext_InitForDistortionWorld(FieldSystem *fieldSystem, ItemUseContext *ctxOut);

UnkStruct_0206851C *sub_0206851C(u32 param0, u16 param1, u16 param2, u16 param3, u16 param4);

void sub_02068540(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext, u32 param2);

void sub_02068584(ItemFieldUseContext *usageContext, u32 param1);

BOOL sub_020685AC(FieldTask *task);

void UseHealingItemFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

void UseTownMapFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseTownMapInField(ItemFieldUseContext *usageContext);

void *sub_02068708(void *fieldSystem);

void UseExplorerKitFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseExplorerKitInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseExplorerKit(const ItemUseContext *usageContext);

void UseBicycleFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseBicycleInField(ItemFieldUseContext *usageContext);

BOOL MountOrUnmountBicycle(FieldTask *task);

enum ItemUseCheckResult CanUseBicycle(const ItemUseContext *usageContext);

void UseJournalFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseJournalInField(ItemFieldUseContext *usageContext);

void *sub_02068A28(void *some_param);

void UseTMHMFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

void UseMailFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

enum ItemUseCheckResult CanUseBerry(const ItemUseContext *usageContext);

void UseBerryFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL BerryPatch_IsEmpty(const ItemUseContext *usageContext);

void UsePoffinCaseFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UsePoffinCaseInField(ItemFieldUseContext *usageContext);

void *sub_02068B9C(void *some_param);

void UsePalPadFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UsePalPadInField(ItemFieldUseContext *usageContext);

void *sub_02068BEC(void *some_param);

void UsePokeRadarFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UsePokeRadarInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUsePokeRadar(const ItemUseContext *usageContext);

void UseSprayDuckFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    sub_02068540(usageContext, additionalContext, SCRIPT_ID(BERRY_TREE_INTERACTIONS, 2));
}

BOOL UseSprayDuckInField(ItemFieldUseContext *usageContext)
{
    sub_02068584(usageContext, SCRIPT_ID(BERRY_TREE_INTERACTIONS, 2));
    return FALSE;
}

enum ItemUseCheckResult CanUseSprayDuck(const ItemUseContext *usageContext)
{
    if (usageContext->hasPartner == TRUE) {
        return ITEM_USE_CANNOT_USE_WITH_PARTNER;
    }

    if (usageContext->berryPatchFlags & BERRY_PATCH_FLAG_HAS_BERRY) {
        return ITEM_USE_CAN_USE;
    } else {
        return ITEM_USE_CANNOT_USE_GENERIC;
    }
}

void UseMulchFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    sub_02068540(usageContext, additionalContext, SCRIPT_ID(BERRY_TREE_INTERACTIONS, 3));
}

enum ItemUseCheckResult CanUseMulch(const ItemUseContext *usageContext)
{
    if (usageContext->berryPatchFlags & BERRY_PATCH_FLAG_CAN_MULCH) {
        return ITEM_USE_CAN_USE;
    } else {
        return ITEM_USE_CANNOT_USE_GENERIC;
    }
}

void UseHoneyFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem;
    StartMenu *menu;
    UnkStruct_ov5_021F0468 *v2;
    int v3;

    fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    menu = FieldTask_GetEnv(usageContext->fieldTask);

    FieldSystem_StartFieldMap(fieldSystem);

    v3 = ov5_021F0484();
    v2 = Heap_AllocAtEnd(HEAP_ID_FIELD2, v3);

    memset(v2, 0, v3);

    menu->callback = ov5_021F0488;
    menu->taskData = v2;
    menu->state = START_MENU_STATE_NEW_TASK;

    Bag_TryRemoveItem(SaveData_GetBag(fieldSystem->saveData), usageContext->item, 1, HEAP_ID_FIELD2);
}

void UseVsSeekerFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    sub_02068540(usageContext, additionalContext, SCRIPT_ID(VS_SEEKER, 0));
}

BOOL UseVsSeekerInField(ItemFieldUseContext *usageContext)
{
    sub_02068584(usageContext, SCRIPT_ID(VS_SEEKER, 0));
    return FALSE;
}

enum ItemUseCheckResult CanUseVsSeeker(const ItemUseContext *usageContext)
{
    if (MapHeader_IsOnMainMatrix(usageContext->mapHeaderID)) {
        return ITEM_USE_CAN_USE;
    }

    return ITEM_USE_CANNOT_USE_GENERIC;
}

void UseOldRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);

    FieldSystem_StartFieldMap(fieldSystem);

    menu->callback = FieldTask_Fishing;
    menu->taskData = FishingContext_Init(fieldSystem, HEAP_ID_FIELD2, FISHING_TYPE_OLD_ROD);
    menu->state = START_MENU_STATE_NEW_TASK;
}

BOOL UseOldRodInField(ItemFieldUseContext *usageContext)
{
    void *fishingContext = FishingContext_Init(usageContext->fieldSystem, HEAP_ID_FIELD1, FISHING_TYPE_OLD_ROD);

    FieldSystem_CreateTask(usageContext->fieldSystem, FieldTask_Fishing, fishingContext);
    return FALSE;
}

void UseGoodRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);

    FieldSystem_StartFieldMap(fieldSystem);

    menu->callback = FieldTask_Fishing;
    menu->taskData = FishingContext_Init(fieldSystem, HEAP_ID_FIELD2, FISHING_TYPE_GOOD_ROD);
    menu->state = START_MENU_STATE_NEW_TASK;
}

BOOL UseGoodRodInField(ItemFieldUseContext *usageContext)
{
    void *fishingContext = FishingContext_Init(usageContext->fieldSystem, HEAP_ID_FIELD1, FISHING_TYPE_GOOD_ROD);

    FieldSystem_CreateTask(usageContext->fieldSystem, FieldTask_Fishing, fishingContext);
    return FALSE;
}

void UseSuperRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);

    FieldSystem_StartFieldMap(fieldSystem);

    menu->callback = FieldTask_Fishing;
    menu->taskData = FishingContext_Init(fieldSystem, HEAP_ID_FIELD2, FISHING_TYPE_SUPER_ROD);
    menu->state = START_MENU_STATE_NEW_TASK;
}

BOOL UseSuperRodInField(ItemFieldUseContext *usageContext)
{
    void *fishingContext = FishingContext_Init(usageContext->fieldSystem, HEAP_ID_FIELD1, FISHING_TYPE_SUPER_ROD);

    FieldSystem_CreateTask(usageContext->fieldSystem, FieldTask_Fishing, fishingContext);
    return FALSE;
}

enum ItemUseCheckResult CanUseFishingRod(const ItemUseContext *usageContext);

BOOL UseBagMessageItem(ItemFieldUseContext *usageContext);

BOOL PrintRegisteredKeyItemUseMessage(FieldTask *task);

void UseEvoStoneFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

void UseEscapeRopeFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

enum ItemUseCheckResult CanUseEscapeRope(const ItemUseContext *usageContext);

BOOL WarpWithEscapeRope(FieldTask *task);

void UseAzureFluteFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseAzureFluteInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseAzureFlute(const ItemUseContext *usageContext);

void UseVsRecorderFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseVsRecorderInField(ItemFieldUseContext *usageContext);

void *sub_020691CC(void *some_param);

void UseGracideaFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseGracideaInField(ItemFieldUseContext *usageContext);

void *OpenPartyMenuForGracidea(void *fieldSystem);

BOOL sub_02069238(FieldSystem *fieldSystem);

void PrintRegisteredKeyItemError(ItemFieldUseContext *usageContext, u32 error);

BOOL RegisteredItem_GoToApp(FieldTask *task);

void RegisteredItem_CreateGoToAppTask(ItemFieldUseContext *usageContext, void *param1);

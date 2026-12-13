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
static void UseHealingItemFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseTownMapFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseExplorerKitFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseBicycleFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseJournalFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseTMHMFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseMailFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseBerryFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UsePoffinCaseFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UsePalPadFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UsePokeRadarFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseSprayDuckFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseMulchFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseHoneyFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseVsSeekerFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseOldRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseGoodRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseSuperRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseEvoStoneFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseEscapeRopeFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseAzureFluteFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseVsRecorderFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseGracideaFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static BOOL UseBicycleInField(ItemFieldUseContext *usageContext);
static BOOL UseJournalInField(ItemFieldUseContext *usageContext);
static BOOL UseOldRodInField(ItemFieldUseContext *usageContext);
static BOOL UseGoodRodInField(ItemFieldUseContext *usageContext);
static BOOL UseSuperRodInField(ItemFieldUseContext *usageContext);
static BOOL UseBagMessageItem(ItemFieldUseContext *usageContext);
static BOOL UseTownMapInField(ItemFieldUseContext *usageContext);
static BOOL UsePoffinCaseInField(ItemFieldUseContext *usageContext);
static BOOL UsePalPadInField(ItemFieldUseContext *usageContext);
static BOOL UseExplorerKitInField(ItemFieldUseContext *usageContext);
static BOOL UsePokeRadarInField(ItemFieldUseContext *usageContext);
static BOOL UseSprayDuckInField(ItemFieldUseContext *usageContext);
static BOOL UseVsSeekerInField(ItemFieldUseContext *usageContext);
BOOL UseAzureFluteInField(ItemFieldUseContext *usageContext);
static BOOL UseVsRecorderInField(ItemFieldUseContext *usageContext);
static BOOL UseGracideaInField(ItemFieldUseContext *usageContext);
static void *sub_02068BEC(void *some_param);
static void *sub_02068B9C(void *some_param);
static void *sub_02068708(void *some_param);
static void *sub_02068A28(void *some_param);
static void *sub_020691CC(void *some_param);
static void *OpenPartyMenuForGracidea(void *fieldSystem);
static enum ItemUseCheckResult CanUseBicycle(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseExplorerKit(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseBerry(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUsePokeRadar(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseSprayDuck(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseMulch(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseVsSeeker(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseFishingRod(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseEscapeRope(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseAzureFlute(const ItemUseContext *usageContext);
static BOOL MountOrUnmountBicycle(FieldTask *task);
BOOL PrintRegisteredKeyItemUseMessage(FieldTask *task);
static void RegisteredItem_CreateGoToAppTask(ItemFieldUseContext *usageContext, void *param1);
BOOL RegisteredItem_GoToApp(FieldTask *task);
BOOL WarpWithEscapeRope(FieldTask *task);
static BOOL sub_020685AC(FieldTask *task);
void PrintRegisteredKeyItemError(ItemFieldUseContext *usageContext, u32 param1);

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

void UseSprayDuckFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseSprayDuckInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseSprayDuck(const ItemUseContext *usageContext);

void UseMulchFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

enum ItemUseCheckResult CanUseMulch(const ItemUseContext *usageContext);

void UseHoneyFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

void UseVsSeekerFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseVsSeekerInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseVsSeeker(const ItemUseContext *usageContext);

void UseOldRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseOldRodInField(ItemFieldUseContext *usageContext);

void UseGoodRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseGoodRodInField(ItemFieldUseContext *usageContext);

void UseSuperRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseSuperRodInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseFishingRod(const ItemUseContext *usageContext);

BOOL UseBagMessageItem(ItemFieldUseContext *usageContext);

BOOL PrintRegisteredKeyItemUseMessage(FieldTask *task);

void UseEvoStoneFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);
    PartyMenu *partyMenu = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PartyMenu));

    memset(partyMenu, 0, sizeof(PartyMenu));

    partyMenu->party = SaveData_GetParty(fieldSystem->saveData);
    partyMenu->bag = SaveData_GetBag(fieldSystem->saveData);
    partyMenu->mailbox = SaveData_GetMailbox(fieldSystem->saveData);
    partyMenu->options = SaveData_GetOptions(fieldSystem->saveData);
    partyMenu->broadcast = SaveData_GetTVBroadcast(fieldSystem->saveData);
    partyMenu->fieldMoveContext = &menu->fieldMoveContext;
    partyMenu->type = PARTY_MENU_TYPE_BASIC;
    partyMenu->mode = PARTY_MENU_MODE_USE_EVO_ITEM;
    partyMenu->usedItemID = usageContext->item;
    partyMenu->selectedMonSlot = usageContext->selectedMonSlot;

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    menu->taskData = partyMenu;
    StartMenu_SetCallback(menu, StartMenu_ExitPartyMenu);
}

void UseEscapeRopeFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);

    FieldSystem_StartFieldMap(fieldSystem);

    menu->callback = WarpWithEscapeRope;
    menu->taskData = NULL;
    menu->state = START_MENU_STATE_NEW_TASK;

    Bag_TryRemoveItem(SaveData_GetBag(fieldSystem->saveData), usageContext->item, 1, HEAP_ID_FIELD2);
}

enum ItemUseCheckResult CanUseEscapeRope(const ItemUseContext *usageContext)
{
    if (usageContext->hasPartner == TRUE) {
        return ITEM_USE_CANNOT_USE_WITH_PARTNER;
    }

    if ((MapHeader_IsCave(usageContext->mapHeaderID) == TRUE) && (MapHeader_IsEscapeRopeAllowed(usageContext->mapHeaderID) == TRUE)) {
        return ITEM_USE_CAN_USE;
    }

    return ITEM_USE_CANNOT_USE_GENERIC;
}

BOOL WarpWithEscapeRope(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    FieldWarp *fieldWarp = FieldWarp_InitEscapeRope(fieldSystem, HEAP_ID_FIELD2);

    FieldTask_InitJump(task, FieldWarp_EscapeRopeFadeOut, fieldWarp);
    return FALSE;
}

void UseAzureFluteFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    sub_02068540(usageContext, additionalContext, SCRIPT_ID(COMMON_SCRIPTS, 39));
}

BOOL UseAzureFluteInField(ItemFieldUseContext *usageContext)
{
    sub_02068584(usageContext, SCRIPT_ID(COMMON_SCRIPTS, 39));
    return FALSE;
}

enum ItemUseCheckResult CanUseAzureFlute(const ItemUseContext *usageContext)
{
    VarsFlags *v0 = SaveData_GetVarsFlags(usageContext->fieldSystem->saveData);

    if (SystemFlag_CheckGameCompleted(v0) == FALSE) {
        return ITEM_USE_CANNOT_USE_GENERIC;
    }

    if (SystemVars_CheckDistributionEvent(v0, DISTRIBUTION_EVENT_ARCEUS) == FALSE) {
        return ITEM_USE_CANNOT_USE_GENERIC;
    }

    if (Pokedex_IsNationalDexObtained(SaveData_GetPokedex(usageContext->fieldSystem->saveData)) == FALSE) {
        return ITEM_USE_CANNOT_USE_GENERIC;
    }

    if (!MapHeader_IsAzureFluteAllowed(usageContext->mapHeaderID)) {
        return ITEM_USE_CANNOT_USE_GENERIC;
    }

    return ITEM_USE_CAN_USE;
}

void UseVsRecorderFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseVsRecorderInField(ItemFieldUseContext *usageContext);

void *sub_020691CC(void *some_param);

void UseGracideaFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseGracideaInField(ItemFieldUseContext *usageContext);

void *OpenPartyMenuForGracidea(void *fieldSystem);

BOOL sub_02069238(FieldSystem *fieldSystem)
{
    ItemFieldUseContext *usageContext;
    ItemFieldUseFunc useInField;
    ItemCheckUseFunc checkUse;
    u16 item;
    u16 itemUseFuncIdx;
    BOOL usageResult;

    if (FieldSystem_IsInBattleTowerSalon(fieldSystem) == TRUE) {
        return FALSE;
    }

    if (SystemFlag_CheckInPalPark(SaveData_GetVarsFlags(fieldSystem->saveData)) == TRUE) {
        return FALSE;
    }

    item = (u16)Bag_GetRegisteredItem(SaveData_GetBag(fieldSystem->saveData));
    itemUseFuncIdx = (u16)Item_LoadParam(item, ITEM_PARAM_FIELD_USE_FUNC, HEAP_ID_FIELD2);
    checkUse = (ItemCheckUseFunc)ItemUseFunction_Get(ITEM_FUNC_CHECK_CAN_USE, itemUseFuncIdx);
    useInField = (ItemFieldUseFunc)ItemUseFunction_Get(ITEM_FUNC_USE_IN_FIELD, itemUseFuncIdx);

    if (useInField == NULL) {
        return FALSE;
    }

    usageContext = Heap_Alloc(HEAP_ID_FIELD2, sizeof(ItemFieldUseContext));
    memset(usageContext, 0, sizeof(ItemFieldUseContext));

    usageContext->fieldSystem = fieldSystem;
    usageContext->unk_28 = item;

    ItemUseContext_Init(fieldSystem, &usageContext->unk_04);

    usageResult = 0;

    if (checkUse == NULL) {
        usageResult = useInField(usageContext);
    } else {
        u32 usageCheckResult = checkUse(&usageContext->unk_04);

        if (usageCheckResult == 0) {
            usageResult = useInField(usageContext);
        } else {
            PrintRegisteredKeyItemError(usageContext, usageCheckResult);
        }
    }

    if (usageResult == 0) {
        Heap_Free(usageContext);
    }

    return TRUE;
}

void PrintRegisteredKeyItemError(ItemFieldUseContext *usageContext, u32 error)
{
    UnkStruct_02068EFC *v0 = Heap_Alloc(HEAP_ID_FIELD2, sizeof(UnkStruct_02068EFC));

    v0->unk_16 = 0;
    v0->unk_10 = String_Init(128, HEAP_ID_FIELD2);

    BagContext_FormatErrorMessage(SaveData_GetTrainerInfo(usageContext->fieldSystem->saveData), v0->unk_10, usageContext->unk_28, error, HEAP_ID_FIELD2);
    FieldSystem_CreateTask(usageContext->fieldSystem, PrintRegisteredKeyItemUseMessage, v0);
}

BOOL RegisteredItem_GoToApp(FieldTask *task);

void RegisteredItem_CreateGoToAppTask(ItemFieldUseContext *usageContext, void *param1);

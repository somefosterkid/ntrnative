#include "battle_sub_menus/battle_bag_sprites.h"

#include "battle/battle_system.h"
#include "battle/cursor_renderer.h"
#include "battle/indicator.h"
#include "battle_sub_menus/battle_bag.h"
#include "battle_sub_menus/battle_bag_utils.h"
#include "battle_sub_menus/battle_sub_menu_cursor.h"
#include "battle_sub_menus/battle_sub_menu_sprites_defs.h"

#include "grid_menu_cursor_position.h"
#include "gx_layers.h"
#include "item.h"
#include "narc.h"
#include "palette.h"
#include "sprite_system.h"

#define SPRITE_MANAGER_CHAR_RESOURCE_CAPACITY       8
#define SPRITE_MANAGER_PLTT_RESOURCE_CAPACITY       8
#define SPRITE_MANAGER_CELL_RESOURCE_CAPACITY       3
#define SPRITE_MANAGER_ANIM_RESOURCE_CAPACITY       3
#define SPRITE_MANAGER_MULTI_CELL_RESOURCE_CAPACITY 0
#define SPRITE_MANAGER_MULTI_ANIM_RESOURCE_CAPACITY 0
#define SPRITE_MANAGER_MAX_SPRITES                  12

#define POCKET_SLOT_1_RESOURCE_ID 46263
#define POCKET_SLOT_2_RESOURCE_ID 46264
#define POCKET_SLOT_3_RESOURCE_ID 46265
#define POCKET_SLOT_4_RESOURCE_ID 46266
#define POCKET_SLOT_5_RESOURCE_ID 46267
#define POCKET_SLOT_6_RESOURCE_ID 46268

#define CURSOR_CHAR_RESOURCE_ID 46270
#define CURSOR_PLTT_RESOURCE_ID 46270
#define CURSOR_CELL_RESOURCE_ID 46265
#define CURSOR_ANIM_RESOURCE_ID 46265

#define CATCH_TUTORIAL_CURSOR_CHAR_RESOURCE_ID 46269
#define CATCH_TUTORIAL_CURSOR_PLTT_RESOURCE_ID 46269
#define CATCH_TUTORIAL_CURSOR_CELL_RESOURCE_ID 46264
#define CATCH_TUTORIAL_CURSOR_ANIM_RESOURCE_ID 46264

void InitializeSpriteManager(BattleBag *battleBag);
void LoadSpriteData(BattleBag *battleBag);
void LoadItemIcon(BattleBag *battleBag, u16 item, u32 resourceID);
void LoadItemPaletteData(BattleBag *battleBag, u16 item, u16 slotIndex, u32 resourceID);
void InitializeSprites(BattleBag *battleBag);
void DrawLastUsedItem(BattleBag *battleBag);
void DrawPocketItems(BattleBag *battleBag);
void DrawSelectedItem(BattleBag *battleBag);
void InitializeCursor(BattleBag *battleBag);
void CleanupCursor(BattleBag *battleBag);
void InitializeCatchTutorialCursor(BattleBag *battleBag);
void CleanupCatchTutorialCursor(BattleBag *battleBag);

extern const SpritePosition sLastUsedItemSpritePosition;

extern const SpritePosition sPocketItemSpritePositions[6];

extern const SpritePosition sSelectedItemSpritePosition;

extern const SpriteResourcesAndPriority sPocketItemSpriteResourcesAndPriority[6];

void BattleBagSprites_InitializeSprites(BattleBag *battleBag);

void InitializeSpriteManager(BattleBag *battleBag);

void LoadSpriteData(BattleBag *battleBag);

void LoadItemIcon(BattleBag *battleBag, u16 item, u32 resourceID);

void LoadItemPaletteData(BattleBag *battleBag, u16 item, u16 slotIndex, u32 resourceID);

ManagedSprite *CreateSprite(BattleBag *battleBag, u32 spriteIndex);

void InitializeSprites(BattleBag *battleBag);

void BattleBagSprites_CleanupSprites(BattleBag *battleBag);

void DrawSprite(ManagedSprite *sprite, const int x, const int y);

void BattleBagSprites_SetupScreen(BattleBag *battleBag, enum BattleBagScreen screen);

void DrawLastUsedItem(BattleBag *battleBag);

void DrawPocketItems(BattleBag *battleBag);

void DrawSelectedItem(BattleBag *battleBag);

void InitializeCursor(BattleBag *battleBag);

void CleanupCursor(BattleBag *battleBag)
{
    CursorRenderer_Delete(GetBattleSubMenuCursorSprites(battleBag->cursor));
    CursorRenderer_UnloadResources(battleBag->spriteManager, CURSOR_CHAR_RESOURCE_ID, CURSOR_PLTT_RESOURCE_ID, CURSOR_CELL_RESOURCE_ID, CURSOR_ANIM_RESOURCE_ID);
}

extern const GridMenuCursorPosition menuScreenCursorPositions[];

extern const GridMenuCursorPosition pocketMenuScreenCursorPositions[];

extern const GridMenuCursorPosition useItemScreenCursorPositions[];

extern const GridMenuCursorPosition *const screenCursorPositions[];

void BattleBagSprites_SetupCursor(BattleBag *battleBag, enum BattleBagScreen screen)
{
    SetBattleSubMenuCursorPositions(battleBag->cursor, screenCursorPositions[screen]);

    switch (screen) {
    case BATTLE_BAG_SCREEN_MENU:
        SetBattleSubMenuCursorCurrentPosition(battleBag->cursor, battleBag->currentBattlePocket);
        break;
    case BATTLE_BAG_SCREEN_POCKET_MENU:
        SetBattleSubMenuCursorCurrentPosition(battleBag->cursor, battleBag->context->pocketCurrentPagePositions[battleBag->currentBattlePocket]);
        break;
    case BATTLE_BAG_SCREEN_USE_ITEM:
        break;
    }
}

void BattleBagSprites_DisableCursor(BattleBag *battleBag)
{
    SetBattleSubMenuCursorVisibility(battleBag->cursor, FALSE);
    ResetBattleSubMenuCursorCurrentPosition(battleBag->cursor);
    CursorRenderer_HideAllSprites(GetBattleSubMenuCursorSprites(battleBag->cursor));
}

void InitializeCatchTutorialCursor(BattleBag *battleBag);

void CleanupCatchTutorialCursor(BattleBag *battleBag);

extern const SpritePosition catchTutorialCursorPositions[3];

void BattleBagSprites_SetupCatchTutorialCursor(BattleBag *battleBag, enum BattleBagScreen screen);

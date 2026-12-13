#include "battle_sub_menus/battle_party_sprites.h"

#include "generated/move_classes.h"
#include "generated/pokemon_types.h"

#include "applications/party_menu/main.h"
#include "applications/pokemon_summary_screen/main.h"
#include "battle/battle_system.h"
#include "battle/cursor_renderer.h"
#include "battle_sub_menus/battle_party.h"
#include "battle_sub_menus/battle_sub_menu_cursor.h"
#include "battle_sub_menus/battle_sub_menu_sprites_defs.h"

#include "grid_menu_cursor_position.h"
#include "gx_layers.h"
#include "item.h"
#include "move_table.h"
#include "narc.h"
#include "palette.h"
#include "party.h"
#include "pokemon_icon.h"
#include "sprite_system.h"
#include "type_icon.h"
#include "unk_0208C098.h"

#define SPRITE_MANAGER_CHAR_RESOURCE_CAPACITY       18
#define SPRITE_MANAGER_PLTT_RESOURCE_CAPACITY       6
#define SPRITE_MANAGER_CELL_RESOURCE_CAPACITY       6
#define SPRITE_MANAGER_ANIM_RESOURCE_CAPACITY       6
#define SPRITE_MANAGER_MULTI_CELL_RESOURCE_CAPACITY 0
#define SPRITE_MANAGER_MULTI_ANIM_RESOURCE_CAPACITY 0
#define SPRITE_MANAGER_MAX_SPRITES                  43

#define HELD_ITEMS_CHAR_RESOURCE_ID 45078
#define HELD_ITEMS_PLTT_RESOURCE_ID 45066
#define HELD_ITEMS_CELL_RESOURCE_ID 45066
#define HELD_ITEMS_ANIM_RESOURCE_ID 45066

#define PARTY_POKEMON_CHAR_RESOURCE_ID_OFFSET 45063
#define PARTY_POKEMON_PLTT_RESOURCE_ID        45063
#define PARTY_POKEMON_CELL_RESOURCE_ID        45063
#define PARTY_POKEMON_ANIM_RESOURCE_ID        45063

#define SUMMARY_STATUSES_CHAR_RESOURCE_ID 45069
#define SUMMARY_STATUSES_PLTT_RESOURCE_ID 45064
#define SUMMARY_STATUSES_CELL_RESOURCE_ID 45064
#define SUMMARY_STATUSES_ANIM_RESOURCE_ID 45064

#define POKEMON_TYPES_CHAR_RESOURCE_ID_OFFSET 45070
#define POKEMON_TYPES_PLTT_RESOURCE_ID        45065
#define POKEMON_TYPES_CELL_RESOURCE_ID        45065
#define POKEMON_TYPES_ANIM_RESOURCE_ID        45065

#define MOVE_TYPES_CHAR_RESOURCE_ID_OFFSET 45072
#define MOVE_TYPES_PLTT_RESOURCE_ID        45065
#define MOVE_TYPES_CELL_RESOURCE_ID        45065
#define MOVE_TYPES_ANIM_RESOURCE_ID        45065

#define MOVE_CLASSES_CHAR_RESOURCE_ID 45077
#define MOVE_CLASSES_PLTT_RESOURCE_ID 45065
#define MOVE_CLASSES_CELL_RESOURCE_ID 45065
#define MOVE_CLASSES_ANIM_RESOURCE_ID 45065

#define CONTEST_STATS_CHAR_RESOURCE_ID 45079
#define CONTEST_STATS_PLTT_RESOURCE_ID 45067
#define CONTEST_STATS_CELL_RESOURCE_ID 45067
#define CONTEST_STATS_ANIM_RESOURCE_ID 45067

#define HELD_MAIL_CHAR_RESOURCE_ID 45078
#define HELD_MAIL_PLTT_RESOURCE_ID 45066
#define HELD_MAIL_CELL_RESOURCE_ID 45066
#define HELD_MAIL_ANIM_RESOURCE_ID 45066

#define CURSOR_CHAR_RESOURCE_ID 45080
#define CURSOR_PLTT_RESOURCE_ID 45068
#define CURSOR_CELL_RESOURCE_ID 45068
#define CURSOR_ANIM_RESOURCE_ID 45068

#define LEARN_MOVE_SCREEN_CURSOR_ENABLED_POSITIONS_MASK                    (1 << BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_1 | 1 << BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_2 | 1 << BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_3 | 1 << BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_4 | 1 << BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_TO_LEARN | 1 << BATTLE_LEARN_MOVE_SCREEN_BUTTON_CANCEL)
#define LEARN_MOVE_SCREEN_WITH_CONTEST_STATS_CURSOR_ENABLED_POSITIONS_MASK (LEARN_MOVE_SCREEN_CURSOR_ENABLED_POSITIONS_MASK | 1 << BATTLE_LEARN_MOVE_SCREEN_BUTTON_CONTEST_STATS)

#define CONFIRM_LEARN_MOVE_SCREEN_CURSOR_ENABLED_POSITIONS_MASK                    (1 << BATTLE_CONFIRM_LEARN_MOVE_SCREEN_BUTTON_CONFIRM | 1 << BATTLE_CONFIRM_LEARN_MOVE_SCREEN_BUTTON_CANCEL)
#define CONFIRM_LEARN_MOVE_SCREEN_WITH_CONTEST_STATS_CURSOR_ENABLED_POSITIONS_MASK (CONFIRM_LEARN_MOVE_SCREEN_CURSOR_ENABLED_POSITIONS_MASK | 1 << BATTLE_CONFIRM_LEARN_MOVE_SCREEN_BUTTON_CONTEST_STATS)

#define HELD_ITEM_SPRITE_X_OFFSET 8
#define HELD_ITEM_SPRITE_Y_OFFSET 8

#define HELD_MAIL_SPRITE_X_OFFSET 16
#define HELD_MAIL_SPRITE_Y_OFFSET 8

#define SUMMARY_SCREEN_HELD_ITEM_SPRITE_X 20
#define SUMMARY_SCREEN_HELD_ITEM_SPRITE_Y 132

void InitializeSpriteManager(BattleParty *battleParty);
void LoadPartyPokemonSpriteData(BattleParty *battleParty);
void LoadSummaryStatusesSpriteData(BattleParty *battleParty);
void LoadContestStatsSpriteData(BattleParty *battleParty);
void LoadTypesAndMovesSpriteData(BattleParty *battleParty);
void LoadHeldMailSpriteData(BattleParty *battleParty);
void InitializeSprites(BattleParty *battleParty);
void InitializePartyPokemonSprites(BattleParty *battleParty);
void DrawPokemonPartyScreenSprites(BattleParty *battleParty);
void DrawSelectPokemonScreenSprites(BattleParty *battleParty);
void DrawPokemonSummaryScreenSprites(BattleParty *battleParty);
void DrawPokemonMovesScreenSprites(BattleParty *battleParty);
void DrawMoveSummaryScreenSprites(BattleParty *battleParty);
void DrawLearnMoveScreenSprites(BattleParty *battleParty);
void DrawConfirmLearnMoveScreenSprites(BattleParty *battleParty);
void DrawRestoreMovePPScreenSprites(BattleParty *battleParty);
void DrawConfirmLearnMoveContestStatsScreenSprites(BattleParty *battleParty);
void DrawLearnMoveContestStatsScreenSprites(BattleParty *battleParty);
void DrawStandardMovesSprites(BattleParty *battleParty);
void DrawContestStatMovesSprites(BattleParty *battleParty);
void DrawContestStatSprites(BattleParty *battleParty);
void InitializeCursor(BattleParty *battleParty);
void CleanupCursor(BattleParty *battleParty);

extern const SpriteResourcesAndPriority sBattlePartySpriteResourcesAndPriority[39];

extern const SpritePosition sPokemonPartyScreenPokemonSpritePositions[6];

extern const SpritePosition sPokemonPartyScreenStatusEffectSpritePositions[6];

extern const SpritePosition sSelectPokemonScreenPokemonSpritePosition;

extern const SpritePosition sPokemonSummaryScreenPokemonSpritePosition;

extern const SpritePosition sPokemonSummaryScreenStatusEffectSpritePosition;

extern const SpritePosition sPokemonSummaryScreenPokemonTypeSpritePositions[2];

extern const SpritePosition sPokemonMovesScreenMoveTypeSpritePositions[4];

extern const SpritePosition sPokemonMovesScreenPokemonSpritePosition;

extern const SpritePosition sPokemonMovesScreenStatusEffectSpritePosition;

extern const SpritePosition sPokemonMovesScreenPokemonTypeSpritePositions[2];

extern const SpritePosition sMoveSummaryScreenPokemonSpritePosition;

extern const SpritePosition sMoveSummaryScreenStatusEffectSpritePosition;

extern const SpritePosition sMoveSummaryScreenPokemonTypeSpritePositions[2];

extern const SpritePosition sMoveSummaryScreenMoveTypeSpritePosition;

extern const SpritePosition sMoveSummaryScreenMoveClassSpritePosition;

extern const SpritePosition sLearnMoveScreenPokemonSpritePosition;

extern const SpritePosition sLearnMoveScreenPokemonTypeSpritePositions[2];

extern const SpritePosition sLearnMoveScreenMoveTypeSpritePositions[5];

extern const SpritePosition sConfirmLearnMoveScreenPokemonSpritePosition;

extern const SpritePosition sConfirmLearnMoveScreenPokemonTypeSpritePositions[2];

extern const SpritePosition sConfirmLearnMoveScreenMoveTypeSpritePosition;

extern const SpritePosition sConfirmLearnMoveScreenMoveClassSpritePosition;

extern const SpritePosition sConfirmLearnMoveContestStatsScreenMoveTypeSpritePosition;

void BattlePartySprites_InitializeSprites(BattleParty *battleParty);

void InitializeSpriteManager(BattleParty *battleParty);

void LoadPartyPokemonSpriteData(BattleParty *battleParty);

void LoadSummaryStatusesSpriteData(BattleParty *battleParty);

void LoadTypesAndMovesSpriteData(BattleParty *battleParty);

void LoadHeldMailSpriteData(BattleParty *battleParty);

void LoadContestStatsSpriteData(BattleParty *battleParty);

ManagedSprite *CreateSprite(BattleParty *battleParty, u32 spriteIndex);

void InitializeSprites(BattleParty *battleParty)
{
    for (u32 i = 0; i < NUM_BATTLE_PARTY_SPRITES; i++) {
        battleParty->sprites[i] = CreateSprite(battleParty, i);
    }

    InitializePartyPokemonSprites(battleParty);
}

void BattlePartySprites_CleanupSprites(BattleParty *battleParty)
{
    SpriteSystem *spriteSystem = BattleSystem_GetSpriteSystem(battleParty->context->battleSys);

    for (u32 i = 0; i < NUM_BATTLE_PARTY_SPRITES; i++) {
        Sprite_DeleteAndFreeResources(battleParty->sprites[i]);
    }

    CleanupCursor(battleParty);
    SpriteSystem_FreeResourcesAndManager(spriteSystem, battleParty->spriteManager);
}

void DrawSprite(ManagedSprite *sprite, const int x, const int y)
{
    ManagedSprite_SetDrawFlag(sprite, TRUE);
    ManagedSprite_SetPositionXY(sprite, x, y);
}

void InitializePartyPokemonSprites(BattleParty *battleParty)
{
    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (battleParty->partyPokemon[i].species == SPECIES_NONE) {
            continue;
        }

        ManagedSprite_SetExplicitPalette(battleParty->sprites[PARTY_POKEMON_SPRITES_OFFSET + i], PokeIconPaletteIndex(battleParty->partyPokemon[i].species, battleParty->partyPokemon[i].form, battleParty->partyPokemon[i].isEgg));
    }
}

void InitializeTypeIcon(BattleParty *battleParty, ManagedSprite *sprite, u32 resourceID, u8 type)
{
    SpriteSystem *spriteSystem = BattleSystem_GetSpriteSystem(battleParty->context->battleSys);

    SpriteSystem_ReplaceCharResObj(spriteSystem, battleParty->spriteManager, TypeIcon_GetNARC(), TypeIcon_GetChar(type), TRUE, resourceID);
    ManagedSprite_SetExplicitPalette(sprite, TypeIcon_GetPltt(type) + 4);
}

void InitializeMoveClassIcon(BattleParty *battleParty, ManagedSprite *sprite, enum MoveClass moveClass)
{
    SpriteSystem *spriteSystem = BattleSystem_GetSpriteSystem(battleParty->context->battleSys);

    SpriteSystem_ReplaceCharResObj(spriteSystem, battleParty->spriteManager, CategoryIcon_GetNARC(), CategoryIcon_GetChar(moveClass), TRUE, MOVE_CLASSES_CHAR_RESOURCE_ID);
    ManagedSprite_SetExplicitPalette(sprite, CategoryIcon_GetPltt(moveClass) + 4);
}

void DrawSummaryStatusIcon(enum SummaryStatus summaryStatus, ManagedSprite *sprite, const int x, const int y)
{
    if (summaryStatus == SUMMARY_CONDITION_NONE) {
        return;
    }

    ManagedSprite_SetAnim(sprite, summaryStatus);
    DrawSprite(sprite, x, y);
}

void DrawSelectedPokemonTypeIcons(BattleParty *battleParty, BattlePartyPokemon *pokemon, const SpritePosition *coordinates)
{
    InitializeTypeIcon(battleParty, battleParty->sprites[SELECTED_POKEMON_TYPE_1_SPRITE_INDEX], POKEMON_TYPES_CHAR_RESOURCE_ID_OFFSET, pokemon->type_1);
    DrawSprite(battleParty->sprites[SELECTED_POKEMON_TYPE_1_SPRITE_INDEX], coordinates[0].x, coordinates[0].y);

    if (pokemon->type_1 != pokemon->type_2) {
        InitializeTypeIcon(battleParty, battleParty->sprites[SELECTED_POKEMON_TYPE_2_SPRITE_INDEX], POKEMON_TYPES_CHAR_RESOURCE_ID_OFFSET + 1, pokemon->type_2);
        DrawSprite(battleParty->sprites[SELECTED_POKEMON_TYPE_2_SPRITE_INDEX], coordinates[1].x, coordinates[1].y);
    }
}

void DrawHeldItem(u16 item, ManagedSprite *sprite, const int x, const int y)
{
    if (item == ITEM_NONE) {
        return;
    }

    if (Item_IsMail(item) == TRUE) {
        ManagedSprite_SetAnim(sprite, 1);
    } else {
        ManagedSprite_SetAnim(sprite, 0);
    }

    DrawSprite(sprite, x, y);
}

void DrawHeldMail(u8 mail, ManagedSprite *sprite, const int x, const int y)
{
    if (mail == ITEM_NONE) {
        return;
    }

    ManagedSprite_SetAnim(sprite, 2);
    DrawSprite(sprite, x, y);
}

void BattlePartySprites_SetupScreen(BattleParty *battleParty, enum BattlePartyScreen screen)
{
    for (u32 i = 0; i < NUM_BATTLE_PARTY_SPRITES; i++) {
        ManagedSprite_SetDrawFlag(battleParty->sprites[i], FALSE);
    }

    switch (screen) {
    case BATTLE_PARTY_SCREEN_POKEMON_PARTY:
        DrawPokemonPartyScreenSprites(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_SELECT_POKEMON:
        DrawSelectPokemonScreenSprites(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_POKEMON_SUMMARY:
        DrawPokemonSummaryScreenSprites(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_POKEMON_MOVES:
        DrawPokemonMovesScreenSprites(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_MOVE_SUMMARY:
        DrawMoveSummaryScreenSprites(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_RESTORE_MOVE_PP:
        DrawRestoreMovePPScreenSprites(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_LEARN_MOVE:
        DrawLearnMoveScreenSprites(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE:
        DrawConfirmLearnMoveScreenSprites(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_LEARN_MOVE_CONTEST_STATS:
        DrawLearnMoveContestStatsScreenSprites(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE_CONTEST_STATS:
        DrawConfirmLearnMoveContestStatsScreenSprites(battleParty);
        break;
    }
}

void DrawPokemonPartyScreenSprites(BattleParty *battleParty)
{
    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (battleParty->partyPokemon[i].species == SPECIES_NONE) {
            continue;
        }

        DrawSprite(battleParty->sprites[PARTY_POKEMON_SPRITES_OFFSET + i], sPokemonPartyScreenPokemonSpritePositions[i].x, sPokemonPartyScreenPokemonSpritePositions[i].y);
        DrawSummaryStatusIcon(battleParty->partyPokemon[i].summaryStatus, battleParty->sprites[PARTY_POKEMON_SUMMARY_STATUSES_SPRITES_OFFSET + i], sPokemonPartyScreenStatusEffectSpritePositions[i].x, sPokemonPartyScreenStatusEffectSpritePositions[i].y);
        DrawHeldItem(battleParty->partyPokemon[i].heldItem, battleParty->sprites[PARTY_POKEMON_HELD_ITEMS_SPRITES_OFFSET + i], sPokemonPartyScreenPokemonSpritePositions[i].x + HELD_ITEM_SPRITE_X_OFFSET, sPokemonPartyScreenPokemonSpritePositions[i].y + HELD_ITEM_SPRITE_Y_OFFSET);
        DrawHeldMail(battleParty->partyPokemon[i].mail, battleParty->sprites[PARTY_POKEMON_HELD_MAIL_SPRITES_OFFSET + i], sPokemonPartyScreenPokemonSpritePositions[i].x + HELD_MAIL_SPRITE_X_OFFSET, sPokemonPartyScreenPokemonSpritePositions[i].y + HELD_MAIL_SPRITE_Y_OFFSET);
    }
}

void DrawSelectPokemonScreenSprites(BattleParty *battleParty);

void DrawPokemonSummaryScreenSprites(BattleParty *battleParty);

void DrawPokemonMovesScreenSprites(BattleParty *battleParty);

void DrawMoveSummaryScreenSprites(BattleParty *battleParty);

void DrawLearnMoveScreenSprites(BattleParty *battleParty);

void DrawConfirmLearnMoveScreenSprites(BattleParty *battleParty);

void DrawRestoreMovePPScreenSprites(BattleParty *battleParty);

void DrawConfirmLearnMoveContestStatsScreenSprites(BattleParty *battleParty);

void DrawLearnMoveContestStatsScreenSprites(BattleParty *battleParty);

void DrawStandardMovesSprites(BattleParty *battleParty);

void DrawContestStatMovesSprites(BattleParty *battleParty);

void BattlePartySprites_DrawMovesSprites(BattleParty *battleParty);

void SetPartyPokemonSpriteAnimation(ManagedSprite *sprite, u8 animationID);

u8 GetPartyPokemonSpriteAnimation(BattlePartyPokemon *battleParty);

void BattlePartySprites_TickPartyPokemonSpriteAnimations(BattleParty *battleParty);

s16 CalculateContestStatSpriteCoord(u32 statValue, s16 endCoord, s16 startCoord);

void DrawContestStatSprites(BattleParty *battleParty);

void InitializeCursor(BattleParty *battleParty);

void CleanupCursor(BattleParty *battleParty);

extern const GridMenuCursorPosition sPokemonPartyScreenCursorPositions[];

extern const GridMenuCursorPosition sSelectPokemonScreenCursorPositions[];

extern const GridMenuCursorPosition sPokemonSummaryScreenCursorPositions[];

extern const GridMenuCursorPosition sPokemonMovesScreenCursorPositions[];

extern const GridMenuCursorPosition sMoveSummaryScreenCursorPositions[];

extern const GridMenuCursorPosition sLearnMoveScreenCursorPositions[];

extern const GridMenuCursorPosition sConfirmLearnMoveScreenCursorPositions[];

extern const GridMenuCursorPosition sRestoreMovePPScreenCursorPositions[];

extern const GridMenuCursorPosition *const sScreenCursorPositions[];

void SetupLearnMoveScreenCursor(BattleParty *battleParty);

void SetupConfirmLearnMoveScreenCursor(BattleParty *battleParty);

void BattlePartySprites_SetupCursor(BattleParty *battleParty, enum BattlePartyScreen screen);

void BattlePartySprites_DisableCursor(BattleParty *battleParty);

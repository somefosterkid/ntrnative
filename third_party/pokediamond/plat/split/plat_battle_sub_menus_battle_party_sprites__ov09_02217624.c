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

static void InitializeSpriteManager(BattleParty *battleParty);
static void LoadPartyPokemonSpriteData(BattleParty *battleParty);
static void LoadSummaryStatusesSpriteData(BattleParty *battleParty);
static void LoadContestStatsSpriteData(BattleParty *battleParty);
static void LoadTypesAndMovesSpriteData(BattleParty *battleParty);
static void LoadHeldMailSpriteData(BattleParty *battleParty);
static void InitializeSprites(BattleParty *battleParty);
static void InitializePartyPokemonSprites(BattleParty *battleParty);
static void DrawPokemonPartyScreenSprites(BattleParty *battleParty);
static void DrawSelectPokemonScreenSprites(BattleParty *battleParty);
static void DrawPokemonSummaryScreenSprites(BattleParty *battleParty);
static void DrawPokemonMovesScreenSprites(BattleParty *battleParty);
static void DrawMoveSummaryScreenSprites(BattleParty *battleParty);
static void DrawLearnMoveScreenSprites(BattleParty *battleParty);
static void DrawConfirmLearnMoveScreenSprites(BattleParty *battleParty);
static void DrawRestoreMovePPScreenSprites(BattleParty *battleParty);
static void DrawConfirmLearnMoveContestStatsScreenSprites(BattleParty *battleParty);
static void DrawLearnMoveContestStatsScreenSprites(BattleParty *battleParty);
static void DrawStandardMovesSprites(BattleParty *battleParty);
static void DrawContestStatMovesSprites(BattleParty *battleParty);
void DrawContestStatSprites(BattleParty *battleParty);
void InitializeCursor(BattleParty *battleParty);
static void CleanupCursor(BattleParty *battleParty);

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

void InitializeSprites(BattleParty *battleParty);

void BattlePartySprites_CleanupSprites(BattleParty *battleParty);

void DrawSprite(ManagedSprite *sprite, const int x, const int y);

void InitializePartyPokemonSprites(BattleParty *battleParty);

void InitializeTypeIcon(BattleParty *battleParty, ManagedSprite *sprite, u32 resourceID, u8 type);

void InitializeMoveClassIcon(BattleParty *battleParty, ManagedSprite *sprite, enum MoveClass moveClass);

void DrawSummaryStatusIcon(enum SummaryStatus summaryStatus, ManagedSprite *sprite, const int x, const int y);

void DrawSelectedPokemonTypeIcons(BattleParty *battleParty, BattlePartyPokemon *pokemon, const SpritePosition *coordinates);

void DrawHeldItem(u16 item, ManagedSprite *sprite, const int x, const int y);

void DrawHeldMail(u8 mail, ManagedSprite *sprite, const int x, const int y);

void BattlePartySprites_SetupScreen(BattleParty *battleParty, enum BattlePartyScreen screen);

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

void BattlePartySprites_DrawMovesSprites(BattleParty *battleParty);

void SetPartyPokemonSpriteAnimation(ManagedSprite *sprite, u8 animationID);

u8 GetPartyPokemonSpriteAnimation(BattlePartyPokemon *battleParty);

void BattlePartySprites_TickPartyPokemonSpriteAnimations(BattleParty *battleParty);

s16 CalculateContestStatSpriteCoord(u32 statValue, s16 endCoord, s16 startCoord);

void DrawContestStatSprites(BattleParty *battleParty)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[battleParty->context->selectedPartyIndex];

    SetPartyPokemonSpriteAnimation(battleParty->sprites[COOL_STAT_SPRITE_INDEX], 0);
    SetPartyPokemonSpriteAnimation(battleParty->sprites[BEAUTY_STAT_SPRITE_INDEX], 1);
    SetPartyPokemonSpriteAnimation(battleParty->sprites[CUTE_STAT_SPRITE_INDEX], 3);
    SetPartyPokemonSpriteAnimation(battleParty->sprites[SMART_STAT_SPRITE_INDEX], 4);
    SetPartyPokemonSpriteAnimation(battleParty->sprites[TOUGH_STAT_SPRITE_INDEX], 2);

    DrawSprite(battleParty->sprites[COOL_STAT_SPRITE_INDEX], CalculateContestStatSpriteCoord(pokemon->cool, 144, 144), CalculateContestStatSpriteCoord(pokemon->cool, 2, 24));
    DrawSprite(battleParty->sprites[BEAUTY_STAT_SPRITE_INDEX], CalculateContestStatSpriteCoord(pokemon->beauty, 167, 144), CalculateContestStatSpriteCoord(pokemon->beauty, 18, 24));
    DrawSprite(battleParty->sprites[CUTE_STAT_SPRITE_INDEX], CalculateContestStatSpriteCoord(pokemon->cute, 159, 144), CalculateContestStatSpriteCoord(pokemon->cute, 47, 24));
    DrawSprite(battleParty->sprites[SMART_STAT_SPRITE_INDEX], CalculateContestStatSpriteCoord(pokemon->smart, 128, 143), CalculateContestStatSpriteCoord(pokemon->smart, 47, 24));
    DrawSprite(battleParty->sprites[TOUGH_STAT_SPRITE_INDEX], CalculateContestStatSpriteCoord(pokemon->tough, 120, 143), CalculateContestStatSpriteCoord(pokemon->tough, 18, 24));
}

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

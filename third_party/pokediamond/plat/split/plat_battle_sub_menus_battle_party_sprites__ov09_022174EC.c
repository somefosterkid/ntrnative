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

void BattlePartySprites_DrawMovesSprites(BattleParty *battleParty)
{
    if (battleParty->displayingContestStats == FALSE) {
        DrawStandardMovesSprites(battleParty);
    } else {
        DrawContestStatMovesSprites(battleParty);
    }
}

void SetPartyPokemonSpriteAnimation(ManagedSprite *sprite, u8 animationID)
{
    if (ManagedSprite_GetActiveAnim(sprite) == animationID) {
        return;
    }

    ManagedSprite_SetAnimationFrame(sprite, 0);
    ManagedSprite_SetAnim(sprite, animationID);
}

u8 GetPartyPokemonSpriteAnimation(BattlePartyPokemon *battleParty)
{
    if (battleParty->curHP == 0) {
        return 0;
    }

    if ((battleParty->summaryStatus != SUMMARY_CONDITION_NONE) && (battleParty->summaryStatus != SUMMARY_CONDITION_FAINTED)) {
        return 5;
    }

    switch (HealthBar_Color(battleParty->curHP, battleParty->maxHP, HEALTH_BAR_MAX_PIXELS)) {
    case BARCOLOR_MAX:
        return 1;
    case BARCOLOR_GREEN:
        return 2;
    case BARCOLOR_YELLOW:
        return 3;
    case BARCOLOR_RED:
        return 4;
    }

    return 0;
}

void BattlePartySprites_TickPartyPokemonSpriteAnimations(BattleParty *battleParty)
{
    for (u16 i = 0; i < Party_GetCurrentCount(battleParty->context->party); i++) {
        if (battleParty->partyPokemon[i].species == SPECIES_NONE) {
            continue;
        }

        u16 animationID = GetPartyPokemonSpriteAnimation(&battleParty->partyPokemon[i]);

        SetPartyPokemonSpriteAnimation(battleParty->sprites[PARTY_POKEMON_SPRITES_OFFSET + i], animationID);
        ManagedSprite_TickNFrames(battleParty->sprites[PARTY_POKEMON_SPRITES_OFFSET + i], FX32_ONE);
    }
}

s16 CalculateContestStatSpriteCoord(u32 statValue, s16 endCoord, s16 startCoord)
{
    u32 finalCoord;

    statValue += 44;

    if (startCoord > endCoord) {
        finalCoord = ((startCoord - endCoord) * statValue) << 16;
        finalCoord = (finalCoord / 300) >> 16;

        return startCoord + (s16)finalCoord * -1;
    }

    finalCoord = ((endCoord - startCoord) * statValue) << 16;
    finalCoord = (finalCoord / 300) >> 16;

    return startCoord + (s16)finalCoord;
}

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

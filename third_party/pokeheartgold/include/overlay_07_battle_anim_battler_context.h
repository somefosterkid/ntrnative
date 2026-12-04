#ifndef POKEHEARTGOLD_OVERLAY_07_BATTLE_ANIM_BATTLER_CONTEXT_H
#define POKEHEARTGOLD_OVERLAY_07_BATTLE_ANIM_BATTLER_CONTEXT_H

#include "global.h"

struct BgConfig;
struct PaletteData;
struct Pokepic;
struct PokemonSpriteData;
struct SOUND_CHATOT;
struct SpriteSystem;

typedef struct BattleBackgroundReference {
    int narcID;
    int tilesNarcMemberIdx;
    int paletteNarcMemberIdx;
    int tilemapNarcMemberIdx;
    int paletteDestStart;
    int paletteSrcSize;
} BattleBackgroundReference;

// What the battle hands ov07_0221C01C to start a move animation (copied into BattleAnimContext).
typedef struct BattleAnimBattlerContext {
    struct SpriteSystem *spriteSystem;
    struct BgConfig *bgConfig;
    struct PaletteData *paletteData;
    struct PokemonSpriteData *pokemonSpriteData[4];
    u8 battlerTypes[4];
    struct Pokepic *pokemonSprites[4];
    u32 battleType;
    u16 battlerSpecies[4];
    u8 battlerGenders[4];
    u8 battlerShinyFlags[4];
    u8 battlerForms[4];
    u32 battlerPersonalities[4];
    u32 battlerMoveEffects[4];
    int moveArcID;
    BattleBackgroundReference battleBgRef;
    struct SOUND_CHATOT *chatotCry;
    u8 *bgTiles;
    u16 *bgPaletteBuffer;
} BattleAnimBattlerContext;

#endif // POKEHEARTGOLD_OVERLAY_07_BATTLE_ANIM_BATTLER_CONTEXT_H

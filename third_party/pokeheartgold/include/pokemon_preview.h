#ifndef POKEHEARTGOLD_POKEMON_PREVIEW_H
#define POKEHEARTGOLD_POKEMON_PREVIEW_H

#include "constants/heap.h"

#include "field/field_sprite_manager.h"

#include "bg_window.h"
#include "sprite.h"

enum PokemonPreviewState {
    PREVIEW_STATE_WAIT = 0,
    PREVIEW_STATE_REMOVE,
    PREVIEW_STATE_SET_ANIM,
    PREVIEW_STATE_WAIT_ANIM,
};

typedef struct PokemonPreview {
    FieldSpriteManager spriteManager;
    ManagedSprite *managedSprite;
    BgConfig *bgConfig;
    u8 bgLayer;
    u8 x;
    u8 y;
    u8 state;
} PokemonPreview;

#endif // POKEHEARTGOLD_POKEMON_PREVIEW_H

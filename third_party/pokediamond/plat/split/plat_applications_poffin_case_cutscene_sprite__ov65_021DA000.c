#include "applications/poffin_case/cutscene_sprite.h"

#include <nitro.h>

#include "camera.h"
#include "gx_layers.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "unk_0202419C.h"

void SetupCamera(PoffinCutsceneMonSprite *monSprite, enum HeapID heapID);
void SetupSprite(PoffinCutsceneMonSprite *monSprite, PoffinCutscenePokemon *mon, enum HeapID heapID);

void PoffinCutsceneMonSprite_Init(PoffinCutsceneMonSprite *monSprite, PoffinCutscenePokemon *mon, enum HeapID heapID);

void PoffinCutsceneMonSprite_Update(PoffinCutsceneMonSprite *monSprite);

void PoffinCutsceneMonSprite_Free(PoffinCutsceneMonSprite *monSprite);

void SetupCamera(PoffinCutsceneMonSprite *monSprite, enum HeapID heapID);

void SetupSprite(PoffinCutsceneMonSprite *monSprite, PoffinCutscenePokemon *mon, enum HeapID heapID)
{
    PokemonSpriteTemplate spriteTemplate;

    monSprite->spriteMan = PokemonSpriteManager_New(heapID);

    Pokemon_BuildSpriteTemplate(&spriteTemplate, mon->baseMon, 2);

    PokemonSprite *sprite = PokemonSpriteManager_CreateSprite(monSprite->spriteMan, &spriteTemplate, 128, 96, 0, 0, NULL, NULL);
    PokemonSprite_SetAttribute(sprite, MON_SPRITE_FLIP_H, mon->flipSprite);

    monSprite->sprite = sprite;
}

#include "applications/poffin_case/cutscene_sprite.h"

#include <nitro.h>

#include "camera.h"
#include "gx_layers.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "unk_0202419C.h"

void SetupCamera(PoffinCutsceneMonSprite *monSprite, enum HeapID heapID);
static void SetupSprite(PoffinCutsceneMonSprite *monSprite, PoffinCutscenePokemon *mon, enum HeapID heapID);

void PoffinCutsceneMonSprite_Init(PoffinCutsceneMonSprite *monSprite, PoffinCutscenePokemon *mon, enum HeapID heapID);

void PoffinCutsceneMonSprite_Update(PoffinCutsceneMonSprite *monSprite);

void PoffinCutsceneMonSprite_Free(PoffinCutsceneMonSprite *monSprite);

void SetupCamera(PoffinCutsceneMonSprite *monSprite, enum HeapID heapID)
{
    VecFx32 pos = { 0, 0, 0x10000 };
    CameraAngle cameraAngle = { 0, 0, 0 };
    fx32 distance = 0x10000;
    u16 fovY = 0x5c1;

    monSprite->camera = Camera_Alloc(heapID);

    Camera_InitWithPosition(&pos, distance, &cameraAngle, fovY, 1, monSprite->camera);
    Camera_SetClipping(0, FX32_CONST(100), monSprite->camera);
    Camera_ReleaseTarget(monSprite->camera);
    Camera_SetAsActive(monSprite->camera);
}

void SetupSprite(PoffinCutsceneMonSprite *monSprite, PoffinCutscenePokemon *mon, enum HeapID heapID);

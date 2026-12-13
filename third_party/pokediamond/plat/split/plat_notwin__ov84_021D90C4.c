/* ov84_021D90C4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov84_end_credits.h"
#include "character_sprite.h"
#include "constants/heap.h"
#include "heap.h"
#include "math_util.h"
#include "nitro/gx/gx_load.h"
#include "nitro/os/ARM9/cache.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "spl_resource.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

extern const TileRegion ov84_021DACA8;
void ov84_021D920C(SysTask *task, void *param);
#include "constants/heap.h"

void ov84_021D90C4(DpEndCreditsFlowerScene *scene, int slot) {
    DpEndCreditsFlowerPetal *petal;
    PokemonSpriteTemplate spriteTemplate;
    int monIndex;
    int slotCopy;
    const DpEndCreditsFlowerMon *mons;

    petal = Heap_Alloc(HEAP_ID_75, sizeof(DpEndCreditsFlowerPetal));
    if (petal != NULL) {
        petal->state = 1;
        petal->scene = scene;
        petal->slot = slot;
        if (slot >= scene->unk_170) {
            monIndex = slot % scene->unk_170;
        } else {
            monIndex = slot;
        }
        petal->monIndex = monIndex;
        petal->unk_14 = scene->unk_48[slot];
        petal->unk_10 = scene->unk_60[slot];
        mons = scene->unk_16C;
        slotCopy = petal->slot;
        BuildPokemonSpriteTemplate(&spriteTemplate, mons[petal->monIndex].species, mons[petal->monIndex].gender, 2, 0, mons[petal->monIndex].form, mons[petal->monIndex].personality);
        CharacterSprite_LoadSpriteRegion(spriteTemplate.narcID, spriteTemplate.character, HEAP_ID_75, &ov84_021DACA8, scene->unk_174);
        DC_FlushRange(scene->unk_174, 0xC80);
        GX_LoadOBJ(scene->unk_174, slotCopy * 0xC80 + 0x1900, 0xC80);
        petal->pos.x = 0x138000;
        petal->pos.y = (LCRNG_Next() % 128 + 240) << 12;
        petal->pos.z = 0;
        petal->unk_24 = LCRNG_Next() % 0x667 + 0x666;
        petal->unk_30 = petal->pos.y;
        petal->unk_28 = 0;
        petal->unk_2C = (LCRNG_Next() % 2 + 2) << 12;
        petal->unk_34 = LCRNG_Next() % 12 + 4;
        Sprite_SetPosition(petal->unk_14, &petal->pos);
        Sprite_SetPosition(petal->unk_10, &petal->pos);
        Sprite_SetDrawFlag(petal->unk_14, 1);
        Sprite_SetDrawFlag(petal->unk_10, 1);
        scene->unk_150[slot] = SysTask_ExecuteOnVBlank(ov84_021D920C, petal, 0);
    }
}

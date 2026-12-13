#include "../notwin/ov84_end_credits.h"

#include "character_sprite.h"
#include "constants/heap.h"
#include "math_util.h"
#include "graphics.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sys_task_manager.h"

int LCRandom(void);
extern const TileRegion ov84_021DACA8;
extern const BgTemplate ov84_021DACF0;
extern const BgTemplate ov84_021DAD0C;

void ov84_021D9278(SysTask *task, DpEndCreditsFlowerScene *scene)
{
    int i;
    int slot;
    int monIndex;
    DpEndCreditsFlowerPetal *petal;
    DpEndCreditsFlowerScene *owner;
    const DpEndCreditsFlowerMon *mon;
    PokemonSpriteTemplate spriteTemplate;

    for (i = 0; i < 6; i++) {
        if (scene->unk_150[i] == NULL) {
            continue;
        }

        petal = SysTask_GetParam(scene->unk_150[i]);
        if (petal->state != 0) {
            continue;
        }

        monIndex = petal->monIndex + 6;
        if (monIndex >= scene->unk_170) {
            monIndex %= scene->unk_170;
        }
        petal->monIndex = monIndex;

        {
            slot = petal->slot;
            owner = petal->scene;
            mon = &owner->unk_16C[monIndex];

            BuildPokemonSpriteTemplate(&spriteTemplate, mon->species, mon->gender, 2, 0, mon->form, mon->personality);
            CharacterSprite_LoadSpriteRegion(spriteTemplate.narcID, spriteTemplate.character, HEAP_ID_75, &ov84_021DACA8, owner->unk_174);
            DC_FlushRange(owner->unk_174, 0xC80);
            GX_LoadOBJ(owner->unk_174, slot * 0xC80 + 0x1900, 0xC80);
        }

        petal->pos.x = 0x138000;
        petal->pos.y = (LCRandom() % 128 + 240) << 12;
        petal->pos.z = 0;
        petal->unk_24 = LCRandom() % 1639 + 0x666;
        petal->unk_30 = petal->pos.y;
        petal->unk_28 = 0;
        petal->unk_2C = (LCRandom() % 2 + 2) << 12;
        petal->unk_34 = LCRandom() % 12 + 4;
        petal->state = 1;
    }
}

UnkStruct_ov84_021D821C *ov84_021D81DC(int narcID, int cellIdx, int animIdx);
void ov84_021D8240(SpriteResourcesHeader *resources, UnkStruct_ov84_021D821C *anim, NNSG2dImageProxy *imageProxy, NNSG2dImagePaletteProxy *paletteProxy, u32 priority);
Sprite *ov84_021D8260(DpEndCreditsApp *app, const SpriteResourcesHeader *resources, int x, int y, u32 priority, enum NNS_G2D_VRAM_TYPE vramType, BOOL draw);
void ov84_021D7DF4(DpEndCreditsApp *app, int arg1);

BOOL ov84_021D9804(DpEndCreditsCityScene *scene, int *state);

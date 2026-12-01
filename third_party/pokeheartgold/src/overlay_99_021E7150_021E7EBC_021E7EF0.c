#include "global.h"

#include "overlay_98_sprite_ctx.h"
#include "overlay_99_pokeathlon_medals.h"

u32 ov99_021E724C(void *);

void ov99_021E7F90(void *param_1);

void ov99_021E80D0(void *param_1);

void ov99_021E810C(void *param_1);

void ov99_021E8198(void *param_1);

extern const int ov99_021E9F60[];

extern const SpriteResourceCountsListUnion ov99_021E9FC4;

void ov99_021E7EF0(PokeathlonMedals *param_1);

void ov99_021E7EF0(PokeathlonMedals *param_1) {
    u32 uVar1;
    SpriteResourceCountsListUnion local = ov99_021E9FC4;
    param_1->spriteContext = ov98_0221E5E0(param_1->heapId, &local, 0x32);
    ov99_021E7F90(param_1);
    ov99_021E80D0(param_1);
    ov99_021E810C(param_1);
    ov99_021E8198(param_1);
    uVar1 = ov99_021E724C(param_1);
    ov98_0221E6F0(param_1->spriteContext, &param_1->sprites[0], ov99_021E9F60, uVar1, 5, 8, 0x98, 1);
}

#include "global.h"
#include "managed_sprite_template.h"
#include "overlay_98_sprite_ctx.h"
#include "overlay_99_pokeathlon_medals.h"

void ov99_021E8198(PokeathlonMedals *arg0);

void ov99_021E8198(PokeathlonMedals *arg0) {
    ManagedSpriteTemplate sp10 = { 0 };
    s32 spC;
    u32 sp8;
    u32 sp4;
    s32 sp0;
    s32 temp_r7;
    u32 temp_r0;
    u32 var_r4;

    sp8 = 0;
    sp4 = 0;
    sp0 = 0x20;
    do {
        u32 var_r5;
        var_r4 = 0;
        var_r5 = 0x30;
        spC = sp0;
        do {
            temp_r7 = var_r4 + sp4;
            sp10.resIdList[0] = temp_r7 + 2;
            sp10.resIdList[1] = 1;
            sp10.resIdList[2] = 1;
            sp10.resIdList[3] = 1;
            sp10.vram = NNS_G2D_VRAM_TYPE_2DMAIN;
            sp10.x = var_r5;
            sp10.y = spC;
            sp10.bgPriority = 1;
#if defined(SDK_PORT) || defined(NONMATCHING)
            arg0->sprites[temp_r7 + 0x14] = ov98_0221E6E0(arg0->spriteContext, &sp10);
#else
            *(ManagedSprite **)&arg0->sprites[temp_r7 + 0x14] = ov98_0221E6E0(arg0->spriteContext, &sp10);
#endif
            var_r4 += 1;
            var_r5 += 0x20;
        } while (var_r4 < 6U);
        sp4 += 6;
        sp0 += 0x18;
        temp_r0 = sp8 + 1;
        sp8 = temp_r0;
    } while (temp_r0 < 5U);
}

#include "global.h"
#include "overlay_96_sprite_res_man.h"

#include "sprite.h"
#include "pokeathlon/pokeathlon.h"
#include "overlay_96_unk_struct_ov96_021e9a78.h"
#include "unk_02009D48.h"

Sprite *ov96_021EA6E4(UnkStruct_ov96_021E9A78 *resSrc, SpriteList *list, NNS_G2D_VRAM_TYPE vram, s32 param_4, enum HeapID heapId);


#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021E62AC(PokeathlonCourseData *data, s32 baseY, UnkStruct_ov96_021E9A78 *resSrc, SpriteList *list, NNS_G2D_VRAM_TYPE vram, u16 count, u16 *pos) {
    VecFx32 sp10;
    u8 i;

    data->unk_728 = (s8)count;
    for (i = 0; (u16)i < count; i += 1) {
        data->hud.sprites[i] = ov96_021EA6E4(resSrc, list, vram, 0, data->heapId);
        sp10.z = 0;
        sp10.x = pos[i * 2] << 0xC;
        sp10.y = (baseY + pos[i * 2 + 1]) << 0xC;
        Sprite_SetMatrix(data->hud.sprites[i], &sp10);
    }
    if ((u16)i < 3U) {
        do {
            data->hud.sprites[i] = NULL;
            i += 1;
        } while ((u16)i < 3U);
    }
    data->unk_729 = 0;
}
#else
void ov96_021E62AC(PokeathlonCourseData *arg0, s32 arg1, UnkStruct_ov96_021E9A78 *arg2, SpriteList *arg3, NNS_G2D_VRAM_TYPE arg4, u16 arg5, u16 *arg6) {
    VecFx32 sp10;
    SpriteList *spC;
    UnkStruct_ov96_021E9A78 *sp8;
    s32 sp4;
    s32 temp_r6;
    u8 var_r4;
    void *temp_r5;

    sp4 = arg1;
    sp8 = arg2;
    spC = arg3;
    arg0->unk_728 = (s8)arg5;
    for (var_r4 = 0; (u16)var_r4 < arg5; var_r4 += 1) {
        temp_r6 = var_r4 * 4;
        temp_r5 = (u8 *)arg0 + temp_r6;
        *(Sprite **)((u8 *)temp_r5 + 0x71C) = ov96_021EA6E4(sp8, spC, arg4, 0, arg0->heapId);
        (*(s32 *)((u8 *)&sp10 + 8)) = 0;
        (*(s32 *)&sp10) = *(u16 *)((u8 *)arg6 + temp_r6) << 0xC;
        (*(s32 *)((u8 *)&sp10 + 4)) = (sp4 + *(u16 *)((u8 *)arg6 + temp_r6 + 2)) << 0xC;
        Sprite_SetMatrix(*(Sprite **)((u8 *)temp_r5 + 0x71C), &sp10);
    }
    if ((u16)var_r4 < 3U) {
        do {
            *(s32 *)((u8 *)arg0 + (var_r4 * 4) + 0x71C) = 0;
            var_r4 += 1;
        } while ((u16)var_r4 < 3U);
    }
    arg0->unk_729 = 0;
}
#endif

#include "global.h"
#include "gf_gfx_loader.h"
#include "pokemon_icon_idx.h"
#include "heap.h"
#include "overlay_112_pokewalker_app.h"
struct NNSG2dCharacterData;

void ov112_021EA9BC(Ov112PokewalkerApp *, Ov112PokewalkerRec *);

void ov112_021EAA10(Ov112PokewalkerApp *arg0);
#if defined(SDK_PORT) || defined(NONMATCHING)
s32 ov112_021EAA34(Ov112PokewalkerApp *, u16, s32);
#else
s32 ov112_021EAA34(Ov112PokewalkerApp *, s16, s32);
#endif
void ov112_021EAB58(void);

s32 ov112_021EABE8(struct NNSG2dCharacterData *, u32, u32, s32, s32, void *);

void ov112_021EAA98(Ov112PokewalkerApp *param_1, Ov112PokewalkerRec *param_2, s32 param_3) {
    if (param_3 == 0) {
        param_2->unk_4 = 0x80;
        param_2->unk_6 = 0x82;
        param_2->unk_2 = 0xf6;
        param_2->unk_E = 0;
    } else if (param_3 == 1) {
        param_2->unk_4 = 0x80;
        param_2->unk_6 = -0x6E;
        param_2->unk_2 = 10;
        param_2->unk_E = 0;
    } else if (param_3 == 2) {
        param_2->unk_4 = 0x80;
        param_2->unk_6 = 0x82;
        param_2->unk_2 = 0;
        param_2->unk_E = 0;
    }
    param_2->unk_8 = 0;
    param_2->unk_A = 0;
    ov112_021EA9BC(param_1, param_2);
    return;
}

s32 ov112_021EAAE4(Ov112PokewalkerApp *arg0, Ov112PokewalkerRec *arg1) {
    s8 v0;

    v0 = arg1->unk_2;
    if ((s32)v0 < 0) {
        arg1->unk_6 = (s16)(arg1->unk_6 + v0);
        if ((s32)arg1->unk_6 < -0x6E) {
            arg1->unk_2 = 0;
        }
        ov112_021EAA34(arg0, arg1->unk_4, arg1->unk_6);
        return 0;
    }
    if (((s32)v0 > 0) && ((s32)v0 <= 0x64)) {
        arg1->unk_6 = (s16)(arg1->unk_6 + v0);
        if ((s32)arg1->unk_6 > 0x6C) {
            arg1->unk_2 = 0x65;
        }
        ov112_021EAA34(arg0, arg1->unk_4, arg1->unk_6);
        return 0;
    }
    if (v0 != 0) {
        ov112_021EAA34(arg0, arg1->unk_4, arg1->unk_6);
        return 0;
    }
    ov112_021EAA10(arg0);
    return 1;
}

void ov112_021EAB58(void) {
    GfGfxLoader_GXLoadPal(NARC_poketool_icongra_poke_icon, (s32)sub_02074490(), GF_PAL_LOCATION_MAIN_OBJ, GF_PAL_SLOT_5_OFFSET, 0x60U, HEAP_ID_154);
}

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov112_021EAB78(Ov112PokewalkerApp *arg0, s32 arg1, u32 species, u32 form) {
    arg0->unk_1EA60 = GfGfxLoader_GetCharData(NARC_poketool_icongra_poke_icon, (s32)GetMonIconNaixEx(species, 0, form), 0, &arg0->unk_1EA64, HEAP_ID_154);
    DC_FlushRange(arg0->unk_1EA64->pRawData, 0x400U);
    ov112_021EABE8(arg0->unk_1EA64, species, form, 0, arg1, arg0->sprites[arg1 + 9]);
    Heap_Free(arg0->unk_1EA60);
}
#else
void ov112_021EAB78(Ov112PokewalkerApp *arg0, s32 arg1, u32 species, u32 form) {
    *(void **)((u8 *)arg0 + 0x1EA60) = GfGfxLoader_GetCharData(NARC_poketool_icongra_poke_icon, (s32)GetMonIconNaixEx(species, 0, form), 0, (void *)((u8 *)arg0 + 0x1EA64), HEAP_ID_154);
    DC_FlushRange(*(void **)((u8 *)(*(void **)((u8 *)arg0 + 0x1EA64)) + 0x14), 0x400U);
    ov112_021EABE8(*(void **)((u8 *)arg0 + 0x1EA64), species, form, 0, arg1, *(void **)((u8 *)((u8 *)arg0 + ((arg1 + 9) * 4)) + 0x1E530));
    Heap_Free(*(void **)((u8 *)arg0 + 0x1EA60));
}
#endif

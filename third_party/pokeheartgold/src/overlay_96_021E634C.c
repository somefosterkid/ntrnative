#include "global.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "pokeathlon/pokeathlon.h"
#include "overlay_96_unk_struct_ov96_021e9a78.h"
#include "unk_02009D48.h"



void ov96_021E634C(PokeathlonCourseData *data, s32 baseY, UnkStruct_ov96_021E9A78 *resSrc, Ov96SpriteMgr *mgr, NNS_G2D_VRAM_TYPE vram, u8 count, u16 *pos) {
    SpriteList *list;

    list = ov96_021EB5E8(mgr);
    ov96_021E62AC(data, baseY, resSrc, list, vram, count, pos);
}

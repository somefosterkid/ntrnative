#include "global.h"

#include "unk_02095EAC.h"
#include "constants/heap.h"

#include "bg_window.h"
#include "heap.h"
#include "options.h"
#include "pm_string.h"
#include "unk_0200A090.h"
#include "unk_02032844.h"
#include "font.h"
#include "gf_gfx_loader.h"
#include "render_window.h"

u16 sub_0203769C(void);
void ov37_021E7844(UnkStruct_02095EAC *param0, int param1);

void ov37_021E5E30(UnkStruct_02095EAC *param0);
void ov37_021E5F20(UnkStruct_02095EAC *param0);
void ov37_021E5F5C(BgConfig *param0);

void ov37_021E5F98(UnkStruct_02095EAC *arg0, NARC *arg1);

void ov37_021E5E30(UnkStruct_02095EAC *param0);

void ov37_021E5F20(UnkStruct_02095EAC *param0);

void ov37_021E5F5C(BgConfig *param0) {
    FreeBgTilemapBuffer(param0, GF_BG_LYR_SUB_1);
    FreeBgTilemapBuffer(param0, GF_BG_LYR_SUB_0);
    FreeBgTilemapBuffer(param0, GF_BG_LYR_MAIN_3);
    FreeBgTilemapBuffer(param0, GF_BG_LYR_MAIN_2);
    FreeBgTilemapBuffer(param0, GF_BG_LYR_MAIN_1);
    FreeBgTilemapBuffer(param0, GF_BG_LYR_MAIN_0);
    Heap_Free(param0);
}

void ov37_021E5F98(UnkStruct_02095EAC *arg0, NARC *narc);

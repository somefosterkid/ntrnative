#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "gf_gfx_loader.h"

void ov102_021EC248(Ov102App_021EC20C *arg0, NARC *narc) {
    GfGfxLoader_LoadScrnDataFromOpenNarc(narc, 0xB, arg0->unk_C, GF_BG_LYR_SUB_1, 0U, 0U, 1, HEAP_ID_35);
    GfGfxLoader_LoadCharDataFromOpenNarc(narc, 0xC, arg0->unk_C, GF_BG_LYR_SUB_1, 0U, 0U, 1, HEAP_ID_35);
    BgCommitTilemapBufferToVram(arg0->unk_C, 5U);
}

void ov102_021EC290(Ov102App_021EC20C *unused0, BOOL unused1) {
}

void ov102_021EC294(Ov102App_021EC20C *unused0, int unused1, int unused2) {
}

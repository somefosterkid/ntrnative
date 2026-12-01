#include "global.h"

#include "sprite_transfer.h"
#include "unk_0200A090.h"
#include "bg_window.h"
#include "font.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_ov96_pic_panel.h"


void ov96_02203F50(Ov96SpriteMgr *param_1, Ov96PicPanel *param_2);

extern WindowTemplate ov96_0221CA28;
void ov96_02203FBC(Ov96PicPanel *arg0);

void ov96_02203F50(Ov96SpriteMgr *param_1, Ov96PicPanel *param_2) {
    SpriteResource **piVar1;
    int new_var;
    NNSG2dImageProxy *imageProxy;
    NNSG2dImagePaletteProxy *pImg;
    u32 uVar2;
    SpriteResource *charResObj;
    u32 uVar3;
    SpriteResource *plttResObj;
#if !(defined(SDK_PORT) || defined(NONMATCHING))
    void *iVar4;
#endif
    unsigned int new_var2;
    piVar1 = ov96_021EB5EC(param_1, 0x65, 0);
    charResObj = *piVar1;
    piVar1 = ov96_021EB5EC(param_1, 0x65, 1);
    plttResObj = *piVar1;
    imageProxy = SpriteTransfer_GetCharProxy(charResObj);
    pImg = SpriteTransfer_GetPaletteProxy(plttResObj, imageProxy);
    uVar3 = 0;
    do {
#if !(defined(SDK_PORT) || defined(NONMATCHING))
        iVar4 = (u8 *)param_2 + (uVar3 * 4);
#endif
        uVar2 = NNS_G2dGetImageLocation(imageProxy, NNS_G2D_VRAM_TYPE_2DSUB);
        new_var2 = (uVar3 * 0xd00) + 0x300;
#if defined(SDK_PORT) || defined(NONMATCHING)
        param_2->charVramOffs[uVar3] = new_var2 + uVar2;
#else
        *((u32 *)(iVar4 + 0x3c)) = new_var2 + uVar2;
#endif
        uVar2 = NNS_G2dGetImagePaletteLocation(pImg, NNS_G2D_VRAM_TYPE_2DSUB);
        new_var = (uVar3 * 0x20) + 0x20;
#if defined(SDK_PORT) || defined(NONMATCHING)
        param_2->plttVramOffs[uVar3] = new_var + uVar2;
#else
        *((u32 *)(iVar4 + 0x48)) = new_var + uVar2;
#endif
        uVar3 = (uVar3 + 1) & 0xff;
    } while (uVar3 < 3);
    return;
}

void ov96_02203FBC(Ov96PicPanel *arg0) {
    AddWindow(arg0->bgConfig, &arg0->window, &ov96_0221CA28);
    BG_FillCharDataRange(arg0->bgConfig, GF_BG_LYR_SUB_2_F, 0U, 1U, 0U);
    LoadFontPal0(GF_PAL_LOCATION_SUB_BG, GF_PAL_SLOT_15_OFFSET, arg0->heapID);
    FillWindowPixelBuffer(&arg0->window, 0U);
}

/* sub_02033BC8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "network_icon.h"
#include "nitro/gx/g2_oam.h"
#include "nitro/gx/gx.h"
#include "nitro/gx/gx_vramcnt.h"
#include "nitro/hw/ARM7/mmap_global.h"
#include "nnsys/g2d/g2d_Image.h"
#include "struct_defs/species.h"

void sub_02033BC8(void *unused, NetworkIcon *icon)
{
    enum NNS_G2D_VRAM_TYPE vramType;
    GXOamAttr *oam;
    int offset;
    int ramMode, gxBank;

    switch (icon->screenId) {
    case 1:
        vramType = GX_GetDispSelect() == GX_DISP_SELECT_MAIN_SUB ? NNS_G2D_VRAM_TYPE_2DMAIN : NNS_G2D_VRAM_TYPE_2DSUB;
        break;
    case 2:
        vramType = GX_GetDispSelect() == GX_DISP_SELECT_MAIN_SUB ? NNS_G2D_VRAM_TYPE_2DSUB : NNS_G2D_VRAM_TYPE_2DMAIN;
        break;
    default:
        vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
        break;
    }

    int strength = icon->strength;

    if (vramType == NNS_G2D_VRAM_TYPE_2DMAIN) {
        ramMode = GX_GetOBJVRamModeChar();
        gxBank = GX_GetBankForOBJ();
    } else {
        ramMode = GXS_GetOBJVRamModeChar();
        gxBank = GX_GetBankForSubOBJ();
    }

    switch (ramMode) {
    case GX_OBJVRAMMODE_CHAR_1D_32K:
        if (gxBank == GX_VRAM_OBJ_16_G || gxBank == GX_VRAM_OBJ_16_F) {
            offset = 512 - 16 + 4 * strength;
        } else {
            offset = 1024 - 16 + 4 * strength;
        }
        break;
    case GX_OBJVRAMMODE_CHAR_1D_128K:
        if (gxBank == GX_VRAM_OBJ_80_EF || gxBank == GX_VRAM_OBJ_80_EG) {
            offset = 640 - 4 + 1 * strength;
        } else {
            offset = 1024 - 4 + 1 * strength;
        }
        break;
    default:
        offset = 1024 - 8 + 2 * strength;
        break;
    }

    if (vramType == NNS_G2D_VRAM_TYPE_2DMAIN) {
        oam = (GXOamAttr *)HW_OAM;
    } else {
        oam = (GXOamAttr *)HW_OAM_END;
    }

    G2_SetOBJAttr(oam, icon->x, icon->y, 0, GX_OAM_MODE_NORMAL, 0, GX_OAM_EFFECT_NONE, GX_OAM_SHAPE_16x16, GX_OAM_COLORMODE_16, offset, 14, 0);

    if (oam != icon->oam) {
        G2_SetOBJAttr(icon->oam, 0, 0, 0, GX_OAM_MODE_NORMAL, 0, GX_OAM_EFFECT_NODISPLAY, GX_OAM_SHAPE_16x16, GX_OAM_COLORMODE_16, 0, 0, 0);
        icon->oam = oam;
    }
}

/* ov84_021DA078: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov84_021D821C.h"
#include "../notwin/ov84_end_credits.h"
#include "bg_window.h"
#include "graphics.h"
#include "nitro/gx/g2_oam.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite.h"
#include "sys_task_manager.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

extern const BgTemplate ov84_021DAD68;
extern const BgTemplate ov84_021DAD4C;
extern const u8 ov84_021DAD48[];
extern const u8 ov84_021DAD44[];
void ov84_021D7DF4(DpEndCreditsApp *app, int arg1);
UnkStruct_ov84_021D821C *ov84_021D81DC(int narcID, int cellIdx, int animIdx);
void ov84_021D8240(SpriteResourcesHeader *resources, UnkStruct_ov84_021D821C *anim, NNSG2dImageProxy *imageProxy, NNSG2dImagePaletteProxy *paletteProxy, u32 priority);
Sprite *ov84_021D8260(DpEndCreditsApp *app, const SpriteResourcesHeader *resources, int x, int y, u32 priority, enum NNS_G2D_VRAM_TYPE vramType, BOOL draw);
SysTask *ov84_021DA58C(const u8 *rows, int count, int interval, int subScreen, const u16 *palette);

BOOL ov84_021DA078(DpEndCreditsPetalScene *scene, int *state) {
    SpriteResourcesHeader resources;

    switch (*state) {
    case 0:
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_MAIN_2, &ov84_021DAD68, 0);
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_MAIN_3, &ov84_021DAD4C, 0);
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_SUB_2, &ov84_021DAD68, 0);
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_SUB_3, &ov84_021DAD4C, 0);
        (*state)++;
        break;
    case 1:
        GfGfxLoader_LoadScrnData(127, 22, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        GfGfxLoader_LoadScrnData(127, 26, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 2:
        Graphics_LoadTilesToBgLayer(127, 23, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 3:
        Graphics_LoadTilesToBgLayer(127, 27, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 4:
        GfGfxLoader_LoadScrnData(127, 20, scene->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, 75);
        GfGfxLoader_LoadScrnData(127, 24, scene->bgConfig, BG_LAYER_SUB_3, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 5:
        Graphics_LoadTilesToBgLayer(127, 21, scene->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 6:
        Graphics_LoadTilesToBgLayer(127, 25, scene->bgConfig, BG_LAYER_SUB_3, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 7:
        ov84_021D7DF4(scene->app, 2);
        (*state)++;
        break;
    case 8:
        scene->unk_54 = ov84_021D81DC(127, 61, 62);
        NNS_G2dInitImageProxy(&scene->imageProxy);
        NNS_G2dInitImagePaletteProxy(&scene->plttProxy);
        Graphics_LoadImageMapping(127, 63, FALSE, IMAGE_MAPPING_LAYOUT_1D, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 75, &scene->imageProxy);
        Graphics_LoadPartialPalette(127, 64, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 75, &scene->plttProxy);
        (*state)++;
        break;
    case 9:
        Graphics_LoadImageMapping(127, 63, FALSE, IMAGE_MAPPING_LAYOUT_1D, 0, NNS_G2D_VRAM_TYPE_2DSUB, 0, 75, &scene->imageProxy);
        Graphics_LoadPartialPalette(127, 64, NNS_G2D_VRAM_TYPE_2DSUB, 0, 75, &scene->plttProxy);
        ov84_021D8240(&resources, scene->unk_54, &scene->imageProxy, &scene->plttProxy, 2);
        scene->unk_14 = ov84_021D8260(scene->app, &resources, 0, 0, 3, NNS_G2D_VRAM_TYPE_2DMAIN, FALSE);
        scene->unk_18 = ov84_021D8260(scene->app, &resources, 0, 0, 4, NNS_G2D_VRAM_TYPE_2DMAIN, FALSE);
        Sprite_SetExplicitPriority(scene->unk_18, 3);
        Sprite_SetExplicitOAMMode(scene->unk_18, GX_OAM_MODE_XLU);
        Sprite_SetAnim(scene->unk_18, 0);
        (*state)++;
        break;
    case 10:
        scene->unk_60 = ov84_021DA58C(ov84_021DAD48, 4, 3, 0, scene->pltt->pRawData);
        scene->unk_64 = ov84_021DA58C(ov84_021DAD44, 4, 5, 1, scene->pltt->pRawData);
        (*state)++;
        break;
    default:
        return TRUE;
    }

    return FALSE;
}

#include "../notwin/ov84_end_credits.h"

#include "character_sprite.h"
#include "constants/heap.h"
#include "math_util.h"
#include "graphics.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sys_task_manager.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

int LCRandom(void);
extern const TileRegion ov84_021DACA8;
extern const BgTemplate ov84_021DACF0;
extern const BgTemplate ov84_021DAD0C;

void ov84_021D9278(SysTask *task, DpEndCreditsFlowerScene *scene);

UnkStruct_ov84_021D821C *ov84_021D81DC(int narcID, int cellIdx, int animIdx);
void ov84_021D8240(SpriteResourcesHeader *resources, UnkStruct_ov84_021D821C *anim, NNSG2dImageProxy *imageProxy, NNSG2dImagePaletteProxy *paletteProxy, u32 priority);
Sprite *ov84_021D8260(DpEndCreditsApp *app, const SpriteResourcesHeader *resources, int x, int y, u32 priority, enum NNS_G2D_VRAM_TYPE vramType, BOOL draw);
void ov84_021D7DF4(DpEndCreditsApp *app, int arg1);

BOOL ov84_021D9804(DpEndCreditsCityScene *scene, int *state)
{
    SpriteResourcesHeader resources;

    switch (*state) {
    case 0:
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_MAIN_2, &ov84_021DACF0, 0);
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_MAIN_3, &ov84_021DAD0C, 0);
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_SUB_2, &ov84_021DACF0, 0);
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_SUB_3, &ov84_021DAD0C, 0);
        (*state)++;
        break;
    case 1:
        GfGfxLoader_LoadScrnData(127, 8, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        GfGfxLoader_LoadScrnData(127, 10, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 2:
        Graphics_LoadTilesToBgLayer(127, 9, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 3:
        Graphics_LoadTilesToBgLayer(127, 11, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 4:
        GfGfxLoader_LoadScrnData(127, 12, scene->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, 75);
        GfGfxLoader_LoadScrnData(127, 14, scene->bgConfig, BG_LAYER_SUB_3, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 5:
        Graphics_LoadTilesToBgLayer(127, 13, scene->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 6:
        Graphics_LoadTilesToBgLayer(127, 15, scene->bgConfig, BG_LAYER_SUB_3, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 7:
        scene->unk_48 = ov84_021D81DC(127, 57, 58);
        NNS_G2dInitImageProxy(&scene->imageProxy);
        Graphics_LoadImageMapping(127, 59, FALSE, IMAGE_MAPPING_LAYOUT_1D, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 75, &scene->imageProxy);
        NNS_G2dInitImagePaletteProxy(&scene->plttProxy);
        Graphics_LoadPartialPalette(127, 60, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 75, &scene->plttProxy);
        ov84_021D8240(&resources, scene->unk_48, &scene->imageProxy, &scene->plttProxy, 2);
        scene->unk_50 = ov84_021D8260(scene->app, &resources, 0, 400, 5, NNS_G2D_VRAM_TYPE_2DMAIN, TRUE);
        (*state)++;
        break;
    case 8:
        ov84_021D7DF4(scene->app, 0);
        (*state)++;
        break;
    default:
        return TRUE;
    }

    return FALSE;
}

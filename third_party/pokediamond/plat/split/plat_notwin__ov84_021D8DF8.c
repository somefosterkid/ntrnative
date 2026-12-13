/* ov84_021D8DF8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov84_021D821C.h"
#include "../notwin/ov84_end_credits.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "heap.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

extern const BgTemplate ov84_021DACB8;
UnkStruct_ov84_021D821C *ov84_021D81DC(int narcID, int cellIdx, int animIdx);
void ov84_021D8240(SpriteResourcesHeader *resources, UnkStruct_ov84_021D821C *anim, NNSG2dImageProxy *imageProxy, NNSG2dImagePaletteProxy *paletteProxy, u32 priority);
Sprite *ov84_021D8260(DpEndCreditsApp *app, const SpriteResourcesHeader *resources, int x, int y, u32 priority, enum NNS_G2D_VRAM_TYPE vramType, BOOL draw);
void SetLCRNGSeed(u32 seed);
#include "constants/heap.h"

BOOL ov84_021D8DF8(DpEndCreditsFlowerScene *scene, int *state) {
    NNSG2dCharacterData *charData;
    void *charBuf;

    switch (*state) {
    case 0:
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_MAIN_2, &ov84_021DACB8, 0);
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_SUB_2, &ov84_021DACB8, 0);
        (*state)++;
        break;
    case 1:
        GfGfxLoader_LoadScrnData(127, 34, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        GfGfxLoader_LoadScrnData(127, 34, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 2:
        Graphics_LoadTilesToBgLayer(127, 35, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 3:
        Graphics_LoadTilesToBgLayer(127, 35, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 4:
        scene->unk_08 = ov84_021D81DC(127, 53, 54);
        scene->unk_0C = ov84_021D81DC(27, 41, 42);
        (*state)++;
        break;
    case 5:
        NNS_G2dInitImageProxy(&scene->imageProxy);
        NNS_G2dInitImagePaletteProxy(&scene->plttProxy);
        Graphics_LoadImageMapping(127, 55, FALSE, IMAGE_MAPPING_LAYOUT_1D, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 75, &scene->imageProxy);
        Graphics_LoadPartialPalette(127, 56, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 75, &scene->plttProxy);
        (*state)++;
        break;
    case 6: {
        SpriteResourcesHeader resources;
        int i;

        ov84_021D8240(&resources, scene->unk_08, &scene->imageProxy, &scene->plttProxy, 1);
        for (i = 0; i < 6; i++) {
            scene->unk_48[i] = ov84_021D8260(scene->app, &resources, 0, 0, 2, NNS_G2D_VRAM_TYPE_2DMAIN, FALSE);
        }
        (*state)++;
        break;
    }
    case 7: {
        u32 offset;
        int i;
        NNSG2dImageProxy *proxy;

        charBuf = Graphics_GetCharData(NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 40, FALSE, &charData, HEAP_ID_75);
        if (charBuf != NULL) {
            offset = 0x1900;
            for (i = 0, proxy = scene->unk_78; i < 6; i++) {
                NNS_G2dInitImageProxy(proxy);
                NNS_G2dLoadImage1DMapping(charData, offset, NNS_G2D_VRAM_TYPE_2DMAIN, proxy);
                proxy++;
                offset += 0x1900 / 2;
            }
            Heap_Free(charBuf);
        }
        (*state)++;
        break;
    }
    case 8: {
        SpriteResourcesHeader resources;
        int i;

        for (i = 0; i < 6; i++) {
            ov84_021D8240(&resources, scene->unk_0C, &scene->unk_78[i], &scene->plttProxy, 1);
            scene->unk_60[i] = ov84_021D8260(scene->app, &resources, 0, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, FALSE);
            Sprite_SetExplicitPaletteOffset(scene->unk_60[i], 14);
        }
        (*state)++;
        break;
    }
    default:
        SetLCRNGSeed(0x3485);
        return TRUE;
    }

    return FALSE;
}

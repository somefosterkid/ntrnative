#include "overlay083/ov83_0223C958.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "overlay083/ov83_0223D6A8.h"
#include "overlay083/struct_ov83_0223B784.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "software_sprite.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "unk_0202419C.h"

void ov83_0223CC30(BgConfig **param0, enum HeapID heapID);
static void ov83_0223CCCC(BgConfig **param0);
static void ov83_0223CCF8(UnkStruct_ov83_0223B784 *param0);
static void ov83_0223CD1C(UnkStruct_ov83_0223B784 *param0);
static void ov83_0223CD28(UnkStruct_ov83_0223B784 *param0);
static void ov83_0223CD54(UnkStruct_ov83_0223B784 *param0);
static void ov83_0223CD64(UnkStruct_ov83_0223B784 *param0);
static void ov83_0223CDC0(UnkStruct_ov83_0223B784 *param0);
static void ov83_0223CDD0(UnkStruct_ov83_0223B784 *param0, NARC *param1);
static void ov83_0223CE7C(UnkStruct_ov83_0223B784 *param0);
static void ov83_0223CE9C(UnkStruct_ov83_0223B784 *param0);
static void ov83_0223CF20(UnkStruct_ov83_0223B784 *param0);
static void ov83_0223CF2C(UnkStruct_ov83_0223B784 *param0);
static void ov83_0223D068(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C958(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CAA4(UnkStruct_ov83_0223B784 *param0);

int ov83_0223CB5C(UnkStruct_ov83_0223B784 *param0, int *param1);

int ov83_0223CB8C(UnkStruct_ov83_0223B784 *param0, int *param1);

void ov83_0223CBA4(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CBFC(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CC10(void)
{
    GXBanks v0 = {
        GX_VRAM_BG_64_E,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_48_HI,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_128_A,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_NONE,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_01_BC,
        GX_VRAM_TEXPLTT_01_FG
    };

    GXLayers_SetBanks(&v0);
}

void ov83_0223CC30(BgConfig **param0, enum HeapID heapID)
{
    int v0 = 0, v1;

    ov83_0223CC10();

    *param0 = BgConfig_New(heapID);

    {
        GraphicsModes v2 = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_3D
        };

        SetAllGraphicsModes(&v2);
    }

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);
    Bg_SetPriority(BG_LAYER_MAIN_0, 2);

    {
        BgTemplate v3[] = {
            {
                .x = 0,
                .y = 0,
                .bufferSize = 0x800,
                .baseTile = 0,
                .screenSize = BG_SCREEN_SIZE_256x256,
                .colorMode = GX_BG_COLORMODE_16,
                .screenBase = GX_BG_SCRBASE_0xf000,
                .charBase = GX_BG_CHARBASE_0x08000,
                .bgExtPltt = GX_BG_EXTPLTT_01,
                .priority = 1,
                .areaOver = 0,
                .mosaic = FALSE,
            },
            {
                .x = 0,
                .y = 0,
                .bufferSize = 0x800,
                .baseTile = 0,
                .screenSize = BG_SCREEN_SIZE_256x256,
                .colorMode = GX_BG_COLORMODE_16,
                .screenBase = GX_BG_SCRBASE_0xe800,
                .charBase = GX_BG_CHARBASE_0x00000,
                .bgExtPltt = GX_BG_EXTPLTT_01,
                .priority = 0,
                .areaOver = 0,
                .mosaic = FALSE,
            },
            {
                .x = 0,
                .y = 0,
                .bufferSize = 0x800,
                .baseTile = 0,
                .screenSize = BG_SCREEN_SIZE_256x256,
                .colorMode = GX_BG_COLORMODE_16,
                .screenBase = GX_BG_SCRBASE_0xb000,
                .charBase = GX_BG_CHARBASE_0x00000,
                .bgExtPltt = GX_BG_EXTPLTT_01,
                .priority = 0,
                .areaOver = 0,
                .mosaic = FALSE,
            },
            {
                .x = 0,
                .y = 0,
                .bufferSize = 0x800,
                .baseTile = 0,
                .screenSize = BG_SCREEN_SIZE_256x256,
                .colorMode = GX_BG_COLORMODE_16,
                .screenBase = GX_BG_SCRBASE_0xa800,
                .charBase = GX_BG_CHARBASE_0x08000,
                .bgExtPltt = GX_BG_EXTPLTT_01,
                .priority = 1,
                .areaOver = 0,
                .mosaic = FALSE,
            },
        };

        for (v0 = 0; v0 < 4; v0++) {
            const u8 v4[4] = { 1, 2, 4, 5 };

            Bg_InitFromTemplate(*param0, v4[v0], &(v3[v0]), 0);
            Bg_ClearTilemap(*param0, v4[v0]);
            Bg_ClearTilesRange(v4[v0], 32, 0, heapID);
        }
    }
}

void ov83_0223CCCC(BgConfig **param0);

void ov83_0223CCF8(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CD1C(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CD28(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CD54(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CD64(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CDC0(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CDD0(UnkStruct_ov83_0223B784 *param0, NARC *param1);

void ov83_0223CE7C(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CE9C(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CF20(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CF2C(UnkStruct_ov83_0223B784 *param0);

void ov83_0223D068(UnkStruct_ov83_0223B784 *param0);

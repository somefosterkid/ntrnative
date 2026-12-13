#include "overlay022/ov22_02255094.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "overlay022/struct_ov22_02255CB8.h"
#include "overlay022/struct_ov22_0225A0E4.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "resource_collection.h"
#include "software_sprite.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "system.h"
#include "unk_0202419C.h"

static void ov22_02255634(void);
static void ov22_02255654(void);
static void ov22_022556DC(void);
static void ov22_0225572C(void);
static void ov22_02255738(void);
static void ov22_02255748(UnkStruct_ov22_0225A0E4 *param0, const SoftwareSpriteManagerTemplate *param1);
static void ov22_02255784(UnkStruct_ov22_0225A0E4 *param0);
static void ov22_02255794(UnkStruct_ov22_0225A0E4 *param0);
static void ov22_02255C24(UnkStruct_ov22_0225A0E4 *param0, enum HeapID heapID, int param2, int param3);
static void ov22_02255C90(UnkStruct_ov22_0225A0E4 *param0);
static void ov22_02255BF4(UnkStruct_ov22_0225A0E4 *param0, enum HeapID heapID);
static void ov22_02255C14(UnkStruct_ov22_0225A0E4 *param0);
void ov22_022559F8(UnkStruct_ov22_0225A0E4 *param0);
void ov22_02255A98(UnkStruct_ov22_0225A0E4 *param0);
static void ov22_02255AC0(UnkStruct_ov22_0225A0E4 *param0);
void ov22_022559B4(UnkStruct_ov22_0225A0E4 *param0);
void ov22_022559E0(UnkStruct_ov22_0225A0E4 *param0);
static void ov22_022557A0(UnkStruct_ov22_0225A0E4 *param0, SoftwareSpriteCharsTemplate *param1, int param2);
static void ov22_02255800(UnkStruct_ov22_0225A0E4 *param0, SoftwareSpritePaletteTemplate *param1, int param2);
void ov22_02255860(UnkStruct_ov22_0225A0E4 *param0);
void ov22_02255984(UnkStruct_ov22_0225A0E4 *param0);
static void ov22_02255CB8(UnkStruct_ov22_02255CB8 *param0, int param1, int param2, enum HeapID heapID);
static void ov22_02255D0C(UnkStruct_ov22_02255CB8 *param0);
static void ov22_02255ACC(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1);
static void ov22_02255B50(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1);

void ov22_02255094(void);

void ov22_022550B4(void);

void ov22_022550D4(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255134(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255180(UnkStruct_ov22_0225A0E4 *param0);

void ov22_022551B4(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1);

void ov22_022551D0(UnkStruct_ov22_0225A0E4 *param0);

Sprite *ov22_022551E4(UnkStruct_ov22_0225A0E4 *param0, int param1, int param2, int param3, int param4, int param5);

void ov22_02255248(UnkStruct_ov22_0225A0E4 *param0, enum NarcID narcID, int param2, BOOL param3, int param4, int param5);

void ov22_02255268(UnkStruct_ov22_0225A0E4 *param0, enum NarcID narcID, int param2, BOOL param3, int param4, int param5, int param6);

void ov22_0225528C(UnkStruct_ov22_0225A0E4 *param0, enum NarcID narcID, int param2, BOOL param3, int param4);

void ov22_022552A8(UnkStruct_ov22_0225A0E4 *param0, enum NarcID narcID, int param2, BOOL param3, int param4);

void ov22_022552C4(UnkStruct_ov22_0225A0E4 *param0, int param1);

void ov22_022552D8(UnkStruct_ov22_0225A0E4 *param0, int param1);

void ov22_022552EC(UnkStruct_ov22_0225A0E4 *param0, int param1);

void ov22_02255300(UnkStruct_ov22_0225A0E4 *param0, int param1);

void ov22_02255314(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1);

void ov22_02255338(UnkStruct_ov22_02255CB8 *param0);

NNSG2dCharacterData *ov22_02255340(UnkStruct_ov22_0225A0E4 *param0, void *param1, int param2);

void ov22_02255360(void);

void ov22_02255390(void);

void ov22_022553F8(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255410(UnkStruct_ov22_02255CB8 *param0, enum HeapID heapID);

int ov22_02255420(NNSG2dCharacterData *param0, int param1, int param2, int param3);

void ov22_0225547C(UnkStruct_ov22_0225A0E4 *param0, const SoftwareSpriteManagerTemplate *param1, enum HeapID heapID);

void ov22_022554A8(UnkStruct_ov22_0225A0E4 *param0, BgConfig *param1, int param2);

void ov22_022554F8(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255524(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255530(UnkStruct_ov22_0225A0E4 *param0);

void ov22_0225553C(UnkStruct_ov22_0225A0E4 *param0, int param1, int param2, u16 param3, const VecFx32 *param4);

void ov22_022555D4(UnkStruct_ov22_0225A0E4 *param0, int param1);

void ov22_022555FC(UnkStruct_ov22_0225A0E4 *param0);

void ov22_0225561C(UnkStruct_ov22_0225A0E4 *param0);

void ov22_0225562C(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255634(void);

void ov22_02255654(void);

void ov22_022556DC(void);

void ov22_0225572C(void);

void ov22_02255738(void);

void ov22_02255748(UnkStruct_ov22_0225A0E4 *param0, const SoftwareSpriteManagerTemplate *param1);

void ov22_02255784(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255794(UnkStruct_ov22_0225A0E4 *param0);

void ov22_022557A0(UnkStruct_ov22_0225A0E4 *param0, SoftwareSpriteCharsTemplate *param1, int param2);

void ov22_02255800(UnkStruct_ov22_0225A0E4 *param0, SoftwareSpritePaletteTemplate *param1, int param2);

void ov22_02255860(UnkStruct_ov22_0225A0E4 *param0)
{
    {
        BgTemplate v0 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0->unk_40, BG_LAYER_MAIN_1, &v0, 0);
        Bg_ClearTilesRange(BG_LAYER_MAIN_1, 32, 0, HEAP_ID_14);
        Bg_ClearTilemap(param0->unk_40, BG_LAYER_MAIN_1);
    }

    {
        BgTemplate v1 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf000,
            .charBase = GX_BG_CHARBASE_0x04000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0->unk_40, BG_LAYER_MAIN_2, &v1, 0);
        Bg_ClearTilesRange(BG_LAYER_MAIN_2, 32, 0, HEAP_ID_14);
        Bg_ClearTilemap(param0->unk_40, BG_LAYER_MAIN_2);
    }

    {
        BgTemplate v2 = {
            .x = 0,
            .y = -(16 + 129),
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xe800,
            .charBase = GX_BG_CHARBASE_0x08000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0->unk_40, BG_LAYER_MAIN_3, &v2, 0);
        Bg_ClearTilesRange(BG_LAYER_MAIN_3, 32, 0, HEAP_ID_14);
        Bg_ClearTilemap(param0->unk_40, BG_LAYER_MAIN_3);
    }

    {
        BgTemplate v3 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x7800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0->unk_40, BG_LAYER_SUB_0, &v3, 0);
        Bg_ClearTilesRange(4, 32, 0, HEAP_ID_14);
        Bg_ClearTilemap(param0->unk_40, BG_LAYER_SUB_0);
    }

    {
        BgTemplate v4 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x7000,
            .charBase = GX_BG_CHARBASE_0x04000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0->unk_40, BG_LAYER_SUB_1, &v4, 0);
        Bg_ClearTilesRange(5, 32, 0, HEAP_ID_14);
        Bg_ClearTilemap(param0->unk_40, BG_LAYER_SUB_1);
    }
}

void ov22_02255984(UnkStruct_ov22_0225A0E4 *param0);

void ov22_022559B4(UnkStruct_ov22_0225A0E4 *param0);

void ov22_022559E0(UnkStruct_ov22_0225A0E4 *param0);

void ov22_022559F8(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255A98(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255AC0(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255ACC(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1);

void ov22_02255B50(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1);

void ov22_02255BF4(UnkStruct_ov22_0225A0E4 *param0, enum HeapID heapID);

void ov22_02255C14(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255C24(UnkStruct_ov22_0225A0E4 *param0, enum HeapID heapID, int param2, int param3);

void ov22_02255C90(UnkStruct_ov22_0225A0E4 *param0);

void ov22_02255CB8(UnkStruct_ov22_02255CB8 *param0, int param1, int param2, enum HeapID heapID);

void ov22_02255D0C(UnkStruct_ov22_02255CB8 *param0);

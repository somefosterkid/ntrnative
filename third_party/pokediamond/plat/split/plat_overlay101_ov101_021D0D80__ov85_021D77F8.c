#include "overlay101/ov101_021D0D80.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"

#include "struct_defs/struct_0203E348.h"

#include "overlay101/ov101_021D1A28.h"
#include "overlay101/ov101_021D59AC.h"
#include "overlay101/ov101_021D7E48.h"
#include "overlay101/struct_ov101_021D13C8.h"
#include "overlay101/struct_ov101_021D148C.h"
#include "overlay101/struct_ov101_021D1894.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "enums.h"
#include "font.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "overworld_anim_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "vram_transfer.h"

typedef struct {
    UnkStruct_0203E348 *unk_00;
    UnkStruct_ov101_021D13C8 *unk_04;
} UnkStruct_ov101_021D0F3C;

static void ov101_021D0F3C(UnkStruct_ov101_021D0F3C *param0, UnkStruct_ov101_021D13C8 *param1);
static UnkStruct_ov101_021D13C8 *ov101_021D0F6C(UnkStruct_0203E348 *param0);
static void ov101_021D0F94(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D0F9C(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D107C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D1098(void);
void ov101_021D10B8(BgConfig *param0);
static void ov101_021D11A4(BgConfig *param0);
static void ov101_021D11D0(void);
static void ov101_021D121C(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D150C(void);
static void ov101_021D1544(void);
static void ov101_021D1550(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D15A4(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D15BC(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D1868(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D186C(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D1884(UnkStruct_ov101_021D13C8 *param0);
static int ov101_021D18B4(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D18C0(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D18E4(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D18F4(SysTask *param0, void *param1);
static void ov101_021D197C(void *param0);
static void ov101_021D19BC(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D19D4(UnkStruct_ov101_021D13C8 *param0);
extern const WindowTemplate Unk_ov101_021D8588[1];
static void ov101_021D1458(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D0D80(ApplicationManager *appMan, int *param1);

int ov101_021D0E40(ApplicationManager *appMan, int *param1);

int ov101_021D0EE4(ApplicationManager *appMan, int *param1);

void ov101_021D0F3C(UnkStruct_ov101_021D0F3C *param0, UnkStruct_ov101_021D13C8 *param1);

UnkStruct_ov101_021D13C8 *ov101_021D0F6C(UnkStruct_0203E348 *param0);

void ov101_021D0F94(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D0F9C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D107C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1098(void)
{
    GXBanks v0 = {
        GX_VRAM_BG_128_A,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_128_B,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_NONE,
        GX_VRAM_TEXPLTT_NONE
    };

    GXLayers_SetBanks(&v0);
}

void ov101_021D10B8(BgConfig *param0)
{
    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);

    {
        GraphicsModes v0 = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_2D,
        };

        SetAllGraphicsModes(&v0);
    }

    {
        BgTemplate v1 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x0000,
            .charBase = GX_BG_CHARBASE_0x04000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_0, &v1, 0);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_0);
        Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_79);
    }

    {
        BgTemplate v2 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x0800,
            .charBase = GX_BG_CHARBASE_0x0c000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_1, &v2, 0);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_1);
    }

    {
        BgTemplate v3 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x1000,
            .charBase = GX_BG_CHARBASE_0x14000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_2, &v3, 0);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_2);
    }

    {
        BgTemplate v4 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x1800,
            .charBase = GX_BG_CHARBASE_0x20000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_SUB_3, &v4, 0);
        Bg_ClearTilemap(param0, BG_LAYER_SUB_3);
    }
}

void ov101_021D11A4(BgConfig *param0);

void ov101_021D11D0(void);

void ov101_021D121C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D13C8(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1458(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D148C(UnkStruct_ov101_021D13C8 *param0, u32 param1);

void ov101_021D14E4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D150C(void);

void ov101_021D1544(void);

void ov101_021D1550(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D15A4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D15BC(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1868(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D186C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1884(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1894(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D1894 param1);

int ov101_021D18B4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D18C0(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D18E4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D18F4(SysTask *param0, void *param1);

void ov101_021D197C(void *param0);

void *ov101_021D1998(u32 param0);

void ov101_021D19BC(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D19D4(UnkStruct_ov101_021D13C8 *param0);

void *ov101_021D19E4(UnkStruct_ov101_021D13C8 *param0, u32 param1, int param2);

extern const WindowTemplate Unk_ov101_021D8588[1];

#include "overlay059/ov59_021D0D80.h"

#include <nitro.h>
#include <string.h>

#include "generated/trainer_score_events.h"

#include "struct_decls/struct_020961E8_decl.h"
#include "struct_defs/struct_0203DE34.h"
#include "struct_defs/struct_020961E8_t.h"
#include "struct_defs/struct_02096274.h"

#include "overlay059/ov59_021D2F88.h"
#include "overlay059/struct_ov59_021D109C.h"

#include "appearance.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "font.h"
#include "game_options.h"
#include "game_records.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "journal.h"
#include "math_util.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_020363E8.h"
#include "unk_02038ED4.h"
#include "unk_0205C22C.h"
#include "unk_020961E8.h"
#include "vram_transfer.h"
#include "wireless_manager.h"

void ov59_021D1100(void *param0);
void ov59_021D1128(void);
void ov59_021D1148(BgConfig *param0);
void ov59_021D1250(UnkStruct_020961E8 *param0, NARC *param1);
static void ov59_021D131C(UnkStruct_020961E8 *param0);
static void ov59_021D1354(BgConfig *param0);
static void ov59_021D1388(UnkStruct_020961E8 *param0, NARC *param1);
static void ov59_021D1474(void);
static void ov59_021D14A4(UnkStruct_020961E8 *param0, NARC *param1);
static void ov59_021D1598(UnkStruct_020961E8 *param0);
static void ov59_021D16A0(UnkStruct_020961E8 *param0, ApplicationManager *appMan);
static void ov59_021D17C8(UnkStruct_020961E8 *param0);
static void ov59_021D1994(UnkStruct_020961E8 *unused);
static void ov59_021D23B0(u16 *param0);
static BOOL ov59_021D2418(Window *param0, int unused, u32 param2, UnkStruct_020961E8 *param3);
static BOOL ov59_021D254C(UnkStruct_020961E8 *param0);
static void ov59_021D2628(UnkStruct_020961E8 *param0, int param1, int param2);
static int ov59_021D26B8(int param0);
static void ov59_021D26D8(UnkStruct_020961E8 *param0);
static int ov59_021D23FC(void);
static int ov59_021D2528(void);
static void ov59_021D2524(UnkStruct_020961E8 *unused);
static void ov59_021D1784(Window *param0, String *param1, int param2);
static void ov59_021D19B0(UnkStruct_020961E8 *param0, int param1);
static void ov59_021D26E8(UnkStruct_020961E8 *param0);
static void ov59_021D27FC(UnkStruct_020961E8 *param0, NARC *param1);
static void ov59_021D28A4(UnkStruct_020961E8 *param0);
static void ov59_021D2860(NNSG2dCharacterData *param0[2], NNSG2dPaletteData *param1[2], int param2, int param3, int param4);
static void ov59_021D109C(SysTask *sysTask, void *param1);
static int ov59_021D28D4(UnkStruct_020961E8 *param0);
static void ov59_021D28D8(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D292C(UnkStruct_020961E8 *param0, int param1);
static void ov59_021D1864(UnkStruct_020961E8 *param0);
static int ov59_021D17F8(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1838(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1D14(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1D70(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1DA0(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1C64(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1C34(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1A14(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1A44(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1B74(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1B8C(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1C14(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1E98(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1EB8(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1EF4(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1F24(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1FD0(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D2044(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D2064(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D20A4(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D20D0(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D19C0(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D20F4(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D2190(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D2154(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1998(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D19E4(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1DC8(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1E0C(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D1E7C(UnkStruct_020961E8 *param0, int param1);
static int ov59_021D2020(UnkStruct_020961E8 *param0, int param1);

extern int (*Unk_ov59_021D3480[31])(UnkStruct_020961E8 *, int);

int ov59_021D0D80(ApplicationManager *appMan, int *param1);

int ov59_021D0F00(ApplicationManager *appMan, int *param1);

int ov59_021D0FF4(ApplicationManager *appMan, int *unused);

extern const u8 Unk_ov59_021D329A[5][2];

void ov59_021D109C(SysTask *sysTask, void *param1);

void ov59_021D1100(void *param0);

void ov59_021D1128(void)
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

void ov59_021D1148(BgConfig *param0)
{
    GraphicsModes v0 = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_2D,
    };

    SetAllGraphicsModes(&v0);

    BgTemplate v1 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(param0, BG_LAYER_SUB_0, &v1, 0);
    Bg_ClearTilemap(param0, BG_LAYER_SUB_0);

    BgTemplate v2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(param0, BG_LAYER_SUB_1, &v2, 0);
    Bg_ClearTilemap(param0, BG_LAYER_SUB_1);

    BgTemplate v3 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xd800,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(param0, BG_LAYER_SUB_2, &v3, 0);

    BgTemplate v4 = {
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

    Bg_InitFromTemplate(param0, BG_LAYER_MAIN_0, &v4, 0);
    Bg_ClearTilemap(param0, BG_LAYER_MAIN_0);

    BgTemplate v5 = {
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
    };

    Bg_InitFromTemplate(param0, BG_LAYER_MAIN_1, &v5, 0);

    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_51);
    Bg_ClearTilesRange(4, 32, 0, HEAP_ID_51);
}

void ov59_021D1250(UnkStruct_020961E8 *param0, NARC *param1);

void ov59_021D131C(UnkStruct_020961E8 *param0);

void ov59_021D1354(BgConfig *param0);

void ov59_021D1388(UnkStruct_020961E8 *param0, NARC *param1);

void ov59_021D1474(void);

void ov59_021D14A4(UnkStruct_020961E8 *param0, NARC *param1);

extern const u16 Unk_ov59_021D32C4[6][2];

void ov59_021D1598(UnkStruct_020961E8 *param0);

void ov59_021D16A0(UnkStruct_020961E8 *param0, ApplicationManager *appMan);

void ov59_021D1784(Window *param0, String *param1, int param2);

void ov59_021D17C8(UnkStruct_020961E8 *param0);

int ov59_021D17F8(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1838(UnkStruct_020961E8 *param0, int param1);

void ov59_021D1864(UnkStruct_020961E8 *param0);

void ov59_021D1994(UnkStruct_020961E8 *unused);

int ov59_021D1998(UnkStruct_020961E8 *param0, int param1);

void ov59_021D19B0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D19C0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D19E4(UnkStruct_020961E8 *param0, int param1);

extern const WindowTemplate Unk_ov59_021D3288;

int ov59_021D1A14(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1A44(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1B74(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1B8C(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1C14(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1C34(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1C64(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1D14(UnkStruct_020961E8 *param0, int param1);

void ov59_021D1D40(UnkStruct_020961E8 *param0);

int ov59_021D1D70(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1DA0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1DC8(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1E0C(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1E7C(UnkStruct_020961E8 *param0, const int param1);

int ov59_021D1E98(UnkStruct_020961E8 *param0, const int param1);

int ov59_021D1EB8(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1EF4(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1F24(UnkStruct_020961E8 *param0, int param1);

int ov59_021D1FD0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2020(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2044(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2064(UnkStruct_020961E8 *param0, int param1);

int ov59_021D20A4(UnkStruct_020961E8 *param0, int param1);

int ov59_021D20D0(UnkStruct_020961E8 *param0, int param1);

int ov59_021D20F4(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2154(UnkStruct_020961E8 *param0, int param1);

int ov59_021D2190(UnkStruct_020961E8 *param0, int param1);

void ov59_021D2204(UnkStruct_020961E8 *param0, int param1, u8 param2);

void ov59_021D22EC(UnkStruct_020961E8 *param0, int param1, u8 param2);

void ov59_021D23B0(u16 *param0);

int ov59_021D23FC(void);

BOOL ov59_021D2418(Window *param0, int unused, u32 param2, UnkStruct_020961E8 *param3);

void ov59_021D2524(UnkStruct_020961E8 *unused);

int ov59_021D2528(void);

int ov59_021D2544(void);

BOOL ov59_021D254C(UnkStruct_020961E8 *param0);

void ov59_021D2628(UnkStruct_020961E8 *param0, int param1, int param2);

int ov59_021D26B8(int param0);

void ov59_021D26D8(UnkStruct_020961E8 *param0);

void ov59_021D26E8(UnkStruct_020961E8 *param0);

void ov59_021D27FC(UnkStruct_020961E8 *param0, NARC *param1);

extern const u16 Unk_ov59_021D3290[5];

void ov59_021D2860(NNSG2dCharacterData *param0[2], NNSG2dPaletteData *param1[2], int param2, int param3, int param4);

void ov59_021D28A4(UnkStruct_020961E8 *param0);

int ov59_021D28D4(UnkStruct_020961E8 *param0);

void ov59_021D28D8(UnkStruct_020961E8 *param0, int param1);

int ov59_021D292C(UnkStruct_020961E8 *param0, int param1);

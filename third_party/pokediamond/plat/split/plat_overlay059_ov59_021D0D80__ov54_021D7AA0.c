#include "pch/global_pch.h"
#define Font_LoadScreenIndicatorsPalette LoadFontPal1
#define Graphics_LoadPalette GfGfxLoader_GXLoadPal
#define Graphics_LoadTilemapToBgLayer GfGfxLoader_LoadScrnData
#define Graphics_LoadTilesToBgLayer GfGfxLoader_LoadCharData
#define LoadMessageBoxGraphics sub_0200CD68
#define LoadStandardWindowGraphics LoadUserFrameGfx1
#define Options_Frame Options_GetFrame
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
void ov59_021D1250(UnkStruct_020961E8 *param0);
void ov59_021D131C(UnkStruct_020961E8 *param0);
void ov59_021D1354(BgConfig *param0);
void ov54_021D7AA0(UnkStruct_020961E8 *param0);
void ov59_021D1474(void);
void ov54_021D7BBC(UnkStruct_020961E8 *param0);
void ov54_021D7CAC(UnkStruct_020961E8 *param0);
void ov59_021D16A0(UnkStruct_020961E8 *param0, ApplicationManager *appMan);
void ov59_021D17C8(UnkStruct_020961E8 *param0);
void ov59_021D1994(UnkStruct_020961E8 *unused);
void ov59_021D23B0(u16 *param0);
BOOL ov59_021D2418(Window *param0, int unused, u32 param2, UnkStruct_020961E8 *param3);
BOOL ov59_021D254C(UnkStruct_020961E8 *param0);
void ov59_021D2628(UnkStruct_020961E8 *param0, int param1, int param2);
int ov59_021D26B8(int param0);
void ov59_021D26D8(UnkStruct_020961E8 *param0);
int ov59_021D23FC(void);
int ov59_021D2528(void);
void ov59_021D2524(UnkStruct_020961E8 *unused);
void ov59_021D1784(Window *param0, String *param1, int param2);
void ov59_021D19B0(UnkStruct_020961E8 *param0, int param1);
void ov59_021D26E8(UnkStruct_020961E8 *param0);
void ov59_021D27FC(UnkStruct_020961E8 *param0);
void ov59_021D28A4(UnkStruct_020961E8 *param0);
void ov59_021D2860(NNSG2dCharacterData *param0[2], NNSG2dPaletteData *param1[2], int param2, int param3, int param4);
void ov59_021D109C(SysTask *sysTask, void *param1);
int ov59_021D28D4(UnkStruct_020961E8 *param0);
void ov59_021D28D8(UnkStruct_020961E8 *param0, int param1);
int ov59_021D292C(UnkStruct_020961E8 *param0, int param1);
void ov59_021D1864(UnkStruct_020961E8 *param0);
int ov59_021D17F8(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1838(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1D14(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1D70(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1DA0(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1C64(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1C34(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1A14(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1A44(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1B74(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1B8C(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1C14(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1E98(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1EB8(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1EF4(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1F24(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1FD0(UnkStruct_020961E8 *param0, int param1);
int ov59_021D2044(UnkStruct_020961E8 *param0, int param1);
int ov59_021D2064(UnkStruct_020961E8 *param0, int param1);
int ov59_021D20A4(UnkStruct_020961E8 *param0, int param1);
int ov59_021D20D0(UnkStruct_020961E8 *param0, int param1);
int ov59_021D19C0(UnkStruct_020961E8 *param0, int param1);
int ov59_021D20F4(UnkStruct_020961E8 *param0, int param1);
int ov59_021D2190(UnkStruct_020961E8 *param0, int param1);
int ov59_021D2154(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1998(UnkStruct_020961E8 *param0, int param1);
int ov59_021D19E4(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1DC8(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1E0C(UnkStruct_020961E8 *param0, int param1);
int ov59_021D1E7C(UnkStruct_020961E8 *param0, int param1);
int ov59_021D2020(UnkStruct_020961E8 *param0, int param1);

extern int (*Unk_ov59_021D3480[31])(UnkStruct_020961E8 *, int);

int ov54_021D74E0(ApplicationManager *appMan, int *param1);

int ov59_021D0F00(ApplicationManager *appMan, int *param1);

int ov59_021D0FF4(ApplicationManager *appMan, int *unused);

extern const u8 Unk_ov59_021D329A[5][2];

void ov59_021D109C(SysTask *sysTask, void *param1);

void ov59_021D1100(void *param0);

void ov59_021D1128(void);

void ov59_021D1148(BgConfig *param0);

void ov59_021D1250(UnkStruct_020961E8 *param0);

void ov59_021D131C(UnkStruct_020961E8 *param0);

void ov59_021D1354(BgConfig *param0);

void ov54_021D7AA0(UnkStruct_020961E8 *param0)
{
    BgConfig *bgConfig = param0->unk_00;

    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__RECORD, 0, 0, 0, 16 * 16 * 2, HEAP_ID_51);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__POKETCH, 12, 4, 0, 16 * 2, HEAP_ID_51);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(13), HEAP_ID_51);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_SUB_BG, PLTT_OFFSET(13), HEAP_ID_51);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, 10, bgConfig, 6, 0, 0, 1, HEAP_ID_51);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, 11, bgConfig, 6, 0, 0, 1, HEAP_ID_51);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__RECORD, 2, bgConfig, 1, 0, 32 * 8 * 0x20, 1, HEAP_ID_51);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__RECORD, 3, bgConfig, 1, 0, 32 * 24 * 2, 1, HEAP_ID_51);
    LoadMessageBoxGraphics(bgConfig, BG_LAYER_MAIN_0, 1, 10, Options_Frame(param0->unk_08->options), HEAP_ID_51);
    LoadStandardWindowGraphics(bgConfig, BG_LAYER_MAIN_0, 1 + (18 + 12), 11, 0, HEAP_ID_51);
}

void ov59_021D1474(void);

void ov54_021D7BBC(UnkStruct_020961E8 *param0);

extern const u16 Unk_ov59_021D32C4[6][2];

void ov54_021D7CAC(UnkStruct_020961E8 *param0);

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

void ov59_021D27FC(UnkStruct_020961E8 *param0);

extern const u16 Unk_ov59_021D3290[5];

void ov59_021D2860(NNSG2dCharacterData *param0[2], NNSG2dPaletteData *param1[2], int param2, int param3, int param4);

void ov59_021D28A4(UnkStruct_020961E8 *param0);

int ov59_021D28D4(UnkStruct_020961E8 *param0);

void ov59_021D28D8(UnkStruct_020961E8 *param0, int param1);

int ov59_021D292C(UnkStruct_020961E8 *param0, int param1);

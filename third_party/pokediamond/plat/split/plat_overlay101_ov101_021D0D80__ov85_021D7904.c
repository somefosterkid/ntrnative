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

void ov101_021D0F3C(UnkStruct_ov101_021D0F3C *param0, UnkStruct_ov101_021D13C8 *param1);
UnkStruct_ov101_021D13C8 *ov101_021D0F6C(UnkStruct_0203E348 *param0);
void ov101_021D0F94(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D0F9C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D107C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D1098(void);
void ov101_021D10B8(BgConfig *param0);
void ov101_021D11A4(BgConfig *param0);
void ov101_021D11D0(void);
void ov101_021D121C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D150C(void);
void ov101_021D1544(void);
void ov101_021D1550(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D15A4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D15BC(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D1868(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D186C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D1884(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D18B4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D18C0(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D18E4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D18F4(SysTask *param0, void *param1);
void ov101_021D197C(void *param0);
void ov101_021D19BC(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D19D4(UnkStruct_ov101_021D13C8 *param0);
extern const WindowTemplate Unk_ov101_021D8588[1];
void ov101_021D1458(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D0D80(ApplicationManager *appMan, int *param1);

int ov101_021D0E40(ApplicationManager *appMan, int *param1);

int ov101_021D0EE4(ApplicationManager *appMan, int *param1);

void ov101_021D0F3C(UnkStruct_ov101_021D0F3C *param0, UnkStruct_ov101_021D13C8 *param1);

UnkStruct_ov101_021D13C8 *ov101_021D0F6C(UnkStruct_0203E348 *param0);

void ov101_021D0F94(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D0F9C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D107C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1098(void);

void ov101_021D10B8(BgConfig *param0);

void ov101_021D11A4(BgConfig *param0)
{
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_0);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_2);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_SUB_3);
    Heap_Free(param0);
}

void ov101_021D11D0(void)
{
    GX_SetVisibleWnd(GX_WNDMASK_W0);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
    G2_SetWnd0Position(0, 0, 255, 255);
}

void ov101_021D121C(UnkStruct_ov101_021D13C8 *param0)
{
    void *v0 = ov101_021D19E4(param0, 3, 0);

    NNS_G2dGetUnpackedPaletteData(v0, &param0->unk_448);
    Bg_LoadPalette(BG_LAYER_MAIN_1, param0->unk_448->pRawData, PALETTE_SIZE_BYTES * 13, 32 * 0);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 0, 0);
    NNS_G2dGetUnpackedCharacterData(v0, &param0->unk_444);
    Bg_LoadTiles(param0->unk_43C, 1, param0->unk_444->pRawData, param0->unk_444->szByte, 32 * 0);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 1, 0);
    NNS_G2dGetUnpackedScreenData(v0, &param0->unk_440);
    Bg_LoadTilemapBuffer(param0->unk_43C, 1, (void *)param0->unk_440->rawData, param0->unk_440->szByte);
    Bg_CopyTilemapBufferToVRAM(param0->unk_43C, 1);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 8, 0);
    NNS_G2dGetUnpackedCharacterData(v0, &param0->unk_444);
    Bg_LoadTiles(param0->unk_43C, 2, param0->unk_444->pRawData, param0->unk_444->szByte, 32 * 0);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 9, 0);
    NNS_G2dGetUnpackedScreenData(v0, &param0->unk_440);
    Bg_LoadTilemapBuffer(param0->unk_43C, 2, (void *)param0->unk_440->rawData, param0->unk_440->szByte);
    Bg_CopyTilemapBufferToVRAM(param0->unk_43C, 2);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 3, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &param0->unk_448);
    Bg_LoadPalette(BG_LAYER_SUB_3, param0->unk_448->pRawData, PALETTE_SIZE_BYTES * 13, 32 * 0);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 2, 0);
    NNS_G2dGetUnpackedCharacterData(v0, &param0->unk_444);
    Bg_LoadTiles(param0->unk_43C, 7, param0->unk_444->pRawData, param0->unk_444->szByte, 0);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 4, 0);
    NNS_G2dGetUnpackedScreenData(v0, &param0->unk_440);
    Bg_LoadTilemapBuffer(param0->unk_43C, 7, (void *)param0->unk_440->rawData, param0->unk_440->szByte);
    Bg_CopyTilemapBufferToVRAM(param0->unk_43C, 7);
    Heap_Free(v0);
}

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

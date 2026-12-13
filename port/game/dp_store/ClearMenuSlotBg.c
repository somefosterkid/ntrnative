/* ClearMenuSlotBg: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
// the D/P link names (what each piece's names header does in the decomp)
#define Bg_FillTilemapRect FillBgTilemapRect
#define Bg_ScheduleTilemapTransfer ScheduleBgTilemapBufferTransfer
#define PaletteData_LoadBuffer PaletteData_LoadPalette
#define sClearMenuSlotTileOffsets ov11_0225F6C0
#define sClearMenuSlotTilemapRects ov11_0225F71C

#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "bg_window.h"
#include "constants/graphics.h"
#include "palette.h"

extern const s16 sClearMenuSlotTileOffsets[4];
extern const SubscreenTilemapRect sClearMenuSlotTilemapRects[4];
void ApplyMoveSlotTilemap(BattleSubscreen *btlSubscreen, const s16 *tileOffsets, const SubscreenTilemapRect *tilemapRect, int srcBufIndex, int offsetIndex);

void ClearMenuSlotBg(BattleSubscreen *btlSubscreen, int slotIndex)
{
    const u8 plttSlots[] = { 6, 0xc, 0xd, 5 };
    BgConfig *bgConfig = BattleSystem_GetBgConfig(btlSubscreen->battleSys);
    PaletteData *paletteData = BattleSystem_GetPaletteData(btlSubscreen->battleSys);

    ApplyMoveSlotTilemap(btlSubscreen, &sClearMenuSlotTileOffsets[slotIndex], &sClearMenuSlotTilemapRects[slotIndex], 4, 0);

    PaletteData_LoadBuffer(paletteData, &btlSubscreen->subscreenPaletteBuf[0xe * 16], PLTTBUF_SUB_BG, PLTT_DEST(plttSlots[slotIndex]), PALETTE_SIZE_BYTES);
    Bg_ScheduleTilemapTransfer(bgConfig, 4);
    Bg_FillTilemapRect(bgConfig, 5, 0x6000 / 0x20 - 1, sClearMenuSlotTilemapRects[slotIndex].left, sClearMenuSlotTilemapRects[slotIndex].top, sClearMenuSlotTilemapRects[slotIndex].right - sClearMenuSlotTilemapRects[slotIndex].left + 1, sClearMenuSlotTilemapRects[slotIndex].bottom - sClearMenuSlotTilemapRects[slotIndex].top + 1, 17);
    Bg_ScheduleTilemapTransfer(bgConfig, 5);
}

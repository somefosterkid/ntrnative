/* ov55_021D86D4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hv1), matched to the D/P asm by tools/dp/dpmatch.py */
// the D/P link names (what each piece's names header does in the decomp)
#define Bg_CopyTilemapBufferToVRAM BgCommitTilemapBufferToVram
#define Bg_GetTilemapBuffer GetBgTilemapBuffer

#include "../notwin/ov55_021D868C.h"
#include "bg_window.h"
#include "struct_defs/wi_fi_list.h"
#include "wifi_list.h"

u32 sub_0202822C(WiFiList *wifiList, int friendIdx, int field);

void ov55_021D86D4(UnkStruct_ov55_021D868C *param0)
{
    UnkStruct_ov55_021DA298_Rect cursorRect = ov55_021DA298.cursorRect;
    UnkStruct_ov55_021DA298_Rect iconRect = ov55_021DA298.iconRect;
    u16 *tilemap = Bg_GetTilemapBuffer(param0->bgConfig, 1);
    int cursorSel = param0->cursor % 8;
    u32 page = (u32)param0->cursor >> 3;
    WiFiList *wifiList = SaveData_GetWiFiList(param0->saveData);
    UnkStruct_ov55_021DA298_Tiles emptyTiles = ov55_021DA298.emptyTiles;
    UnkStruct_ov55_021DA298_Tiles friendTiles = ov55_021DA298.friendTiles;
    int i, j, x, y, palette, pos;
    const u16 *tiles;
    u32 status;

    for (i = 0; i < 8; i++) {
        status = sub_0202822C(wifiList, (&param0->friendSlots[page * 8])[i] - 1, 8);

        if ((&param0->friendSlots[page * 8])[i] != 0 && status != 2) {
            tiles = friendTiles.tiles;
        } else {
            tiles = emptyTiles.tiles;
        }

        for (y = iconRect.y; y < iconRect.y + iconRect.height; y++) {
            pos = y * 32 + iconRect.x;

            for (x = 0; x < iconRect.width; x++, pos++) {
                tilemap[pos] = *tiles++;
            }
        }

        iconRect.y += 4;

        if (i == 3) {
            iconRect.y = 5;
            iconRect.x = 0x11;
        }
    }

    for (i = 0; i < 4; i++) {
        if (i == page) {
            palette = 2;
        } else {
            palette = 0x16;
        }

        pos = 0x17 + i * 2 + 0x20;
        tilemap[pos] = (tilemap[pos] & 0xFC00) + palette;
    }

    if (param0->unk_3CB != 0) {
        cursorSel = 8;
    }

    for (i = 0; i < 9; i++) {
        if (cursorSel == i) {
            palette = 0x1000;
        } else {
            palette = 0;
        }

        for (y = cursorRect.y; y < cursorRect.y + cursorRect.height; y++) {
            pos = y * 32 + cursorRect.x;

            for (x = 0; x < cursorRect.width; x++) {
                tilemap[pos + x] = (tilemap[pos + x] & 0xFFF) + palette;
            }
        }

        cursorRect.y += 4;

        if (i == 3) {
            cursorRect.y = 4;
            cursorRect.x = 0x10;
        }

        if (i == 7) {
            cursorRect.y = 0x14;
            cursorRect.x = 9;
        }
    }

    Bg_CopyTilemapBufferToVRAM(param0->bgConfig, 1);
}

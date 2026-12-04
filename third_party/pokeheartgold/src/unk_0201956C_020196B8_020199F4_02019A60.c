#include "global.h"

#include "bg_window.h"
#include "filesystem.h"
#include "gf_gfx_loader.h"
#include "heap.h"
#include "unk_0201956C.h"

void sub_02019A60(UnkStruct_0201956C *frames, int a1, Window *window);

void sub_02019A60(UnkStruct_0201956C *frames, int a1, Window *window) {
    BGWinFrameEntry *entry = &frames->entries[a1];
    u16 *buffer = entry->screen;
    int tilesW = entry->width;
    u16 base = window->baseTile;
    int palette = (window->paletteNum & 0xf) << 12;
    u16 row, col;
    for (row = 0; row < window->height; row++) {
        if (window->tilemapTop + row >= frames->entries[a1].height) {
            break;
        }
        for (col = 0; col < window->width; col++) {
            if (window->tilemapLeft + col >= frames->entries[a1].width) {
                break;
            }
            buffer[col + (window->tilemapLeft + (window->tilemapTop + row) * tilesW)] = palette + (base + col);
        }
        base += window->width;
    }
}

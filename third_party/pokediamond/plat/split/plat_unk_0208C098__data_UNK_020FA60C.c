#include "unk_0208C098.h"

#include <nitro.h>
#include <string.h>

#include "bg_window.h"
#include "heap.h"
#include "narc.h"
#include "screen_fade.h"
#include "system.h"

__attribute__((aligned(4))) const u16 Unk_020F4030[] = {
    0x20,
    0x80,
    0x200,
    0x800,
    0x40,
    0x80,
    0x100,
    0x400,
    0x40,
    0x80,
    0x100,
    0x400
};

int sub_0208C098(int param0);

u32 sub_0208C0A4(u32 param0, u32 param1);

u8 App_PixelCount(u32 cur, u32 max, u8 maxPixels);

u8 App_BarColor(u32 cur, u32 max);

u8 HealthBar_Color(u16 curHP, u16 maxHP, u32 barSize);

void App_StartScreenFade(u8 fadeOut, enum HeapID heapID);

u8 sub_0208C15C(s16 *param0, u16 param1);

void App_LoadGraphicMember(BgConfig *bgConfig, enum HeapID heapID, NARC *narc, int unused, int memberIndex, int bgLayer, enum GraphicMemberType memberType, u16 memberSize, u16 offset);

void *App_LoadScreenData(NARC *narc, enum NarcID unused, int memberIdx, NNSG2dScreenData **dst, enum HeapID heapID);

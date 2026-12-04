#include "global.h"

#include "bg_window.h"
#include "overlay_33.h"
#include "overlay_33_ov33work.h"

extern const Ov33Config ov33_0225DA50[2];

void ov33_0225D9D4(Ov33Work *arg0, u8 palette) {
    const Ov33Config *v0;
    v0 = &ov33_0225DA50[arg0->count - 1];
    BgTilemapRectChangePalette(arg0->bgConfig, 5U, v0->unk8, (u8)(v0->unk9 + ((v0->unkA + 6) * (s32)arg0->touchedHitbox)), 0x20U, 6U, (u8)palette);
    ScheduleBgTilemapBufferTransfer(arg0->bgConfig, 5U);
}

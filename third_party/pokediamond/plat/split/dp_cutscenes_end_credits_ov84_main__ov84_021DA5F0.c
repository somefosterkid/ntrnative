#include "../notwin/ov84_end_credits.h"

void ov84_021DA5F0(SysTask *task, void *data)
{
    DpEndCreditsPaletteCycle *cycle = data;

    if (++cycle->timer > cycle->interval) {
        int offset = (cycle->rows[cycle->index] - 4) * 16;

        if (cycle->subScreen == 0) {
            GX_LoadBGPltt(&cycle->palette[offset], 0x140, 0x20);
        } else {
            GXS_LoadBGPltt(&cycle->palette[offset], 0x180, 0x20);
        }

        if (++cycle->index >= cycle->count) {
            cycle->index = 0;
        }

        cycle->timer = 0;
    }
}

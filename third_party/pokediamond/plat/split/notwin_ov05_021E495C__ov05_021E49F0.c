#include <nitro.h>

#include "sys_task.h"

typedef struct {
    u8 x1;
    u8 x2;
    u8 y1;
    u8 y2;
    u8 useWnd1;
} EncounterWindowRect;

void ov05_021E4A64(SysTask *task, void *param);

void ov05_021E49F0(fx32 centerY, u8 bottomY, fx32 scale, int height, int unused, EncounterWindowRect *rect)
{
    rect->x1 = 0;
    rect->x2 = 255;
    rect->y1 = (centerY >> FX32_SHIFT) - ((FX_Mul(height << FX32_SHIFT, scale) >> FX32_SHIFT) / 2);
    rect->y2 = bottomY;

    SysTask_ExecuteAfterVBlank(ov05_021E4A64, rect, 1024);
}

void ov05_021E4A64(SysTask *task, void *param);

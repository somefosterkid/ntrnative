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

void ov05_021E49F0(fx32 centerY, u8 bottomY, fx32 scale, int height, int unused, EncounterWindowRect *rect);

void ov05_021E4A64(SysTask *task, void *param)
{
    EncounterWindowRect *rect = param;

    if (rect->useWnd1 == FALSE) {
        G2_SetWnd0Position(rect->x1, rect->y1, rect->x2, rect->y2);
    } else {
        G2_SetWnd1Position(rect->x1, rect->y1, rect->x2, rect->y2);
    }

    SysTask_Done(task);
}

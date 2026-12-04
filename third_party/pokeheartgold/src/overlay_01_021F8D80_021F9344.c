#include "global.h"

typedef struct LocalMapObject LocalMapObject;
u32 MapObject_GetFlagsBitsMask(const LocalMapObject *mapObj, u32 flag);
BOOL MapObject_CheckMovementPaused(const LocalMapObject *mapObj);
BOOL MapObject_CheckFlag4(const LocalMapObject *mapObj);

int ov01_021F9344(const LocalMapObject *param0);

int ov01_021F9344(const LocalMapObject *param0) {
    if (MapObject_CheckMovementPaused(param0) == 1) {
        if (MapObject_CheckFlag4(param0) == 0) {
            return 1;
        }
    }

    if (MapObject_GetFlagsBitsMask(param0, (1 << 8))) {
        return 1;
    }

    return 0;
}

#ifndef LAYER_OBJECT_EVENT_H
#define LAYER_OBJECT_EVENT_H

#include <nitro/types.h>

typedef struct ObjectEvent {
    union { u16 localID; u16 id; };
    union { u16 graphicsID; u16 spriteId; };
    union { u16 movementType; u16 movement; };
    union { u16 trainerType; u16 type; };
    union { u16 hiddenFlag; u16 eventFlag; };
    union { u16 script; u16 scriptId; };
    union { s16 dir; s16 facingDirection; };
    union { u16 data[3]; u16 param[3]; };
    union { s16 movementRangeX; s16 xRange; };
    union { s16 movementRangeZ; s16 yRange; };
    u16 x;
    u16 z;
    s32 y;
} ObjectEvent;

#endif // LAYER_OBJECT_EVENT_H

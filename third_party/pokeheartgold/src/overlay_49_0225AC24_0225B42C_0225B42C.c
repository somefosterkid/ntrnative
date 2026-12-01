#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "message_format.h"
#include "pm_string.h"
#include "sprite.h"
#include "sys_task.h"
#include "unk_0200A090.h"

typedef struct ChooseStarterRotation {
    fx32 verticalOffset;
    fx32 verticalOffsetMultiplier;
    int frameCountMax;
    int frameCount;
} ChooseStarterRotation;

typedef struct ChooseStarterCursor {
    Sprite *sprite;
    SpriteResource *resources[6];
    VecFx32 position;
    SysTask *movementTask;
    ChooseStarterRotation starterRotation;
} ChooseStarterCursor;

void ov49_0225B42C(MessageFormat **msgFmt, u32 idx, u16 wordno);

void ov49_0225B42C(MessageFormat **msgFmt, u32 idx, u16 wordno) {
    BufferECWord(*msgFmt, idx, wordno);
}

void ov49_0225B438(MessageFormat **msgFmt);

void ov49_0225B438(MessageFormat **msgFmt) {
    MessageFormat_ResetBuffers(*msgFmt);
}

#ifndef LAYER_CAMERA_POSITION_HISTORY_H
#define LAYER_CAMERA_POSITION_HISTORY_H

#include <nitro/types.h>

typedef struct CameraPositionHistory {
    union { int historySize; s32 count; };
    union { int currentHistoryIndex; s32 readIdx; };
    union { int nextHistoryIndex; s32 writeIdx; };
    union { int delay; s32 writeIdxInit; };
    union { BOOL delayReached; BOOL overrideEnabled; };
    union { BOOL delayX; BOOL enableUpdateX; };
    union { BOOL delayY; BOOL enableUpdateY; };
    union { BOOL delayZ; BOOL enableUpdateZ; };
    union { VecFx32 *positions; VecFx32 *vecs; };
} CameraPositionHistory;
typedef CameraPositionHistory CameraHistory;   // D/P name

#endif // LAYER_CAMERA_POSITION_HISTORY_H

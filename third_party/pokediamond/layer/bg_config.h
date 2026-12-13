#ifndef LAYER_BG_CONFIG_H
#define LAYER_BG_CONFIG_H

#include <nitro/types.h>

typedef struct BgConfig {
    enum HeapID heapID;
    u16 scrollScheduled;
    u16 bufferTransferScheduled;
    Background bgs[8];
} BgConfig;

#endif // LAYER_BG_CONFIG_H

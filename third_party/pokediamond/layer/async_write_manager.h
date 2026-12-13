#ifndef LAYER_ASYNC_WRITE_MANAGER_H
#define LAYER_ASYNC_WRITE_MANAGER_H

#include <nitro/types.h>

struct AsyncWriteManager {
    int rollbackCounter;
    int unk_4;
    int curSector;
    int numSectors;
    int lockId;
    u32 state;
    u32 count;
    u32 unk_1C[2]; // differes from HG
};

#endif // LAYER_ASYNC_WRITE_MANAGER_H

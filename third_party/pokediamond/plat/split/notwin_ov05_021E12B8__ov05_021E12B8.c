#include <nitro.h>
#include <string.h>

#include "buffer_manager.h"

typedef struct UnkStruct_ov05_021E12B8 {
    u8 unk_00[0x1C];
    BufferManager *unk_1C[2];
} UnkStruct_ov05_021E12B8;

void ov05_021E12B8(UnkStruct_ov05_021E12B8 *param0)
{
    int i;

    for (i = 0; i < 2; i++) {
        const void *v0 = BufferManager_GetReadBuffer(param0->unk_1C[i]);
        memcpy(BufferManager_GetWriteBuffer(param0->unk_1C[i]), v0, 192 * sizeof(u16));
    }
}

#include "global.h"
#include "voice_chat.h"




void ov00_021E77CC(void **allocStartPtr, void **alignedPtr, int size, enum HeapID heapID);

BOOL ov00_021E77A4(int id, void *buffer, int size);

BOOL ov00_021E77A4(int id, void *buffer, int size) {
    if (_0221A684.manager == NULL) {
        return FALSE;
    }

    if (VCT_HandleData(id, buffer, size)) {
        return TRUE;
    }

    return FALSE;
}

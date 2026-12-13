#include <nitro.h>
#include <string.h>

#include "heap.h"

typedef struct UnkStruct_ov05_021DCD68 {
    int unk_00;
    u8 unk_04[0xC];
    void *unk_10;
} UnkStruct_ov05_021DCD68;

BOOL ov05_021DCD68(UnkStruct_ov05_021DCD68 *param0)
{
    if (param0->unk_00 != -1) {
        if (param0->unk_10 != NULL) {
            return TRUE;
        }

        param0->unk_10 = Heap_Alloc(HEAP_ID_FIELD1, 100);

        if (param0->unk_10 == NULL) {
            return FALSE;
        }

        memset(param0->unk_10, 0, 100);
    }

    return TRUE;
}

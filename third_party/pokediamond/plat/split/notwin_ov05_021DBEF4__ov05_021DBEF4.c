#include <nitro.h>

#include "heap.h"

#include "../notwin/ov05_021DBF50.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u32 ov05_021FD290[11] __asm__("dp_notwin_ov05_021DBEF4_ov05_021FD290");
#else
extern const u32 ov05_021FD290[11];
#endif

int ov05_021DBF50(UnkStruct_ov05_021DBEF4 *param0, u32 param1, u32 param2, int param3);

UnkStruct_ov05_021DBEF4 *ov05_021DBEF4(void)
{
    int i;
    UnkStruct_ov05_021DBEF4 *v0 = Heap_Alloc(4, sizeof(UnkStruct_ov05_021DBEF4));

    if (v0 != NULL) {
        for (i = 0; i < 11; i++) {
            v0->entries[i].unk_14 = 0;
            v0->entries[i].unk_16 = 0;
            v0->entries[i].unk_00 = 0;
            v0->entries[i].unk_08 = NULL;
            v0->entries[i].unk_10 = NULL;
            v0->entries[i].unk_0C = NULL;
        }
    }

    return v0;
}

int ov05_021DBF20(UnkStruct_ov05_021DBEF4 *param0, u32 param1)
{
    int i, count = 0;

    for (i = 0; i < 11; i++) {
        if (ov05_021DBF50(param0, param1, ov05_021FD290[i], i) >= 0) {
            count++;
        }
    }

    return count;
}

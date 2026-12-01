#include "global.h"

#include "billboard.h"

BillboardList *sub_0202391C(void);

// Asm-only on the DS (asm/unk_02023694_0202391C.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
// First BillboardList of the global pool that is not active.
BillboardList *sub_0202391C(void) {
    s32 i;

    for (i = 0; i < _021D2208.count; i++) {
        if (_021D2208.lists[i].active == 0) {
            return &_021D2208.lists[i];
        }
    }
    return NULL;
}
#endif

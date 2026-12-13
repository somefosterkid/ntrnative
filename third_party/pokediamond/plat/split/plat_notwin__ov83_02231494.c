/* ov83_02231494: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "network_icon.h"
#include "unk_02033200.h"

#include "../notwin/ov83_02231440.h"

extern UnkStruct_ov83_02231494 ov83_0223B888;

void ov83_02231494(void) {
    WirelessDriver_Shutdown();
    Heap_Free(ov83_0223B888.unk_08);
    NetworkIcon_Destroy();
    ov83_0223B888.unk_08 = NULL;
}

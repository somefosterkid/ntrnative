/* TVBroadcast_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/mi/memory.h"

void TVBroadcast_Init(void *arg0) {
    MIi_CpuClearFast(0U, arg0, 0xB88U);
}

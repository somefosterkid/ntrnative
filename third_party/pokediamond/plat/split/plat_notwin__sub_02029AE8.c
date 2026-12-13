/* WiFiHistory_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "nitro/mi/memory.h"

void WiFiHistory_Init(Bag *bag) {
    MIi_CpuClear32(0U, bag, 0xFF8U);
}

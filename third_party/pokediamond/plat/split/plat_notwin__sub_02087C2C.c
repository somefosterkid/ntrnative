/* sub_02087C2C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"

int *sub_02087C2C(enum HeapID heapID) {
    return LoadMemberFromNARC(NARC_INDEX_APPLICATION__ZUKANLIST__ZKN_DATA__ZUKAN_DATA, 1U, 0, heapID, 0);
}

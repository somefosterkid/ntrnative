/* sub_02087C40: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"

void sub_02087C40(short **trainerPos, short **pokemonPos, enum HeapID heapID) {
    *trainerPos = LoadMemberFromNARC(NARC_INDEX_APPLICATION__ZUKANLIST__ZKN_DATA__ZUKAN_DATA, 9U, 0, heapID, 0);
    *pokemonPos = LoadMemberFromNARC(NARC_INDEX_APPLICATION__ZUKANLIST__ZKN_DATA__ZUKAN_DATA, 0xAU, 0, heapID, 0);
}

/* sub_02087CA0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"

void sub_02087CA0(short **trainerScale, short **pokemonScale, enum HeapID heapID) {
    *trainerScale = LoadMemberFromNARC(NARC_INDEX_APPLICATION__ZUKANLIST__ZKN_DATA__ZUKAN_DATA, 5U, 0, heapID, 0);
    *pokemonScale = LoadMemberFromNARC(NARC_INDEX_APPLICATION__ZUKANLIST__ZKN_DATA__ZUKAN_DATA, 6U, 0, heapID, 0);
}

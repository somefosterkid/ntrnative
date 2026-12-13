/* ov16_021DBC48: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "global/assert.h"
#include "string_gf.h"

void ov16_021DBCE0(int species, int language, int *dexNum, int *languageIndexUnguarded, int *index);
String *LoadMessage(int bankID, int entryID, enum HeapID heapID);

String *ov16_021DBC48(int species, int language, int entryOffset, enum HeapID heapID)
{
    int dexNum;
    int languageIndex_unguarded;
    int index;
    int bankID;

    ov16_021DBCE0(species, language, &dexNum, &languageIndex_unguarded, &index);

    if (index == 6) {
        GF_ASSERT(entryOffset < 1);
        index = species + entryOffset;
#ifdef DIAMOND
        bankID = 0x267;
#else
        bankID = 0x268;
#endif
    } else {
        GF_ASSERT(entryOffset < 1);
        index = index + entryOffset + 6 * dexNum;
        bankID = 0x269;
    }

    return LoadMessage(bankID, index, heapID);
}

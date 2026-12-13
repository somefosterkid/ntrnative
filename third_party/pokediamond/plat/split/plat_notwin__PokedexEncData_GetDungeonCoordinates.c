/* PokedexEncData_GetDungeonCoordinates: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "graphics.h"

void *PokedexEncData_GetDungeonCoordinates(enum HeapID heapID, u32 *count)
{
    u32 size;
#ifdef DIAMOND
    void *data = LoadMemberFromNARC_OutFileSize(0x8b, 0, 0, heapID, 0, &size);
#else
    void *data = LoadMemberFromNARC_OutFileSize(0x8c, 0, 0, heapID, 0, &size);
#endif

    if (count) {
        *count = size / 4;
    }

    return data;
}

/* ov16_021DBE0C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "graphics.h"

void *ov16_021DBE0C(enum HeapID heapID, u32 *count)
{
    u32 size;
#ifdef DIAMOND
    void *data = LoadMemberFromNARC_OutFileSize(0x8b, 2, 0, heapID, 0, &size);
#else
    void *data = LoadMemberFromNARC_OutFileSize(0x8c, 2, 0, heapID, 0, &size);
#endif

    if (count) {
        *count = size / 36;
    }

    return data;
}

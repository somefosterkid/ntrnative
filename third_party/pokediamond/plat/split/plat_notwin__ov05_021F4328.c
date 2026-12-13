/* D/P BDHC: no Platinum/HGSS twin (D/P BDHC is the older triangle/grid format); types: notwin/ov05_bdhc.h */
#include "constants/heap.h"

#include "heap.h"
#include "notwin/ov05_bdhc.h"

BDHC *BDHC_New(void)
{
    BDHC *bdhc = Heap_Alloc(HEAP_ID_FIELD1, sizeof(BDHC));

    bdhc->points = NULL;
    bdhc->normals = NULL;
    bdhc->plates = NULL;
    bdhc->grid = NULL;
    bdhc->gridCells = NULL;
    bdhc->strips = NULL;
    bdhc->accessList = NULL;

    return bdhc;
}

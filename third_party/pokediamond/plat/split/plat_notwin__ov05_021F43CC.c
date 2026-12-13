/* D/P BDHC: no Platinum/HGSS twin (D/P BDHC is the older triangle/grid format); types: notwin/ov05_bdhc.h */
#include "notwin/ov05_bdhc.h"

void ov05_021F43CC(BDHC *bdhc)
{
    if (bdhc != NULL) {
        bdhc->loaded = FALSE;
        bdhc->points = NULL;
        bdhc->normals = NULL;
        bdhc->plates = NULL;
        bdhc->grid = NULL;
        bdhc->gridCells = NULL;
        bdhc->strips = NULL;
        bdhc->accessList = NULL;
    }
}

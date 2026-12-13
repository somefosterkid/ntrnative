/* D/P BDHC loader: no Platinum/HGSS twin (D/P BDHC is the older triangle/grid format); types: notwin/ov05_bdhc.h */
#include "narc.h"
#include "notwin/ov05_bdhc.h"

void BDHC_LoadPlates(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader)
{
    NARC_ReadFile(narc, bdhcHeader->gridCellsCount * sizeof(BDHCGridCell), bdhc->gridCells);
}

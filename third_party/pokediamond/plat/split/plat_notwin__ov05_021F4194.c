/* D/P BDHC loader: no Platinum/HGSS twin (D/P BDHC is the older triangle/grid format); types: notwin/ov05_bdhc.h */
#include "narc.h"
#include "notwin/ov05_bdhc.h"

void BDHC_LoadPoints(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader)
{
    NARC_ReadFile(narc, sizeof(VecFx32) * bdhcHeader->pointsCount, bdhc->points);
}

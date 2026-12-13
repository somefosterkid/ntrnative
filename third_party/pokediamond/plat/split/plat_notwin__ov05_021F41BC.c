/* D/P BDHC loader: no Platinum/HGSS twin (D/P BDHC is the older triangle/grid format); types: notwin/ov05_bdhc.h */
#include "narc.h"
#include "notwin/ov05_bdhc.h"

void ov05_021F41BC(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader)
{
    NARC_ReadFile(narc, sizeof(BDHCPlate) * bdhcHeader->platesCount, bdhc->plates);
}

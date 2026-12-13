/* D/P BDHC loader: no Platinum/HGSS twin (D/P BDHC is the older triangle/grid format); types: notwin/ov05_bdhc.h */
#include "narc.h"
#include "notwin/ov05_bdhc.h"

void ov05_021F4184(NARC *narc, BDHC *bdhc)
{
    NARC_ReadFile(narc, sizeof(BDHCGrid), bdhc->grid);
}

/* LoadMysteryGiftPalettes: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"

#include "../notwin/ov83_02238F00.h"

void LoadMysteryGiftPalettes(UnkStruct_ov83_022391CC *arg0) {
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__MYSTERY, 0x1DU, PAL_LOAD_SUB_BG, 0x100U, 0xC0U, arg0->unk_04);
}

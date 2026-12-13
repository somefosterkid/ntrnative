/* BoxMonGBAHasInvalidItem: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "main_menu/gba_save.h"

#include "../notwin/ov83_02235918.h"

#include <nitro.h>
#include "constants/gba/global.h"
#include "constants/gba/pokemon.h"
#include "constants/gba/save.h"
#include "main_menu/gba_save.h"
extern u16 sInvalidItemsAnchor[80];
u32 AGB_GetBoxMonData(GBABoxPokemon *gbaBoxMon, int field, u8 *param2);

BOOL BoxMonGBAHasInvalidItem(UnkStruct_ov83_BoxMonGBAHasInvalidItem *param0, int param1)
{
    GBABoxPokemon *gbaBoxMon = &param0->unk_E880->boxes[param0->unk_E884][param1];
    int item = AGB_GetBoxMonData(gbaBoxMon, 12, 0);
    u16 *p;
    if (sInvalidItemsAnchor[24] != 0) {
        p = &sInvalidItemsAnchor[24];
        do {
            if (item == *p) {
                return 1;
            }
            p++;
        } while (*p != 0);
    }
    return 0;
}

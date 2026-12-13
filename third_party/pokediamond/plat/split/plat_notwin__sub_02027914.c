/* sub_02027914: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "inlines.h"
#include "struct_defs/photo_pokemon.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/struct_02029C88.h"

void GetMonXYPositions(Pokemon *mon, u8 *xPos, u8 *yPos);
void PhotoPokemon_SetDataFromMon(PhotoPokemon *photoMon, Pokemon *mon, u8 xPos, u8 yPos, s8 priority);

static inline BOOL inline_02029CD0(const UnkStruct_02029C88 *param0)
{
    u32 value = param0->integrity;

    if (value == 0x1234 || value == 0x2345) {
        return TRUE;
    }

    return FALSE;
}

void sub_02027914(UnkStruct_02029C88 *param0, Pokemon *mon, s8 priority)
{
    u8 xPos;
    u8 yPos;

    GF_ASSERT(inline_02029CD0(param0));
    GetMonXYPositions(mon, &xPos, &yPos);
    PhotoPokemon_SetDataFromMon(&param0->photoMon, mon, xPos, yPos, priority);
}

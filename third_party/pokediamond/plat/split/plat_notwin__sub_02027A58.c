/* sub_02027A58: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "inlines.h"
#include "struct_defs/photo_pokemon.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/struct_020298D8.h"
#include "struct_defs/struct_02029C88.h"

void sub_02026D98(PhotoPokemon *photoMon, Pokemon *mon, UnkStruct_020298D8 *param2);

static inline BOOL inline_02029CD0(const UnkStruct_02029C88 *param0)
{
    u32 value = param0->integrity;

    if (value == 0x1234 || value == 0x2345) {
        return TRUE;
    }

    return FALSE;
}

void sub_02027A58(UnkStruct_02029C88 *param0, Pokemon *param1, UnkStruct_020298D8 *param2)
{
    GF_ASSERT(inline_02029CD0(param0));
    sub_02026D98(&param0->photoMon, param1, param2);
}

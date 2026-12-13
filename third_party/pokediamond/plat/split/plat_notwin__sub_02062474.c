/* sub_02062474: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "math_util.h"
#include "narc.h"
#include "nitro/os/common/functionCost.h"
#include "string_template.h"

extern void TVSegment_SetTemplateOwnPokemonSpecies(StringTemplate *template, u32 idx, u32 species);

s32 sub_02062474(void *arg0, StringTemplate *messageFormat) {
    u32 total;
    u16 entry[2];
    u16 count;
    u32 index;

    NARC_ReadFromMemberByIndexPair(&total, 126, 2, 0, 4);
    count = total;
    if (count == 0) {
        ErrorHandling_AssertFail();
    }
    if (count <= 1) {
        index = 0;
    } else {
        index = (u16)(LCRNG_Next() / (u16)(0xFFFF / count + 1));
        if (index >= count) {
            ErrorHandling_AssertFail();
        }
    }
    NARC_ReadFromMemberByIndexPair(&entry[1], 126, 2, index * 4 + 4, 2);
    NARC_ReadFromMemberByIndexPair(&entry[0], 126, 2, index * 4 + 6, 2);
    TVSegment_SetTemplateOwnPokemonSpecies(messageFormat, 0, entry[1]);
    StringTemplate_SetItemName(messageFormat, 1, entry[0]);
    return 42;
}

/* sub_02027044: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_contest_types.h"
#include "global/assert.h"
#include "inlines.h"
#include "struct_defs/image_clips.h"
#include "struct_defs/struct_02029C88.h"

static inline BOOL inline_02029CD0(const UnkStruct_02029C88 *param0)
{
    u32 value = param0->integrity;

    if (value == 0x1234 || value == 0x2345) {
        return TRUE;
    }

    return FALSE;
}

UnkStruct_02029C88 *sub_02027044(ImageClips *imageClips, int contestType)
{
    GF_ASSERT(contestType < CONTEST_TYPE_MAX);
    GF_ASSERT(inline_02029CD0(&imageClips->unk_4C8[contestType]));
    return &imageClips->unk_4C8[contestType];
}

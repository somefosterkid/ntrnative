/* ov73_021D9EA8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum ov83 source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "inlines.h"
#include "overlay083/struct_ov83_0223E340.h"
#include "software_sprite.h"

extern const u8 ov73_021DBDE4[];
extern const u8 ov73_021DBE04[];
extern const u8 ov73_021DBDF4[];
extern const u8 ov73_021DBDFC[];
extern const u8 ov73_021DBE0C[];
extern const u8 ov73_021DBDEC[];
SoftwareSpriteChars *ov73_021D9258(SoftwareSpriteManager *, u32, u32);
SoftwareSpritePalette *ov73_021D9288(SoftwareSpriteManager *, u32, u32);
SoftwareSprite *ov73_021D92B8(SoftwareSpriteManager *, SoftwareSpriteChars *, SoftwareSpritePalette *, int, int, int);

void ov73_021D9EA8(UnkStruct_ov83_0223E340 *param0, SoftwareSpriteManager *param1, u32 param2)
{
    int v0;

    if (param0->unk_74 != 0) {
        ErrorHandling_AssertFail();
    }

    for (v0 = 0; v0 < 6; v0++) {
        param0->unk_00[v0] = ov73_021D9258(param1, ov73_021DBDE4[v0], param2);
    }

    for (v0 = 0; v0 < 8; v0++) {
        param0->unk_18[v0] = ov73_021D9288(param1, ov73_021DBE04[v0], param2);
    }

    for (v0 = 0; v0 < 8; v0++) {
        param0->unk_38[v0] = ov73_021D92B8(param1, param0->unk_00[ov73_021DBDEC[v0]], param0->unk_18[v0], ov73_021DBE0C[v0], ov73_021DBDFC[v0], ov73_021DBDF4[v0]);
        SoftwareSprite_SetCenter(param0->unk_38[v0], 128 - ov73_021DBE0C[v0], 96 - ov73_021DBDFC[v0]);
    }

    param0->unk_74 = 1;
}

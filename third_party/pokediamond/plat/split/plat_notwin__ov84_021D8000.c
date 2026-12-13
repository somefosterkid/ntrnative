/* ov84_021D8000: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/ov84_end_credits.h"

void ov84_021D821C(UnkStruct_ov84_021D821C *arg0);

void ov84_021D8000(DpEndCreditsApp *app) {
    Sprite_Delete(app->sprite);
    ov84_021D821C(app->anim);
}

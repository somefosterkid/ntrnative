/* MainMenuUtil_SetSubScreenViewRect: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/math/rand.h"
#include "sprite_util.h"

#include "../notwin/ov83_02238AFC.h"

extern G2dRenderer ov83_0223BC64;
extern UnkStruct_ov83_02238D38 ov83_0223BE30;

void MainMenuUtil_SetSubScreenViewRect(fx32 x, fx32 y) {
    SetSubScreenViewRect(&ov83_0223BC64, x, y);
    ov83_0223BE30.unk_0C = y;
}

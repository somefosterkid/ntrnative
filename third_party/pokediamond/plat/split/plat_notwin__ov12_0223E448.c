/* ov12_0223E448: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/ov12_0223E448.h"

void ov12_0223E448(UnkStruct_ov12_0223E448 *arg0) {
    ManagedSprite_SetDrawFlag(arg0->unk_04, 1);
    ManagedSprite_SetPositionXYWithSubscreenOffset(arg0->unk_04, 0, 0x90, 0x100000);
}

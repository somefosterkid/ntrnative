/* EggHatch_DeleteSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/sub_02086BA8.h"

void EggHatch_DeleteSprites(UnkStruct_sub_02086E30 *arg0) {
    Sprite_DeleteAndFreeResources(arg0->unk_6C);
    Sprite_DeleteAndFreeResources(arg0->unk_70);
    Sprite_DeleteAndFreeResources(arg0->unk_74);
}

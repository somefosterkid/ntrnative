/* EggHatch_FreeSpriteSystem: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite_system.h"

#include "../notwin/sub_02086BA8.h"

void EggHatch_FreeSpriteSystem(UnkStruct_sub_02086ED4 *arg0) {
    SpriteSystem_FreeResourcesAndManager(arg0->unk_4C, arg0->unk_48);
    SpriteSystem_Free(arg0->unk_4C);
}

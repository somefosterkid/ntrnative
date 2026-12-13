/* SysTask_DrawSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "constants/heap.h"
#include "nitro/gx/g3.h"
#include "overlay011/particle_helper.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
#include "struct_defs/battle_system.h"
#include "sys_task_manager.h"
#include "unk_0202419C.h"

void SysTask_DrawSprites(SysTask *task, void *inBattleSys)
{
    BattleSystem *battleSys = inBattleSys;

    CommManager_Dummy_02038A1C(HEAP_ID_BATTLE, battleSys->bgConfig);

    if (battleSys->renderMode == 0 || battleSys->renderMode == 3) {
        if (battleSys->renderMode == 0) {
            ParticleHelper_DrawParticleSystems();
        }

        PokemonSpriteManager_DrawSprites(battleSys->monSpriteMan);
        SpriteSystem_DrawSprites(battleSys->spriteMan);
        SpriteSystem_UpdateTransfer();
        G3_RequestSwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
    }
}

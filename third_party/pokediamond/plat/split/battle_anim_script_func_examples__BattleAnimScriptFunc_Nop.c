#include "battle_anim/script_func_examples.h"

#include <nitro.h>
#include <string.h>

#include "battle_anim/battle_anim_system.h"

#include "heap.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#define TASK_STATE_RUNNING 0
#define TASK_STATE_DONE    1

typedef struct AnimExampleContext {
    u8 state;
    BattleAnimSystem *system;
} AnimExampleContext;

typedef struct SoundExampleContext {
    u8 state;
    BattleAnimSystem *system;
} SoundExampleContext;

typedef struct GenericExampleContext {
    u8 state;
    BattleAnimSystem *system;
} GenericExampleContext;

typedef struct SpriteExampleContext {
    u8 state;
    BattleAnimSystem *battleAnimSystem;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMgr;
    ManagedSprite *mainSprite;
    ManagedSprite *sprites[100];
    Sprite *unused[10];
} SpriteExampleContext;

void BattleAnimScriptFunc_Nop(BattleAnimSystem *system)
{
    return;
}

void BattleAnimTask_AnimExample(SysTask *task, void *param);

void BattleAnimScriptFunc_AnimExample(BattleAnimSystem *system);

void BattleAnimTask_SoundExample(SysTask *task, void *param);

void BattleAnimScriptFunc_SoundExample(BattleAnimSystem *system);

void BattleAnimTask_GenericExample(SysTask *task, void *param);

void BattleAnimScriptFunc_GenericExample(BattleAnimSystem *system);

void BattleAnimTask_SpriteExample(SysTask *task, void *param);

void BattleAnimSpriteFunc_SpriteExample(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

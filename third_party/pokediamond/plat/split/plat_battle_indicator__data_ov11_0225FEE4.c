#include "battle/indicator.h"

#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "math_util.h"
#include "narc.h"
#include "palette.h"
#include "sprite_system.h"
#include "sys_task_manager.h"

void Indicator_LoadResources(SpriteSystem *spriteSys, SpriteManager *spriteMan, u32 heapID, PaletteData *plttData, u32 charResID, u32 plttResID, u32 cellResID, u32 animResID);
void Indicator_UnloadResources(SpriteManager *spriteMan, u32 charResID, u32 plttResID, u32 cellResID, u32 animResID);
void Indicator_Delete(Indicator *indicator);
void Indicator_Show(Indicator *indicator, int x, int y, fx32 subscreenOffset);
void Indicator_Hide(Indicator *indicator);
void SysTask_AnimateIndicator(SysTask *task, void *indicatorPtr);
void Indicator_ResetAnimation(Indicator *indicator);

const SpriteTemplate sIndicatorSpriteTemplate = {
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    NNS_G2D_VRAM_TYPE_2DSUB,
    { 0x0, 0x0, 0x0, 0x0, 0xFFFFFFFF, 0xFFFFFFFF },
    0x0,
    0x0
};

void Indicator_LoadResources(SpriteSystem *spriteSys, SpriteManager *spriteMan, u32 heapID, PaletteData *plttData, u32 charResID, u32 plttResID, u32 cellResID, u32 animResID);

void Indicator_UnloadResources(SpriteManager *spriteMan, u32 charResID, u32 plttResID, u32 cellResID, u32 animResID);

Indicator *Indicator_New(SpriteSystem *spriteSys, SpriteManager *spriteMan, enum HeapID heapID, u32 charResID, u32 plttResID, u32 cellResID, u32 animResID, u32 priority, u32 bgPriority);

void Indicator_Delete(Indicator *indicator);

void Indicator_Show(Indicator *indicator, int x, int y, fx32 subscreenOffset);

void Indicator_ShowOnSubscreen(Indicator *indicator, int x, int y);

void Indicator_Hide(Indicator *indicator);

void Indicator_SetExitTimer(Indicator *indicator, int timer);

BOOL Indicator_GetHasDropped(Indicator *indicator);

void SysTask_AnimateIndicator(SysTask *task, void *indicatorPtr);

void Indicator_ResetAnimation(Indicator *indicator);

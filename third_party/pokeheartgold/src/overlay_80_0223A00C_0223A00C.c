#include "global.h"

#include "overlay_80_frontier_brain_encounter.h"
#include "sys_task.h"
#include "constants/heap.h"
#include "gf_gfx_planes.h"
#include "filesystem_files_def.h"
#include "filesystem.h"
#include "palette.h"
#include "sprite_system.h"

struct BgConfig;

struct FrontierBrainEncounterEffectAnimations;

struct NARC;

struct PaletteData;

struct SpriteManager;

struct SpriteSystem;

struct SysTask;

struct UnkStruct_02012744_t;


void *BgGetCharPtr(u8 bgLayer);

NARC *NARC_New(enum NarcId narcID, enum HeapID heapID);

void *SysTask_GetData(SysTask *task);

SysTask * SysTask_CreateOnVWaitQueue(SysTaskFunc func, void *data, u32 priority);

SysTask *CreateSysTaskAndEnvironment(SysTaskFunc callback, int paramSize, u32 priority, enum HeapID heapID);

void ov80_0223A0EC(SysTask *task, void *data);

void ov80_0223A144(SysTask *task, void *data);

void ov80_0223A938(FrontierBrainEncounterEffect *encEffect, const FrontierBrainEncounterParams *encParams);

extern const FrontierBrainEncounterParams ov80_0223DB98[6];

void ov80_0223A00C(int facility, BgConfig *bgConfig, SpriteSystem *spriteSys, SpriteManager *spriteMan, PaletteData *plttData, u16 *isFinishedPtr, s16 x, s16 y);

void ov80_0223A00C(int facility, BgConfig *bgConfig, SpriteSystem *spriteSys, SpriteManager *spriteMan, PaletteData *plttData, u16 *isFinishedPtr, s16 x, s16 y) {
    SysTask *task = CreateSysTaskAndEnvironment(ov80_0223A144, sizeof(FrontierBrainEncounterEffect), 1000, HEAP_ID_101);
    FrontierBrainEncounterEffect *encEffect = SysTask_GetData(task);

    encEffect->bgConfig = bgConfig;
    encEffect->spriteSys = spriteSys;
    encEffect->spriteMan = spriteMan;
    encEffect->currentBannerPalette = plttData;
    encEffect->effectIsFinished = isFinishedPtr;
    encEffect->xAnchor = x;
    encEffect->yAnchor = y;
    encEffect->narc = NARC_New((enum NarcId)109, HEAP_ID_101);

    if (encEffect->effectIsFinished != NULL) {
        *encEffect->effectIsFinished = FALSE;
    }

    encEffect->facility = facility - 1;

    MI_CpuClear32(BgGetCharPtr(GF_BG_LYR_MAIN_1), 0x8000);

    ScheduleSetBgPosText(bgConfig, GF_BG_LYR_MAIN_1, BG_POS_OP_SET_X, 0);
    ScheduleSetBgPosText(bgConfig, GF_BG_LYR_MAIN_1, BG_POS_OP_SET_Y, 0);

    ov80_0223A938(encEffect, &ov80_0223DB98[encEffect->facility]);

    encEffect->vBlankCallback = SysTask_CreateOnVWaitQueue(ov80_0223A0EC, encEffect, 1);
}

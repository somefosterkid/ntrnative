#ifndef POKEHEARTGOLD_OVERLAY_80_FRONTIER_BRAIN_ENCOUNTER_H
#define POKEHEARTGOLD_OVERLAY_80_FRONTIER_BRAIN_ENCOUNTER_H

#include "global.h"

#include "bg_window.h"
#include "filesystem.h"
#include "linear_interpolation_task.h"
#include "obj_char_transfer.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "unk_02013534.h"
#include "unk_02013534_font_system.h"

typedef u32 TextColor;

typedef struct FrontierBrainEncounterEffectTextWindow {
    Window window;
    u16 widthTiles;
    u16 width;
} FrontierBrainEncounterEffectTextWindow;

// State of the Frontier Brain encounter effect (ov80_0223A144 and friends): the one definition.
typedef struct FrontierBrainNameObject {
    TextOBJ *fontOAM;
    UnkStruct_02021AC8 charTransferAllocation;
    u16 width;
} FrontierBrainNameObject;

typedef struct FrontierBrainBannerAnimation {
    s32 top;
    s32 bottom;
    u8 isFinished;
    u8 state;
    u8 left0;
    u8 top0;
    u8 right0;
    u8 bottom0;
    u8 left1;
    u8 top1;
    u8 right1;
    u8 bottom1;
} FrontierBrainBannerAnimation;

typedef struct FrontierBrainMugshotSlideInManager {
    int xOffset;
    int state;
} FrontierBrainMugshotSlideInManager;

typedef struct FrontierBrainVsSpriteAnimation {
    s16 taskStartDelay;
    s16 tasksStarted;
    ManagedSprite *vsSprites[4];
    LinearInterpolationTaskFX32 tasks[4];
} FrontierBrainVsSpriteAnimation;

typedef struct FrontierBrainEncounterEffectAnimations {
    LinearInterpolationTaskFX32 unused;
    FrontierBrainVsSpriteAnimation vsSpriteAnimation;
    s32 stateDelay;
    FrontierBrainNameObject brainName;
    ManagedSprite *mugshotSprite;
} FrontierBrainEncounterEffectAnimations;

typedef struct FrontierBrainEncounterEffect {
    int state;
    int unused[2];
    FrontierBrainEncounterEffectAnimations *anims;
    BgConfig *bgConfig;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    PaletteData *currentBannerPalette;
    u16 *effectIsFinished;
    NARC *narc;
    s16 xAnchor;
    s16 yAnchor;
    u8 facility;
    UnkStruct_02013534 *unk_30;
    SysTask *vBlankCallback;
    int bannerPaletteTimer;
    int bannerPaletteIdx;
    u16 allPalettes[8 * (16)];
    SysTask *bannerPaletteTask;
    FrontierBrainBannerAnimation bannerAnim;
    FrontierBrainMugshotSlideInManager mugshotSlideIn;
    int mugshotPlttOffset;
    u32 plttOffsets;
} FrontierBrainEncounterEffect;

typedef struct FrontierBrainsEncounterParams {
    u32 name;
    u8 mugshotPalette;
    u8 mugshotTiles;
    u8 mugshotCells;
    u8 mugshotAnims;
    u8 bannerPalette;
    u8 bannerTiles;
    u8 bannerTilemap;
    u8 unused;
} FrontierBrainEncounterParams;

#endif

#ifndef POKEHEARTGOLD_FRONTIER_MAP_INTERNAL_H
#define POKEHEARTGOLD_FRONTIER_MAP_INTERNAL_H

// FrontierMapInternal: FrontierMap_Init's view of the FrontierGraphics object it allocates and returns
// (FrontierMap_Free / the scene funcs read it as FrontierGraphics). The two views must keep the same layout
// on every target: on 64-bit the old pad tail (u8 unk90[4], u8 padAC[21]) put scene at 0x145 while
// FrontierGraphics.sceneID sits at 0x14D, sizeof 0x148 vs 0x150 (alloc overrun, wrong destroyFunc).

#include "frontier_graphics.h"

struct BgConfig;
struct GF3DVramMan;
struct ManagedSprite;
struct PaletteData;
struct SpriteManager;
struct SpriteSystem;
struct SysTask;
struct UnkStruct_ov42_02227F68;
struct UnkStruct_ov42_022280A8;
struct UnkStruct_ov42_02228EDC;
struct UnkStruct_ov42_022293B8;
struct UnkStruct_ov42_022299C0;
struct UnkStruct_ov42_02229A40;

typedef struct FrontierMapSpriteData {
    struct ManagedSprite *sprites[8];
    u16 ids[8];
    u32 flags;
    u16 resIds[8];
} FrontierMapSpriteData;

typedef struct FrontierMapInternal {
    struct BgConfig *bgConfig;
    struct PaletteData *paletteData;
    void *work;
    struct GF3DVramMan *vramMan;
    void *particles;
    struct UnkStruct_ov42_022280A8 *unk14;
    struct UnkStruct_ov42_02227F68 *unk18;
    UnkStruct_ov44_02232914 scroll;
    struct UnkStruct_ov42_02228EDC *unk20;
    struct UnkStruct_ov42_022293B8 *unk24;
    struct UnkStruct_ov42_022293B8 *unk28;
    struct UnkStruct_ov42_02229A40 *unk2C;
    struct UnkStruct_ov42_022299C0 *unk30;
    struct SpriteSystem *spriteSystem;
    struct SpriteManager *spriteManager;
    FrontierMapSpriteData spriteData;
    struct ManagedSprite *unk80[4];
    void *unk90; // sceneData: FrontierGraphics.unk_90, set by the scene's setupFunc
    struct SysTask *unk94;
    struct SysTask *unk98;
    struct SysTask *unk9C;
    struct SysTask *unkA0;
    UnkStruct_ov104_0223319C unkA4;
    UnkStruct_ov104_022331E8 unkB0;
    u16 unkBC;
    u16 unkBE;
    u8 unkC0;
    u8 scene; // FrontierGraphics.sceneID
    u8 unkC2;
    u8 padC3[1];
} FrontierMapInternal;

// sizeof(FrontierMapInternal) == 0xc4

#endif // POKEHEARTGOLD_FRONTIER_MAP_INTERNAL_H

#ifndef POKEHEARTGOLD_OVERLAY_96_SCENE_H
#define POKEHEARTGOLD_OVERLAY_96_SCENE_H

#include "constants/heap.h"

#include "bg_window.h"
#include "g2d_renderer.h"
#include "overlay_96_name_plate.h"
#include "sprite.h"
#include "sprite_resources_header.h"
#include "unk_02013534.h"

struct PokeathlonCourseData;
struct GF_2DGfxResMan;
struct SpriteResource;

// The 0x334-byte name plate scene (ov96_021F86E8).
typedef struct Ov96Scene {
    enum HeapID heapID;                    // 0x000
    struct PokeathlonCourseData *course;   // 0x004
    BgConfig *bgConfig;                    // 0x008
    u32 unk_0C;                            // 0x00C
    UnkStruct_02013534 *fontSystem;        // 0x010
    Ov96NamePlate plates[5];               // 0x014
    SpriteList *spriteList;                // 0x17C
    G2dRenderer renderer;                  // 0x180
    struct GF_2DGfxResMan *resMan[6];      // 0x2A8
    struct SpriteResource *charRes;        // 0x2C0
    struct SpriteResource *plttRes;        // 0x2C4
    struct SpriteResource *cellRes;        // 0x2C8
    struct SpriteResource *animRes;        // 0x2CC
    u8 unk_2D0[8];                         // 0x2D0
    SpriteResourcesHeader header;          // 0x2D8
    Ov96TextWindow windows[2];             // 0x2FC
    s32 showThird;                         // 0x32C
    s32 nextPlate;                         // 0x330
} Ov96Scene; // 0x334

#endif // POKEHEARTGOLD_OVERLAY_96_SCENE_H

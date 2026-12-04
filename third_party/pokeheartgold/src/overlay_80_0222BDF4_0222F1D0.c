#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "overlay_42.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "frontier_graphics.h"

struct BattleFrontier;
struct FrontierParticleSystem;
struct G3DPipelineBuffers;
struct UnkStruct_ov63_0222BCE8_t;
struct UnkStruct_ov63_0222BE18_t;
struct UnkStruct_ov63_0222D1C0_t;
struct UnkStruct_ov42_022299C0;
struct UnkStruct_ov63_0222D848_t;
typedef struct BattleFrontier BattleFrontier;
typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;
typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;
typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;
typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;
typedef struct FrontierParticleSystem FrontierParticleSystem;
typedef struct G3DPipelineBuffers G3DPipelineBuffers;

void ov80_0222F1D0(FrontierGraphics *param0, int param1);

void ov80_0222F1D0(FrontierGraphics *param0, int param1) {
    Sprite_DeleteAndFreeResources(param0->unk_80[param1 - 50000]);

    param0->unk_80[param1 - 50000] = 0L;

    SpriteManager_UnloadCharObjById(param0->spriteMan, param1);
    SpriteManager_UnloadPlttObjById(param0->spriteMan, param1);
    SpriteManager_UnloadCellObjById(param0->spriteMan, param1);
    SpriteManager_UnloadAnimObjById(param0->spriteMan, param1);
}

#include "global.h"

#include "bg_window.h"
#include "overlay_42.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"
#include "frontier_graphics.h"
#include "overlay_45_unk_struct_ov66_02234798.h"

struct BattleFrontier;
struct FrontierParticleSystem;
struct G3DPipelineBuffers;
struct UnkStruct_ov63_0222BCE8_t;
struct UnkStruct_ov63_0222BE18_t;
struct UnkStruct_ov63_0222BEC0_t;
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
UnkStruct_ov104_0223C634 *sub_02096868(BattleFrontier *frontier);

void ov80_02239590(FrontierGraphics *param0, UnkStruct_ov63_0222BEC0 *param1);

void ov80_02239590(FrontierGraphics *param0, UnkStruct_ov63_0222BEC0 *param1) {
    int v0;
    UnkStruct_ov104_0223C634 *v1 = sub_02096868(param0->frontier);

    for (v0 = 0; v0 < 32; v0++) {
        if (v1[v0].unk_00 == param1) {
            ov42_02228100(v1[v0].unk_00);
            ov42_022290C4(v1[v0].sprite);

            ((v1[v0].movementTask == 0L) ? (void)0 : GF_AssertFail());
            MI_CpuClear8(&v1[v0], sizeof(UnkStruct_ov104_0223C634));

            v1[v0].unk_08.unk_04 = 0xffff;
            return;
        }
    }
}

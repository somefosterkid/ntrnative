#include "global.h"

#include "constants/heap.h"

#include "library/spl_emitter.h"
#include "library/spl_manager.h"

#include "bg_window.h"
#include "camera.h"
#include "error_handling.h"
#include "gf_3d_vramman.h"
#include "overlay_42.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "unk_02014DA0.h"
#include "particle_system.h"
#include "frontier_graphics.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"
#include "overlay_45_unk_struct_ov66_02234798.h"

typedef struct BattleFrontier BattleFrontier;

typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;

typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;

typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;


typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;

typedef struct FrontierParticleSystem FrontierParticleSystem;

struct FrontierParticleSystem {
    ParticleSystem *particleSys[8];
    u16 heapID;
};

void ov80_02239914(BattleFrontier *, s32, UnkStruct_ov42_02228110 *, UnkStruct_ov42_0222903C *, UnkStruct_ov104_0223D570 *);

UnkStruct_ov104_0223C634 *sub_02096868(BattleFrontier *frontier);

UnkStruct_ov63_0222BEC0 *ov80_02239510(FrontierGraphics *param0, UnkStruct_ov104_0223D570 *param1, s32 param2);

UnkStruct_ov63_0222BEC0 *ov80_02239510(FrontierGraphics *param0, UnkStruct_ov104_0223D570 *param1, s32 param2) {
    UnkStruct_ov104_0223C634 *slot;
    UnkStruct_ov42_02228110 *arg1;
    UnkStruct_ov42_0222903C *arg0;
    UnkStruct_ov42_02122667 UStack_20;

    slot = sub_02096868(param0->frontier);
    if (param2 == -1) {
        param2 = 0;
        do {
            if (slot->unk_00 == NULL) {
                break;
            }
            param2 = param2 + 1;
            slot++;
        } while (param2 < 0x20);
        if (param2 == 0x20) {
            GF_AssertFail();
        }
    }
    UStack_20.unk0 = param1->unk_06;
    UStack_20.unk2 = param1->unk_08;
    UStack_20.unk4 = param1->unk_04;
    UStack_20.unk6 = param1->unk_02;
    UStack_20.unk8 = (u16)param1->unk_0A;
    UStack_20.unkA = param1->unk_00;
    arg1 = ov42_022280B8((UnkStruct_ov42_022280A8 *)param0->unk_14, &UStack_20);
    arg0 = ov42_0222903C((UnkStruct_ov42_02228EDC *)param0->unk_20, arg1, 0, HEAP_ID_101);
    ov42_02229200(arg0, (u16)param1->unk_0B);
    ov80_02239914(param0->frontier, param2, arg1, arg0, param1);
    return (UnkStruct_ov63_0222BEC0 *)arg1;
}

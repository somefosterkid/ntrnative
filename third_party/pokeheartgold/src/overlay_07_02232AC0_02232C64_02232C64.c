#include "global.h"
#include "library/spl_emitter.h"

#include "particle_system.h"

#include "constants/heap.h"

#include "library/spl_texture.h"

#include "camera.h"
#include "filesystem.h"
#include "sys_task.h"
#include "wild_encounter.h"

struct SPLEmitter;

struct SPLParticle;

typedef struct BallSeal {
    u8 type;
    u8 x;
    u8 y;
} BallSeal;




BOOL CapsuleMenu_IsAlphabetSeal(u32 index);


void *sub_02015504(void);

u8 SealOnCapsuleGetID(const BallSeal *seal);

u8 SealOnCapsuleGetX(const BallSeal *seal);

u8 SealOnCapsuleGetY(const BallSeal *seal);

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    BOOL *unk_0C;
    ParticleSystem *unk_10;
    BallSeal *unk_14;
    SPLEmitterCallback unk_18;
} UnkStruct_02236430;

void ov07_02232BB0(int param0, VecFx32 *param1);

void ov07_02232C64(SPLEmitter *param0);

void ov07_02232C64(SPLEmitter *param0) {
    VecFx32 v0;
    int v1;
    UnkStruct_02236430 *v3 = sub_02015504();
    v1 = v3->unk_08;

    ov07_02232BB0(v1, &v0);

    {
        u8 v4;
        u8 v5, v6;
        s16 v7, v8;
        int v9, v10;
        VecFx32 v11;

        v4 = SealOnCapsuleGetID(v3->unk_14);

        if (CapsuleMenu_IsAlphabetSeal(v4) == 1) {
            v5 = SealOnCapsuleGetX(v3->unk_14);
            v6 = SealOnCapsuleGetY(v3->unk_14);
            v7 = (v5 - 190);
            v8 = (70 - v6 + (+30));
            v9 = v7 * 172;
            v10 = v8 * 172;

            VEC_Set(&v11, v9, v10, 0);

            v0.x += v11.x;
            v0.y += v11.y;
            v0.z += v11.z;
        } else {
            v5 = SealOnCapsuleGetX(v3->unk_14);
            v6 = SealOnCapsuleGetY(v3->unk_14);
            v7 = (v5 - 190);
            v8 = (70 - v6 + (+30));
            v9 = v7 * 172;
            v10 = v8 * 172;

            VEC_Set(&v11, v9, v10, 0);

            v0.x += v11.x;
            v0.y += v11.y;
            v0.z += v11.z;
        }
    }

    SPL_SetEmitterPosition(param0, &v0);
}

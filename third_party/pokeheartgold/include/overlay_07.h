#ifndef POKEHEARTGOLD_OVERLAY_07_H
#define POKEHEARTGOLD_OVERLAY_07_H

struct BattleAnimSystem;
struct SPLEmitter;

#include "battle/battle.h"

typedef struct {
    int battlerType;
    int ballTypeOverride;
    Pokemon *mon;
} BallCapsuleConfig;

typedef struct BallCapsuleSealEffect BallCapsuleSealEffect;

void UnkBallData_SetBallAnimation(UnkBallData *data, s32 ballAnim);
BOOL ov07_02232F60(UnkBallData *data, s32 ballAnim_Unused); // IsBallAnimationPlaying?
UnkBallData *ov07_02233DB8(BallThrow *unkStruct_134);       // unkBallData_Init?
void ov07_02233ECC(UnkBallData *data);                      // unkBallData_Destroy?
s32 ov07_02233F20(UnkBallData *data);
int ov07_022344E4(s16 x1, s16 y1, s16 x2, s16 y2);
BallCapsuleSealEffect *ov07_02232694(enum HeapID heapId, const BallCapsuleConfig *cfg);
void ov07_022329B0(BallCapsuleSealEffect *sealEffect);
BOOL ov07_02232A04(BallCapsuleSealEffect *sealEffect);
void ov07_02232A44(BallCapsuleSealEffect *sealEffect);
BOOL ov07_02233EA0(UnkBallData *data);
BOOL ov07_02233E88(UnkBallData *data);
void ov07_02232AB8(BallCapsuleSealEffect *sealEffect);
BOOL ov07_02232A54(BallCapsuleSealEffect *sealEffect);
s16 ov07_02234B5C(int battlerType, int a1);


BOOL ov07_0221BFC0(struct BattleAnimSystem *system);
void ov07_022207D0(struct SPLEmitter *emitter, int behaviorMode, int targetMode);
BOOL ov07_0221FB78(struct BattleAnimSystem *system, int battlerRole);

u8 ov07_02231924(struct BattleAnimSystem *system, s32 battler);

void ov07_02231AD0(s32 param_1, VecFx32 *param_2, u32 param_3, s32 param_4);

void ov07_02231DE0(int key, VecFx32 *numEntry, BOOL a2, int a3);

#endif // POKEHEARTGOLD_OVERLAY_07_H

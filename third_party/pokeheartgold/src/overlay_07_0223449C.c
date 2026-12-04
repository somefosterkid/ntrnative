#include "global.h"

#include "battle/battle.h"

#include "constants/heap.h"

#include "library/spl_emitter.h"

#include "palette.h"
#include "sprite.h"
#include "sys_task.h"
#include "overlay_07_ball_rotation.h"

struct UnkBallData;

struct BattleMonOBJData;

struct BattleSystem;

struct PaletteFadeContext;

struct ParticleSystem;

struct SpriteManager;

struct SpriteSystem;


void ManagedSprite_SetDrawFlag(ManagedSprite *managedSprite, int flag);


typedef struct BattleMonOBJData BattleMonOBJData;

typedef struct ParticleSystem ParticleSystem;

typedef struct PaletteFadeContext PaletteFadeContext;


void ov07_0223449C(BallRotation *param0, int flag);

void ov07_022344C0(BallRotation *param0, BOOL param1);

void ov07_0223449C(BallRotation *param0, int flag) {
    ManagedSprite_SetDrawFlag(param0->unk_30, flag);
}

void ManagedSprite_SetPositionXY(ManagedSprite *managedSprite, s16 x, s16 y);

void ov07_022344A8(BallRotation *param0, s16 x, s16 y);

void ov07_022344A8(BallRotation *param0, s16 x, s16 y) {
    ManagedSprite_SetPositionXY(param0->unk_30, x, y);
}

void ManagedSprite_SetAffineZRotation(ManagedSprite *managedSprite, u16 angle);

void ov07_022344B4(BallRotation *param0, u16 param1);

void ov07_022344B4(BallRotation *param0, u16 param1) {
    ManagedSprite_SetAffineZRotation(param0->unk_30, param1);
}

void ov07_022344C0(BallRotation *param0, BOOL param1) {
    param0->unk_24 = param1;
}

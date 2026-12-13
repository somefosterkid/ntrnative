#include "battle_anim/battle_anim_util.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_anim.h"

#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"

#include "camera.h"
#include "fx_util.h"
#include "heap.h"
#include "inlines.h"
#include "math_util.h"
#include "particle_system.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"

enum WorldPosType {
    WORLD_POS_TYPE_NORMAL = 0,
    WORLD_POS_TYPE_BEAM1,
    WORLD_POS_TYPE_BEAM2,
    WORLD_POS_TYPE_BEAM3,
    WORLD_POS_TYPE_HYPNOSIS,
    WORLD_POS_TYPE_TRI_ATTACK,
    WORLD_POS_TYPE_HYDRO_CANNON,
    WORLD_POS_TYPE_HYPER_VOICE,
    WORLD_POS_TYPE_GRASS_WHISTLE,
    WORLD_POS_TYPE_DRAGON_PULSE,
    WORLD_POS_TYPE_CAMERA_LOOKAT,
    WORLD_POS_TYPE_HYDRO_PUMP,

    WORLD_POS_TYPE_COUNT,
};

void include_sParticleCameraEye(VecFx32 *dummy);

extern const VecFx32 sParticleCameraEye;

extern const VecFx32 sUnitDown;

void include_sParticleCameraEye(VecFx32 *dummy);

int BattleAnimUtil_GetBattlerType(BattleAnimSystem *system, int battler);

enum Battler BattleAnimUtil_GetBattlerSide(BattleAnimSystem *system, int battler);

int BattleAnimUtil_GetBattlerOfType(BattleAnimSystem *system, int type);

int BattleAnimUtil_GetAlliedBattler(BattleAnimSystem *system, int battler);

int BattleAnimUtil_GetOpposingBattlerType(int battlerType);

void BattleAnimUtil_GetBattlerTypeDefaultPos(int battlerType, BOOL isContest, Point2D *pos)
{
    const Point2D battlerPositions[] = {
        [BATTLER_TYPE_SOLO_PLAYER] = { BATTLER_POS_SOLO_PLAYER_X, BATTLER_POS_SOLO_PLAYER_Y },
        [BATTLER_TYPE_SOLO_ENEMY] = { BATTLER_POS_SOLO_ENEMY_X, BATTLER_POS_SOLO_ENEMY_Y },
        [BATTLER_TYPE_PLAYER_SIDE_SLOT_1] = { BATTLER_POS_PLAYER_SLOT_1_X, BATTLER_POS_PLAYER_SLOT_1_Y },
        [BATTLER_TYPE_ENEMY_SIDE_SLOT_1] = { BATTLER_POS_ENEMY_SLOT_1_X, BATTLER_POS_ENEMY_SLOT_1_Y },
        [BATTLER_TYPE_PLAYER_SIDE_SLOT_2] = { BATTLER_POS_PLAYER_SLOT_2_X, BATTLER_POS_PLAYER_SLOT_2_Y },
        [BATTLER_TYPE_ENEMY_SIDE_SLOT_2] = { BATTLER_POS_ENEMY_SLOT_2_X, BATTLER_POS_ENEMY_SLOT_2_Y }
    };
    const Point2D contestantPositions[] = {
        [BATTLER_TYPE_SOLO_PLAYER] = { CONTESTANT_POS_PLAYER_X, CONTESTANT_POS_PLAYER_Y },
        [BATTLER_TYPE_SOLO_ENEMY] = { CONTESTANT_POS_ENEMY_X, CONTESTANT_POS_ENEMY_Y },
        [BATTLER_TYPE_PLAYER_SIDE_SLOT_1] = { CONTESTANT_POS_PLAYER_X, CONTESTANT_POS_PLAYER_Y },
        [BATTLER_TYPE_ENEMY_SIDE_SLOT_1] = { CONTESTANT_POS_ENEMY_X, CONTESTANT_POS_ENEMY_Y },
        [BATTLER_TYPE_PLAYER_SIDE_SLOT_2] = { CONTESTANT_POS_PLAYER_X, CONTESTANT_POS_PLAYER_Y },
        [BATTLER_TYPE_ENEMY_SIDE_SLOT_2] = { CONTESTANT_POS_ENEMY_X, CONTESTANT_POS_ENEMY_Y }
    };

    if (isContest) {
        *pos = contestantPositions[battlerType];
        return;
    }

    *pos = battlerPositions[battlerType];
}

void BattleAnimUtil_GetBattlerDefaultPos(BattleAnimSystem *system, int battler, Point2D *pos);

#define PERSP(type) (type * CAMERA_PROJECTION_COUNT)
#define ORTHO(type) (PERSP(type) + 1)

void BattleAnimUtil_GetBattlerTypeWorldPosInternal(int battlerType, VecFx32 *outPos, int isContest, int projection, enum WorldPosType posType);

#undef PERSP
#undef ORTHO

#define CALL_INTERNAL_GETTER(TYPE) \
    BattleAnimUtil_GetBattlerTypeWorldPosInternal(battlerType, pos, isContest, projection, TYPE)

#define CALL_TYPE_GETTER(NAME)                                                                 \
    do {                                                                                       \
        ParticleSystem *ps = BattleAnimSystem_GetCurrentParticleSystem(system);                \
        enum CameraProjection projection = ParticleSystem_GetCameraProjection(ps);             \
        int battlerType = BattleAnimUtil_GetBattlerType(system, battler);                      \
        BOOL isContest = BattleAnimSystem_IsContest(system);                                   \
        BattleAnimUtil_GetBattlerTypeWorldPos_##NAME(battlerType, pos, isContest, projection); \
    } while (FALSE)

void BattleAnimUtil_GetBattlerTypeWorldPos_Normal(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_Beam1(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_Beam2(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_Beam3(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_Hypnosis(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_TriAttack(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_HydroCannon(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_HyperVoice(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_GrassWhistle(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_DragonPulse(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_CameraLookAt(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerTypeWorldPos_HydroPump(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

void BattleAnimUtil_GetBattlerWorldPos_Normal(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_Beam1(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_Beam2(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_Beam3(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_Hypnosis(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_TriAttack(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_HydroCannon(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_HyperVoice(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_GrassWhistle(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_DragonPulse(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_CameraLookAt(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetBattlerWorldPos_HydroPump(BattleAnimSystem *system, int battler, VecFx32 *pos);

void BattleAnimUtil_GetParticleViewportTopPosition(VecFx32 *pos);

void BattleAnimUtil_GetBattlerTypeWorldPos(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection);

// Gets the "up" vector for a given battler to apply to a particle system camera.
// This is so animations can be created only from the perspective of the player side
// and still look correct when used on the enemy side.
void BattleAnimUtil_GetUpVectorForBattler(int battler, VecFx32 *up);

void BattleAnimUtil_SetSpriteBgBlending(BattleAnimSystem *system, int spriteAlpha, int bgAlpha);

void BattleAnimUtil_SetSpriteBlending(BattleAnimSystem *system, int planes, int spriteAlpha, int otherAlpha);

void BattleAnimUtil_SetEffectBaseBgBlending(BattleAnimSystem *system, int alphaBase, int alphaEffect);

// clang-format off
void BattleAnimUtil_SetBackgroundWindowMask(BattleAnimSystem *system, enum BattleAnimWindow window, BOOL applyEffects);
// clang-format on

void BattleAnimUtil_GetMonSpritePos(PokemonSprite *sprite, Point2D *pos);

void BattleAnimUtil_GetSpritePos(ManagedSprite *sprite, Point2D *pos);

void BattleAnimSystem_GetCommonData(BattleAnimSystem *system, BattleAnimScriptFuncCommon *common);

void BattleAnimUtil_GetBattlerSprites(BattleAnimSystem *system, int targets, BattleAnimSpriteInfo *sprites, int *count);

void BattleAnimUtil_GetPokemonSprites(BattleAnimSystem *system, int targets, BattleAnimSpriteInfo *sprites, int *count);

void *BattleAnimUtil_Alloc(BattleAnimSystem *system, int size);

void BattleAnimUtil_Free(void *ptr);

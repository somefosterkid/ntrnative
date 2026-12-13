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

void BattleAnimUtil_GetBattlerTypeDefaultPos(int battlerType, BOOL isContest, Point2D *pos);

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

void BattleAnimUtil_GetBattlerTypeWorldPos_Normal(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_NORMAL);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_Beam1(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_BEAM1);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_Beam2(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_BEAM2);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_Beam3(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_BEAM3);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_Hypnosis(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_HYPNOSIS);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_TriAttack(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_TRI_ATTACK);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_HydroCannon(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_HYDRO_CANNON);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_HyperVoice(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_HYPER_VOICE);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_GrassWhistle(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_GRASS_WHISTLE);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_DragonPulse(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_DRAGON_PULSE);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_CameraLookAt(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_CAMERA_LOOKAT);
}

void BattleAnimUtil_GetBattlerTypeWorldPos_HydroPump(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    CALL_INTERNAL_GETTER(WORLD_POS_TYPE_HYDRO_PUMP);
}

void BattleAnimUtil_GetBattlerWorldPos_Normal(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(Normal);
}

void BattleAnimUtil_GetBattlerWorldPos_Beam1(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(Beam1);
}

void BattleAnimUtil_GetBattlerWorldPos_Beam2(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(Beam2);
}

void BattleAnimUtil_GetBattlerWorldPos_Beam3(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(Beam3);
}

void BattleAnimUtil_GetBattlerWorldPos_Hypnosis(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(Hypnosis);
}

void BattleAnimUtil_GetBattlerWorldPos_TriAttack(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(TriAttack);
}

void BattleAnimUtil_GetBattlerWorldPos_HydroCannon(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(HydroCannon);
}

void BattleAnimUtil_GetBattlerWorldPos_HyperVoice(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(HyperVoice);
}

void BattleAnimUtil_GetBattlerWorldPos_GrassWhistle(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(GrassWhistle);
}

void BattleAnimUtil_GetBattlerWorldPos_DragonPulse(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(DragonPulse);
}

void BattleAnimUtil_GetBattlerWorldPos_CameraLookAt(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(CameraLookAt);
}

void BattleAnimUtil_GetBattlerWorldPos_HydroPump(BattleAnimSystem *system, int battler, VecFx32 *pos)
{
    CALL_TYPE_GETTER(HydroPump);
}

void BattleAnimUtil_GetParticleViewportTopPosition(VecFx32 *pos)
{
    pos->x = 0;
    pos->y = BATTLE_PARTICLE_VIEWPORT_TOP + BATTLE_PARTICLE_SCREEN_TO_WORLD(60);
    pos->z = 0;
}

void BattleAnimUtil_GetBattlerTypeWorldPos(int battlerType, VecFx32 *pos, BOOL isContest, enum CameraProjection projection)
{
    BattleAnimUtil_GetBattlerTypeWorldPos_Normal(battlerType, pos, isContest, projection);
}

// Gets the "up" vector for a given battler to apply to a particle system camera.
// This is so animations can be created only from the perspective of the player side
// and still look correct when used on the enemy side.
void BattleAnimUtil_GetUpVectorForBattler(int battler, VecFx32 *up)
{
    if (battler == BATTLER_PLAYER_1) {
        ParticleSystem_GetDefaultCameraUp(up);
    } else {
        *up = sUnitDown;
    }
}

void BattleAnimUtil_SetSpriteBgBlending(BattleAnimSystem *system, int spriteAlpha, int bgAlpha)
{
    if (spriteAlpha == BATTLE_ANIM_DEFAULT_ALPHA) {
        spriteAlpha = BATTLE_ANIM_DEFAULT_SPRITE_ALPHA;
    }

    if (bgAlpha == BATTLE_ANIM_DEFAULT_ALPHA) {
        bgAlpha = BATTLE_ANIM_DEFAULT_BG_ALPHA;
    }

    G2_SetBlendAlpha(
        GX_BLEND_PLANEMASK_NONE,
        (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_EFFECT)) | GX_BLEND_PLANEMASK_BG0,
        spriteAlpha,
        bgAlpha);
}

void BattleAnimUtil_SetSpriteBlending(BattleAnimSystem *system, int planes, int spriteAlpha, int otherAlpha)
{
    if (spriteAlpha == BATTLE_ANIM_DEFAULT_ALPHA) {
        spriteAlpha = BATTLE_ANIM_DEFAULT_SPRITE_ALPHA;
    }

    if (otherAlpha == BATTLE_ANIM_DEFAULT_ALPHA) {
        otherAlpha = BATTLE_ANIM_DEFAULT_BG_ALPHA;
    }

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, planes, spriteAlpha, otherAlpha);
}

void BattleAnimUtil_SetEffectBaseBgBlending(BattleAnimSystem *system, int alphaBase, int alphaEffect)
{
    if (alphaBase == BATTLE_ANIM_DEFAULT_ALPHA) {
        alphaBase = 26;
    }

    if (alphaEffect == BATTLE_ANIM_DEFAULT_ALPHA) {
        alphaEffect = 5;
    }

    G2_SetBlendAlpha(
        1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_BASE),
        (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_EFFECT)) | GX_WND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_OBJ,
        alphaBase,
        alphaEffect);
}

// clang-format off
void BattleAnimUtil_SetBackgroundWindowMask(BattleAnimSystem *system, enum BattleAnimWindow window, BOOL applyEffects)
{
    if (window == BATTLE_ANIM_WINDOW_0) {
        G2_SetWnd0InsidePlane(
            (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_EFFECT)) |
            (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_WINDOW)) |
            (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_BASE)) |
            GX_WND_PLANEMASK_BG0 |
            GX_WND_PLANEMASK_OBJ,
            applyEffects);
    } else {
        G2_SetWnd1InsidePlane(
            (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_EFFECT)) |
            (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_WINDOW)) |
            (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_BASE)) |
            GX_WND_PLANEMASK_BG0 |
            GX_WND_PLANEMASK_OBJ,
            applyEffects);
    }

    G2_SetWndOutsidePlane(
        (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_WINDOW)) |
        (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_BASE)) |
        GX_WND_PLANEMASK_BG0 |
        GX_WND_PLANEMASK_OBJ,
        TRUE);
}
// clang-format on

void BattleAnimUtil_GetMonSpritePos(PokemonSprite *sprite, Point2D *pos)
{
    if (sprite == NULL) {
        pos->x = 0;
        pos->y = 0;
        return;
    } else if (PokemonSprite_IsActive(sprite) == FALSE) {
        pos->x = 0;
        pos->y = 0;
        return;
    }

    pos->x = PokemonSprite_GetAttribute(sprite, MON_SPRITE_X_CENTER);
    pos->y = PokemonSprite_GetAttribute(sprite, MON_SPRITE_Y_CENTER);
}

void BattleAnimUtil_GetSpritePos(ManagedSprite *sprite, Point2D *pos)
{
    ManagedSprite_GetPositionXY(sprite, &pos->x, &pos->y);
}

void BattleAnimSystem_GetCommonData(BattleAnimSystem *system, BattleAnimScriptFuncCommon *common)
{
    common->state = 0;
    common->counter1 = 0;
    common->counter2 = 0;
    common->unused_03 = 0;
    common->battleAnimSys = system;
    common->spriteSystem = BattleAnimSystem_GetSpriteSystem(system);
    common->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(system);
    common->primarySpriteManager = BattleAnimSystem_GetPrimarySpriteManager(system);
    common->bgConfig = BattleAnimSystem_GetBgConfig(system);
    common->paletteData = BattleAnimSystem_GetPaletteData(system);
}

void BattleAnimUtil_GetBattlerSprites(BattleAnimSystem *system, int targets, BattleAnimSpriteInfo *sprites, int *count)
{
    *count = 0;

    if (BattleAnimUtil_IsMaskSet(targets, BATTLE_ANIM_ALL_BATTLERS) == TRUE) {
        int attacker = BattleAnimSystem_GetAttacker(system);

        // Add the attacker sprite
        sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, attacker);

        if (sprites[*count].monSprite != NULL) {
            sprites[*count].battler = attacker;
            BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
            (*count)++;
        }

        // Add the attacker's ally's sprite
        int battler = BattleAnimUtil_GetAlliedBattler(system, attacker);
        sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, battler);

        if (sprites[*count].monSprite != NULL) {
            sprites[*count].battler = battler;
            BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
            (*count)++;
        }

        // Add the opposing battler's sprite
        int type = BattleAnimSystem_GetBattlerType(system, attacker);
        type = BattleAnimUtil_GetOpposingBattlerType(type);
        battler = BattleAnimUtil_GetBattlerOfType(system, type);

        sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, battler);

        if (sprites[*count].monSprite != NULL) {
            sprites[*count].battler = battler;
            BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
            (*count)++;
        }

        // Add the opposing battler's ally's sprite
        battler = BattleAnimUtil_GetAlliedBattler(system, battler);
        sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, battler);

        if (sprites[*count].monSprite != NULL) {
            sprites[*count].battler = battler;
            BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
            (*count)++;
        }

        return;
    }

    if (BattleAnimUtil_IsMaskSet(targets, BATTLE_ANIM_NOT_ATTACKER) == TRUE) {
        int attacker = BattleAnimSystem_GetAttacker(system);

        // Add the attacker's ally's sprite
        int battler = BattleAnimUtil_GetAlliedBattler(system, attacker);
        if (battler != attacker) {
            sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, battler);

            if (sprites[*count].monSprite != NULL) {
                sprites[*count].battler = battler;
                BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
                (*count)++;
            }
        }

        // Add the opposing battler's sprite
        int type = BattleAnimSystem_GetBattlerType(system, attacker);
        type = BattleAnimUtil_GetOpposingBattlerType(type);
        battler = BattleAnimUtil_GetBattlerOfType(system, type);
        if (battler != attacker) {
            sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, battler);

            if (sprites[*count].monSprite != NULL) {
                sprites[*count].battler = battler;
                BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
                (*count)++;
            }
        }

        // Add the opposing battler's ally's sprite
        battler = BattleAnimUtil_GetAlliedBattler(system, battler);
        if (battler != attacker) {
            sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, battler);

            if (sprites[*count].monSprite != NULL) {
                sprites[*count].battler = battler;
                BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
                (*count)++;
            }
        }

        return;
    }

    if (BattleAnimUtil_IsMaskSet(targets, BATTLE_ANIM_ATTACKER) == TRUE) {
        sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, BattleAnimSystem_GetAttacker(system));
        if (sprites[*count].monSprite != NULL) {
            sprites[*count].battler = BattleAnimSystem_GetAttacker(system);
            BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
            (*count)++;
        }
    }

    if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
        if (BattleAnimUtil_IsMaskSet(targets, BATTLE_ANIM_ATTACKER_PARTNER) == TRUE) {
            sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetAttacker(system)));
            if (sprites[*count].monSprite != NULL) {
                sprites[*count].battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetAttacker(system));
                BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
                (*count)++;
            }
        }
    }

    if (BattleAnimUtil_IsMaskSet(targets, BATTLE_ANIM_DEFENDER) == TRUE) {
        sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, BattleAnimSystem_GetDefender(system));
        if (sprites[*count].monSprite != NULL) {
            sprites[*count].battler = BattleAnimSystem_GetDefender(system);
            BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
            (*count)++;
        }
    }

    if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
        if (BattleAnimUtil_IsMaskSet(targets, BATTLE_ANIM_DEFENDER_PARTNER) == TRUE) {
            sprites[*count].monSprite = BattleAnimSystem_GetBattlerSprite(system, BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetDefender(system)));
            if (sprites[*count].monSprite != NULL) {
                sprites[*count].battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetDefender(system));
                BattleAnimUtil_GetMonSpritePos(sprites[*count].monSprite, &sprites[*count].pos);
                (*count)++;
            }
        }
    }
}

void BattleAnimUtil_GetPokemonSprites(BattleAnimSystem *system, int targets, BattleAnimSpriteInfo *sprites, int *count)
{
    *count = 0;

    if (BattleAnimUtil_IsMaskSet(targets, BATTLE_ANIM_POKEMON_SPRITE_0) == TRUE) {
        sprites[*count].hwSprite = BattleAnimSystem_GetPokemonSprite(system, *count);
        BattleAnimUtil_GetSpritePos(sprites[*count].hwSprite, &sprites[*count].pos);
        (*count)++;
    }

    if (BattleAnimUtil_IsMaskSet(targets, BATTLE_ANIM_POKEMON_SPRITE_1) == TRUE) {
        sprites[*count].hwSprite = BattleAnimSystem_GetPokemonSprite(system, *count);
        BattleAnimUtil_GetSpritePos(sprites[*count].hwSprite, &sprites[*count].pos);
        (*count)++;
    }

    if (BattleAnimUtil_IsMaskSet(targets, BATTLE_ANIM_POKEMON_SPRITE_2) == TRUE) {
        sprites[*count].hwSprite = BattleAnimSystem_GetPokemonSprite(system, *count);
        BattleAnimUtil_GetSpritePos(sprites[*count].hwSprite, &sprites[*count].pos);
        (*count)++;
    }

    if (BattleAnimUtil_IsMaskSet(targets, BATTLE_ANIM_POKEMON_SPRITE_3) == TRUE) {
        sprites[*count].hwSprite = BattleAnimSystem_GetPokemonSprite(system, *count);
        BattleAnimUtil_GetSpritePos(sprites[*count].hwSprite, &sprites[*count].pos);
        (*count)++;
    }
}

void *BattleAnimUtil_Alloc(BattleAnimSystem *system, int size)
{
    GF_ASSERT(system != NULL);

    enum HeapID heapID = BattleAnimSystem_GetHeapID(system);
    void *ptr = Heap_Alloc(heapID, size);

    GF_ASSERT(ptr != NULL);
    memset(ptr, 0, size);

    return ptr;
}

void BattleAnimUtil_Free(void *ptr)
{
    GF_ASSERT(ptr != NULL);
    Heap_Free(ptr);
}

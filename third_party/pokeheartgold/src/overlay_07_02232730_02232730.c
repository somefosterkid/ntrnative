#include "global.h"

#include "wild_encounter.h"
#include "constants/heap.h"
#include "filesystem_files_def.h"
#include "filesystem.h"
#include "sys_task.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "camera.h"
#include "particle_system.h"
#include "seal_case.h"
#include "pokemon_types_def.h"
#include "overlay_07_ball_capsule_seal_effect.h"

struct BallCapsule;



struct BoxPokemon;

struct CameraPerspective;

struct CameraPositionHistory;

struct MailMessage;

struct Mail;

struct NARC;

struct ParticleSystem;

struct PartyPokemon;

struct Pokemon;

struct PokemonDataBlockA;

struct PokemonDataBlockB;

struct PokemonDataBlockC;

struct PokemonDataBlockD;





struct SPLEmitter;


struct SPLParticle;




struct SysTask;

struct SysTaskQueue;


enum Seal {
    SEAL_DUMMY = 0,
    HEART_SEAL_A = 1,
    HEART_SEAL_B = 2,
    HEART_SEAL_C = 3,
    HEART_SEAL_D = 4,
    HEART_SEAL_E = 5,
    HEART_SEAL_F = 6,
    STAR_SEAL_A = 7,
    STAR_SEAL_B = 8,
    STAR_SEAL_C = 9,
    STAR_SEAL_D = 10,
    STAR_SEAL_E = 11,
    STAR_SEAL_F = 12,
    LINE_SEAL_A = 13,
    LINE_SEAL_B = 14,
    LINE_SEAL_C = 15,
    LINE_SEAL_D = 16,
    SMOKE_SEAL_A = 17,
    SMOKE_SEAL_B = 18,
    SMOKE_SEAL_C = 19,
    SMOKE_SEAL_D = 20,
    ELE_SEAL_A = 21,
    ELE_SEAL_B = 22,
    ELE_SEAL_C = 23,
    ELE_SEAL_D = 24,
    FOAMY_SEAL_A = 25,
    FOAMY_SEAL_B = 26,
    FOAMY_SEAL_C = 27,
    FOAMY_SEAL_D = 28,
    FIRE_SEAL_A = 29,
    FIRE_SEAL_B = 30,
    FIRE_SEAL_C = 31,
    FIRE_SEAL_D = 32,
    PARTY_SEAL_A = 33,
    PARTY_SEAL_B = 34,
    PARTY_SEAL_C = 35,
    PARTY_SEAL_D = 36,
    FLORA_SEAL_A = 37,
    FLORA_SEAL_B = 38,
    FLORA_SEAL_C = 39,
    FLORA_SEAL_D = 40,
    FLORA_SEAL_E = 41,
    FLORA_SEAL_F = 42,
    SONG_SEAL_A = 43,
    SONG_SEAL_B = 44,
    SONG_SEAL_C = 45,
    SONG_SEAL_D = 46,
    SONG_SEAL_E = 47,
    SONG_SEAL_F = 48,
    SONG_SEAL_G = 49,
    A_SEAL = 50,
    B_SEAL = 51,
    C_SEAL = 52,
    D_SEAL = 53,
    E_SEAL = 54,
    F_SEAL = 55,
    G_SEAL = 56,
    H_SEAL = 57,
    I_SEAL = 58,
    J_SEAL = 59,
    K_SEAL = 60,
    L_SEAL = 61,
    M_SEAL = 62,
    N_SEAL = 63,
    O_SEAL = 64,
    P_SEAL = 65,
    Q_SEAL = 66,
    R_SEAL = 67,
    S_SEAL = 68,
    T_SEAL = 69,
    U_SEAL = 70,
    V_SEAL = 71,
    W_SEAL = 72,
    X_SEAL = 73,
    Y_SEAL = 74,
    Z_SEAL = 75,
    SHOCK_SEAL = 76,
    MYSTERY_SEAL = 77,
    LIQUID_SEAL = 78,
    BURST_SEAL = 79,
    TWINKLE_SEAL = 80,
    SEAL_ID_MAX = 81,
};

typedef u16 charcode_t;

typedef union MailIconData {
    struct {
        u16 spriteIndex : 12;
        u16 palIndex : 4;
    } asStruct;
    u16 asValue;
} MailIconData;

NARC *NARC_New(enum NarcId narcID, enum HeapID heapID);

void NARC_Delete(NARC *narc);

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/application/capsule_menu/main_static.c (tools/pokehg_abi.py)
u8 CapsuleMenu_GetSealParticleIndex(u32 index);
#else
u8 CapsuleMenu_GetSealParticleIndex(u8 index);
#endif

typedef struct CameraPositionHistory {
    int historySize;
    int currentHistoryIndex;
    int nextHistoryIndex;
    int delay;
    BOOL delayReached;
    BOOL delayX;
    BOOL delayY;
    BOOL delayZ;
    VecFx32 *positions;
} CameraPositionHistory;

ParticleSystem *ov07_0221FEE4(NARC *narc, enum HeapID heapID, int memberIdx, BOOL uploadImmediately);

SEAL *CapsuleGetSealI(BallCapsule *ballCapsule, int sealNum);


void SysTask_Destroy(SysTask *task);


BallCapsuleSealEffect *ov12_02235FE0(enum HeapID heapID);

BallCapsuleSealEffect *ov12_02236004(enum HeapID heapID, const BallCapsuleConfig *ballCapCfg);

void ov07_02232730(SysTask *param0, void *ballCapSealEffPtr);

void ov07_02232730(SysTask *param0, void *ballCapSealEffPtr) {
    BallCapsuleSealEffect *ballCapSealEff = ballCapSealEffPtr;
    int i;
    int v2;
    int v3;
    SEAL *v5;

    switch (ballCapSealEff->state) {
    case 0:
        ballCapSealEff->particleNarc = NARC_New((enum NarcId)95, ballCapSealEff->heapID);

        for (i = 0; i < 2; i++) {
            v5 = CapsuleGetSealI(&ballCapSealEff->capsule, i);

            if (v5 == 0L) {
                continue;
            }

            v2 = SealOnCapsuleGetID(v5);

            if (v2 == 0) {
                continue;
            }

            if (v2 >= SEAL_ID_MAX) {
                continue;
            }

            v3 = CapsuleMenu_GetSealParticleIndex(v2);

            ballCapSealEff->seals[ballCapSealEff->sealCount] = v5;
            ((ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] == 0L) ? (void)0 : GF_AssertFail());
            ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] = ov07_0221FEE4(ballCapSealEff->particleNarc, ballCapSealEff->heapID, v3, 0);

            if (ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] == 0L) {
                ((ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] != 0L) ? (void)0 : GF_AssertFail());
                continue;
            }

            ballCapSealEff->sealCount++;
        }

        ballCapSealEff->state++;
        break;
    case 1:
        for (i = 2; i < 4; i++) {
            v5 = CapsuleGetSealI(&ballCapSealEff->capsule, i);

            if (v5 == 0L) {
                continue;
            }

            v2 = SealOnCapsuleGetID(v5);

            if (v2 == 0) {
                continue;
            }

            if (v2 >= (80 + 1)) {
                continue;
            }

            v3 = CapsuleMenu_GetSealParticleIndex(v2);

            ballCapSealEff->seals[ballCapSealEff->sealCount] = v5;
            ((ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] == 0L) ? (void)0 : GF_AssertFail());
            ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] = ov07_0221FEE4(ballCapSealEff->particleNarc, ballCapSealEff->heapID, v3, 0);

            if (ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] == 0L) {
                ((ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] != 0L) ? (void)0 : GF_AssertFail());
                continue;
            }

            ballCapSealEff->sealCount++;
        }

        ballCapSealEff->state++;
        break;
    case 2:
        for (i = 4; i < 6; i++) {
            v5 = CapsuleGetSealI(&ballCapSealEff->capsule, i);

            if (v5 == 0L) {
                continue;
            }

            v2 = SealOnCapsuleGetID(v5);

            if (v2 == 0) {
                continue;
            }

            if (v2 >= (80 + 1)) {
                continue;
            }

            v3 = CapsuleMenu_GetSealParticleIndex(v2);

            ballCapSealEff->seals[ballCapSealEff->sealCount] = v5;
            ((ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] == 0L) ? (void)0 : GF_AssertFail());
            ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] = ov07_0221FEE4(ballCapSealEff->particleNarc, ballCapSealEff->heapID, v3, 0);

            if (ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] == 0L) {
                ((ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] != 0L) ? (void)0 : GF_AssertFail());
                continue;
            }

            ballCapSealEff->sealCount++;
        }

        ballCapSealEff->state++;
        break;
    case 3:
        for (i = 6; i < 8; i++) {
            v5 = CapsuleGetSealI(&ballCapSealEff->capsule, i);

            if (v5 == 0L) {
                continue;
            }

            v2 = SealOnCapsuleGetID(v5);

            if (v2 == 0) {
                continue;
            }

            if (v2 >= (80 + 1)) {
                continue;
            }

            v3 = CapsuleMenu_GetSealParticleIndex(v2);

            ballCapSealEff->seals[ballCapSealEff->sealCount] = v5;
            ((ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] == 0L) ? (void)0 : GF_AssertFail());
            ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] = ov07_0221FEE4(ballCapSealEff->particleNarc, ballCapSealEff->heapID, v3, 0);

            if (ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] == 0L) {
                ((ballCapSealEff->sealParticleSystems[ballCapSealEff->sealCount] != 0L) ? (void)0 : GF_AssertFail());
                continue;
            }

            ballCapSealEff->sealCount++;
        }

        ballCapSealEff->state = 0xFF;

        NARC_Delete(ballCapSealEff->particleNarc);
        SysTask_Destroy(param0);
        break;
    default:
        break;
    }
}

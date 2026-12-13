#include "applications/poketch/friendship_checker/graphics.h"

#include <nitro.h>

/* D/P PoketchSystem_PlayCry takes no form */
void ov20_02252B48(u32 species);

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"

#define TIME_STEPS_PER_FRAME 16

#define POKE_ICON_SIZE 32
#define ICON_RADIUS    16

#define LEFT_EDGE   FX32_CONST(-10)
#define RIGHT_EDGE  FX32_CONST(217)
#define TOP_EDGE    FX32_CONST(-22)
#define BOTTOM_EDGE FX32_CONST(183)

#define NO_COLLISION          0
#define TWO_ICON_COLLISION    1
#define LEFT_EDGE_COLLISION   2
#define RIGHT_EDGE_COLLISION  3
#define TOP_EDGE_COLLISION    4
#define BOTTOM_EDGE_COLLISION 5

enum IconActions {
    ACTION_WANDER = 0,
    ACTION_GATHER,
    ACTION_RUN_AWAY,
    ACTION_SHOW_LIKE,
    ACTION_SHOW_DISLIKE,
    ACTION_JUMP,
};

void PrintDebugLog(const char *text, ...);

void ov28_02254CB4(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void SetupIconMovement(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void SetupTapState(FriendshipCheckerGraphics *graphics);
void SetRandomVelocity(VecFx32 *velocity);

void EndTask(PoketchTaskManager *taskMan);
void Task_InitGraphics(SysTask *task, void *taskMan);
void ov28_02254F84(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);

void UpdateTapState(FriendshipCheckerGraphics *graphics, enum TapState newTapState);
void TapStateIdle(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void TapStateFirstTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void TapStateHeldTooLong(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void TapStateReleasedFirst(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void TapStateDoubleTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void TriggerJumpSequence(FriendshipCheckerGraphics *graphics);

void ShowHeartSprite(FriendshipCheckerGraphics *graphics, int slot);
void ShowShadowSprite(FriendshipCheckerGraphics *graphics, int slot);
void HideActionSprite(FriendshipCheckerGraphics *graphics, int slot);

BOOL NoJumpingMons(FriendshipCheckerGraphics *graphics);
u32 CheckIfTouchingMon(FriendshipCheckerGraphics *graphics);
void RunIconActions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void UpdateIconAction(FriendshipCheckerGraphics *graphics, int slot, enum IconActions newAction);
inline void UpdateIconDirection(PokemonGraphic *pokemon);

void LimitIconSpeed(fx32 maxSpeed, u32 slowdownRate, VecFx32 *velocity);
BOOL PointWithinDistance(u32 x, u32 y, u32 distance, const VecFx32 *point);
BOOL VectorIsZero(const VecFx32 *vec);
inline BOOL VectorIsZeroInline(const VecFx32 *vec);
inline void InvertVector(VecFx32 *vec);

void HandleWanderAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void HandleGatherAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void HandleRunAwayAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void HandleShowLikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void HandleShowDislikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void HandleJumpAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void UpdateIconPositions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

BOOL PoketchFriendshipCheckerGraphics_New(FriendshipCheckerGraphics **dest, const FriendshipCheckerData *friendshipData, BgConfig *bgConfig);

void PoketchFriendshipCheckerGraphics_Free(FriendshipCheckerGraphics *graphics);

extern const PoketchTask sFrienshipCheckerTasks[3];

void PoketchFriendshipCheckerGraphics_StartTask(FriendshipCheckerGraphics *graphics, enum FriendshipCheckerGraphicsTask taskID);

BOOL PoketchFriendshipCheckerGraphics_TaskIsNotActive(FriendshipCheckerGraphics *graphics, enum FriendshipCheckerGraphicsTask taskID);

BOOL PoketchFriendshipCheckerGraphics_NoActiveTasks(FriendshipCheckerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_InitGraphics(SysTask *task, void *taskMan);

void ov28_02254CB4(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData)
{
    static const struct {
        u16 x;
        u16 y;
    } initialLocations[] = {
        { 48, 44 },
        { 176, 44 },
        { 48, 92 },
        { 176, 92 },
        { 48, 140 },
        { 176, 140 }
    };
    NARC *pokeIconNarc;

    PoketchTask_LoadPokemonIconLuminancePalette(1);
    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, friendship_checker_NCGR_lz, DS_SCREEN_SUB, POKE_ICON_SIZE * MAX_PARTY_SIZE * TILE_SIZE_4BPP, 0, TRUE, HEAP_ID_POKETCH_APP);

    pokeIconNarc = NARC_ctor(NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, HEAP_ID_POKETCH_APP);

    if (pokeIconNarc) {
        PoketchAnimation_AnimationData animData;
        NNSG2dCharacterData *charData;
        void *ncgrFile;

        animData.animIdx = 0;
        animData.flip = NNS_G2D_RENDERERFLIP_NONE;
        animData.oamPriority = 2;
        animData.hasAffineTransform = TRUE;

        for (int slot = 0; slot < friendshipData->monCount; slot++) {
            ncgrFile = NARC_AllocAndReadWholeMember(pokeIconNarc, friendshipData->party[slot].spriteIdx, HEAP_ID_POKETCH_APP);
            NNS_G2dGetUnpackedCharacterData(ncgrFile, &charData);
            DC_FlushRange(charData->pRawData, POKE_ICON_SIZE * TILE_SIZE_4BPP);
            GXS_LoadOBJ(charData->pRawData, POKE_ICON_SIZE * TILE_SIZE_4BPP * slot, POKE_ICON_SIZE * TILE_SIZE_4BPP);
            Heap_Free(ncgrFile);

            animData.translation.x = (initialLocations[slot].x) << FX32_SHIFT;
            animData.translation.y = (initialLocations[slot].y) << FX32_SHIFT;

            animData.priority = 1;
            graphics->pokemon[slot].iconSprite = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->monAnimData);

            PoketchAnimation_SetSpriteCharNo(graphics->pokemon[slot].iconSprite, POKE_ICON_SIZE * slot);
            PoketchAnimation_SetCParam(graphics->pokemon[slot].iconSprite, 1 + PokeIconPaletteIndex(friendshipData->party[slot].species, friendshipData->party[slot].form, FALSE));

            animData.priority = 0;
            graphics->pokemon[slot].actionSprite = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->heartAnimData);

            if (graphics->pokemon[slot].actionSprite) {
                PoketchAnimation_HideSprite(graphics->pokemon[slot].actionSprite, TRUE);
                PoketchAnimation_SetSpriteCharNo(graphics->pokemon[slot].actionSprite, POKE_ICON_SIZE * MAX_PARTY_SIZE);
                PoketchAnimation_SetCParam(graphics->pokemon[slot].actionSprite, 0);
            } else {
                GF_ASSERT(FALSE);
            }

            graphics->pokemon[slot].flipSprite = SpeciesData_GetSpeciesValue(friendshipData->party[slot].species, SPECIES_DATA_FLIP_SPRITE);
            graphics->pokemon[slot].unused2 = 0;
            graphics->pokemon[slot].bumpedFromRest = FALSE;

            VEC_Set(&graphics->pokemon[slot].position, animData.translation.x, animData.translation.y, 0);
            VEC_Set(&graphics->pokemon[slot].iconOffset, 0, 0, 0);
        }

        NARC_dtor(pokeIconNarc);
    }
}

void SetRandomVelocity(VecFx32 *velocity);

inline void UpdateIconDirection(PokemonGraphic *pokemon);

void SetupIconMovement(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void Task_FreeBackground(SysTask *task, void *taskMan);

void SetupTapState(FriendshipCheckerGraphics *graphics);

void UpdateTapState(FriendshipCheckerGraphics *graphics, enum TapState newTapState);

void ov28_02254F84(SysTask *task, void *taskData);

u32 CheckIfTouchingMon(FriendshipCheckerGraphics *graphics);

BOOL PointWithinDistance(u32 x, u32 y, u32 distance, const VecFx32 *point);

void TapStateIdle(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void TapStateFirstTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void TapStateHeldTooLong(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void TapStateReleasedFirst(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void TapStateDoubleTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void PrintDebugLog(const char *text, ...);

void RunIconActions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void UpdateIconAction(FriendshipCheckerGraphics *graphics, int slot, enum IconActions newAction);

void TriggerJumpSequence(FriendshipCheckerGraphics *graphics);

BOOL NoJumpingMons(FriendshipCheckerGraphics *graphics);

void ShowHeartSprite(FriendshipCheckerGraphics *graphics, int slot);

void ShowShadowSprite(FriendshipCheckerGraphics *graphics, int slot);

void HideActionSprite(FriendshipCheckerGraphics *graphics, int slot);

void LimitIconSpeed(fx32 maxSpeed, u32 slowdownRate, VecFx32 *velocity);

BOOL VectorIsZero(const VecFx32 *vec);

void HandleWanderAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleGatherAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleRunAwayAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleShowLikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleShowDislikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleJumpAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void UpdateIconPositions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

inline BOOL VectorIsZeroInline(const VecFx32 *vec);

inline void InvertVector(VecFx32 *vec);

#include "cutscenes/hall_of_fame.h"

#include <nitro.h>

#include "constants/versions.h"

#include "struct_defs/hall_of_fame_display_data.h"
#include "struct_defs/sprite_animation_frame.h"

#include "bg_window.h"
#include "camera.h"
#include "character_sprite.h"
#include "enums.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "party.h"
#include "play_time.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"

#include "res/text/bank/hall_of_fame.h"

#include "cutscenes/hall_of_fame_dp.h"

void inline inline_ov86_0223CB74(UnkStruct_ov86_0223CAE4 *wk);
BOOL HallOfFame_State_FadeIn(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_FadeOut(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_ShowIndividualPokemon(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_ShowPartyAndPlayer(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_WipeToBlack(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_IsSysTaskDone(HallOfFameMan *hallOfFameMan, int taskID);
void ov86_0223B6CC(SysTask *task, void *data);
SysTask *HallOfFame_ExecuteSysTaskOnVBlank(SysTaskFunc callback, void *param, int priority);
void ov86_0223B74C(HallOfFameMan *hallOfFameMan);
void ov86_0223B8C4(HallOfFameMan *hallOfFameMan);
void ov86_0223B900(HallOfFameMan *hallOfFameMan);
void HallOfFame_InitCamera(HallOfFameMan *hallOfFameMan);
void HallOfFame_DeleteCamera(HallOfFameMan *hallOfFameMan);
void ov86_0223BA44(HallOfFameMan *hallOfFameMan);
void ov86_0223BAC8(HallOfFameMan *hallOfFameMan, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank, NARC *narc);
void HallOfFame_DeleteSprites(HallOfFameMan *hallOfFameMan);
void HallOfFame_ShowPokemonSprite(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_SlideInPokemonSprite(SysTask *task, void *data);
void HallOfFame_ShowPlayerSprite(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_SlideInPlayerSprite(SysTask *task, void *data);
void HallOfFame_SlideFrameHorizontal(SysTask *task, void *data);
void HallOfFame_SlideFrameVertical(SysTask *task, void *data);
void HallOfFame_ExpandFrameHorizontal(SysTask *task, void *data);
void HallOfFame_SlideToBlack(SysTask *task, void *data);
void HallOfFame_ShowPokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_RemovePokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_ShowPlayerFrame(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_ExpandFrame(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_WipeToBlack(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_InitPokemonAnimation(HallOfFameMan *hallOfFameMan, int monIndex, BOOL playCry, int taskID);
void HallOfFame_PlayPokemonAnimation(SysTask *task, void *data);
void HallOfFame_ShowPokemonText(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_PrintPokemonText(SysTask *task, void *data);
void HallOfFame_RemovePokemonText(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_SlideOutPokemonText(SysTask *task, void *data);
void HallOfFame_ShowPlayerText(HallOfFameMan *hallOfFameMan);
void ov69_0222EC60(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_SlideInPartySprites(SysTask *task, void *data);
SysTask *HallOfFame_InitSpotlightsTask(HallOfFameMan *hallOfFameMan);
void ov86_0223CA10(SysTask *task, void *data);
void ov86_0223CA64(SysTask *task, void *data);
void ov86_0223CAA0(SysTask *task, fx16 param1, fx32 param2);
void ov86_0223CB74(SysTask *task, void *data);
void ov86_0223CD00(SysTask *task);
void HallOfFame_FreeSpotlightTasks(SysTask *task);
BOOL ov86_0223CD80(void);
SysTask *HallOfFame_InitConfettiTask(HallOfFameMan *hallOfFameMan);
void HallOfFame_SysTaskDone(SysTask *task);
void HallOfFame_SetConfettiActive(SysTask *task);
void HallOfFame_DoConfettiAnimation(SysTask *task, void *data);
void ov86_0223D220(SysTask *task);
void HallOfFameMovement_Init(HallOfFameMovement *movement, fx32 start, fx32 end, int numSteps);
fx32 HallOfFameMovement_Run(HallOfFameMovement *movement);
BOOL HallOfFameMovement_IsDone(HallOfFameMovement *movement);
int HallOfFame_GetMetStringIndex(HallOfFameMan *hallOfFameMan, Pokemon *mon, const TrainerInfo *trainerInfo);
SysTask *ov86_0223CAE4(HallOfFameSpotlights *spotlights, fx16 param1, fx32 param2, int taskID);

BOOL HallOfFameManager_Init(ApplicationManager *appMan, int *state);

BOOL HallOfFameManager_Exit(ApplicationManager *appMan, int *state);

BOOL HallOfFameManager_Main(ApplicationManager *appMan, int *state);

BOOL HallOfFame_State_FadeIn(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_FadeOut(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_ShowIndividualPokemon(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_ShowPartyAndPlayer(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_WipeToBlack(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_IsSysTaskDone(HallOfFameMan *hallOfFameMan, int taskID);

void ov86_0223B6CC(SysTask *task, void *data);

SysTask *HallOfFame_ExecuteSysTaskOnVBlank(SysTaskFunc callback, void *param, int priority);

void ov86_0223B74C(HallOfFameMan *hallOfFameMan);

void ov86_0223B8C4(HallOfFameMan *hallOfFameMan);

void ov86_0223B900(HallOfFameMan *hallOfFameMan);

void HallOfFame_InitCamera(HallOfFameMan *hallOfFameMan);

void HallOfFame_DeleteCamera(HallOfFameMan *hallOfFameMan);

void ov86_0223BA44(HallOfFameMan *hallOfFameMan);

void ov86_0223BAC8(HallOfFameMan *hallOfFameMan, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank, NARC *narc);

void HallOfFame_DeleteSprites(HallOfFameMan *hallOfFameMan);

void HallOfFameTask_Finish(SysTask *task, void *data);

void HallOfFameTask_Init(HallOfFameTask *hallOfFameTask, void *data, SysTask **task);

void HallOfFameTask_FinishAfterVBlank(HallOfFameTask *hallOfFameTask);

void HallOfFame_ShowPokemonSprite(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_SlideInPokemonSprite(SysTask *task, void *data);

void HallOfFame_ShowPlayerSprite(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_SlideInPlayerSprite(SysTask *task, void *data);

void HallOfFame_SlideFrameHorizontal(SysTask *task, void *data);

void HallOfFame_SlideFrameVertical(SysTask *task, void *data);

void HallOfFame_ExpandFrameHorizontal(SysTask *task, void *data);

void HallOfFame_SlideToBlack(SysTask *task, void *data);

void HallOfFame_ShowPokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_RemovePokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_ShowPlayerFrame(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_ExpandFrame(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_WipeToBlack(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_InitPokemonAnimation(HallOfFameMan *hallOfFameMan, int monIndex, BOOL playCry, int taskID);

void HallOfFame_PlayPokemonAnimation(SysTask *task, void *data);

void HallOfFame_ShowPokemonText(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_PrintTextAtRow(HallOfFamePokemonTextAdder *textAdder, int yOffset);

void HallOfFame_LoadPokemonText(HallOfFamePokemonTextAdder *textAdder);

void HallOfFame_LoadMetString(HallOfFamePokemonTextAdder *textAdder);

void HallOfFame_PrintPokemonText(SysTask *task, void *data);

void HallOfFame_RemovePokemonText(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_SlideOutPokemonText(SysTask *task, void *data);

void HallOfFame_ShowPlayerText(HallOfFameMan *hallOfFameMan);

void ov69_0222EC60(HallOfFameMan *hallOfFameMan, int taskID)
{
    static const VecFx32 initialPositions[] = {
        { FX32_CONST(-40), FX32_CONST(104 - 8), 0 },
        { FX32_CONST(296), FX32_CONST(104 - 8), 0 },
        { FX32_CONST(-40), FX32_CONST(104 - 16), 0 },
        { FX32_CONST(296), FX32_CONST(104 - 16), 0 },
        { FX32_CONST(-40), FX32_CONST(104 - 24), 0 },
        { FX32_CONST(296), FX32_CONST(104 - 24), 0 }
    };
    static const fx32 endPositionsX[] = {
        FX32_CONST(128 + 32),
        FX32_CONST(128 - 32),
        FX32_CONST(128 + 64),
        FX32_CONST(128 - 64),
        FX32_CONST(128 + 96),
        FX32_CONST(128 - 96)
    };
    HallOfFamePartySprites *partySprites = Heap_Alloc(HEAP_ID_HALL_OF_FAME, sizeof(HallOfFamePartySprites));
    int i;

    HallOfFameTask_Init(&partySprites->hallOfFameTask, partySprites, &(hallOfFameMan->tasks[taskID]));

    partySprites->hallOfFameMan = hallOfFameMan;
    partySprites->sprites = hallOfFameMan->monSprites;
    partySprites->monIndex = 0;
    partySprites->delay = 0;
    partySprites->monCount = hallOfFameMan->monCount;

    for (i = 0; i < partySprites->monCount; i++) {
        partySprites->positions[i] = initialPositions[i];
        Sprite_SetPosition(partySprites->sprites[i], &initialPositions[i]);
        Sprite_SetDrawFlag(partySprites->sprites[i], TRUE);
    }

    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        HallOfFameMovement_Init(&partySprites->movements[i], initialPositions[i].x, endPositionsX[i], 8);
    }

    hallOfFameMan->tasks[taskID] = SysTask_Start(HallOfFame_SlideInPartySprites, partySprites, 0);
}

void HallOfFame_SlideInPartySprites(SysTask *task, void *data);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern u32 Unk_ov86_0223D564 __asm__("dp_plat_cutscenes_hall_of_fame_Unk_ov86_0223D564");
#else
extern u32 Unk_ov86_0223D564;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern BOOL Unk_ov86_0223D540 __asm__("dp_plat_cutscenes_hall_of_fame_Unk_ov86_0223D540");
#else
extern BOOL Unk_ov86_0223D540;
#endif

SysTask *HallOfFame_InitSpotlightsTask(HallOfFameMan *hallOfFameMan);

void ov86_0223CA10(SysTask *task, void *data);

void ov86_0223CA64(SysTask *task, void *data);

void ov86_0223CAA0(SysTask *task, fx16 param1, fx32 param2);

SysTask *ov86_0223CAE4(HallOfFameSpotlights *spotlights, fx16 param1, fx32 param2, int taskID);

void inline inline_ov86_0223CB74(UnkStruct_ov86_0223CAE4 *param0);

void ov86_0223CB74(SysTask *task, void *data);

void ov86_0223CD00(SysTask *task);

void HallOfFame_FreeSpotlightTasks(SysTask *task);

BOOL ov86_0223CD80(void);

SysTask *HallOfFame_InitConfettiTask(HallOfFameMan *hallOfFameMan);

void HallOfFame_SysTaskDone(SysTask *task);

void HallOfFame_SetConfettiActive(SysTask *task);

void HallOfFame_DoConfettiAnimation(SysTask *task, void *data);

void ov86_0223D220(SysTask *task);

void HallOfFameMovement_Init(HallOfFameMovement *movement, fx32 start, fx32 end, int numSteps);

fx32 HallOfFameMovement_Run(HallOfFameMovement *movement);

BOOL HallOfFameMovement_IsDone(HallOfFameMovement *movement);

int HallOfFame_GetMetStringIndex(HallOfFameMan *hallOfFameMan, Pokemon *mon, const TrainerInfo *trainerInfo);

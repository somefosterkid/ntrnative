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
void ov69_0222EB4C(HallOfFameMan *hallOfFameMan);
void HallOfFame_ShowPartySprites(HallOfFameMan *hallOfFameMan, int taskID);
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

void ov69_0222EB4C(HallOfFameMan *hallOfFameMan)
{
    int xOffset;

    MessageLoader_GetString(hallOfFameMan->msgLoaderHallOfFame, HallOfFame_Text_LeagueChampionCongratulations, hallOfFameMan->string_1C30);

    xOffset = (256 - Font_CalcStringWidth(FONT_SYSTEM, hallOfFameMan->string_1C30, 0)) / 2;
    Text_AddPrinterWithParamsAndColor(&hallOfFameMan->window, FONT_SYSTEM, hallOfFameMan->string_1C30, xOffset, 4, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    StringTemplate_SetPlayerName(hallOfFameMan->strTemplate, 0, hallOfFameMan->displayData->trainerInfo);

    StringTemplate_SetNumber(hallOfFameMan->strTemplate, 1, TrainerInfo_ID_LowHalf(hallOfFameMan->displayData->trainerInfo), 5, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    StringTemplate_SetNumber(hallOfFameMan->strTemplate, 2, PlayTime_GetHours(hallOfFameMan->displayData->playTime), 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetNumber(hallOfFameMan->strTemplate, 3, PlayTime_GetMinutes(hallOfFameMan->displayData->playTime), 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    MessageLoader_GetString(hallOfFameMan->msgLoaderHallOfFame, HallOfFame_Text_PlayerInfo, hallOfFameMan->string_1C4C);
    StringTemplate_Format(hallOfFameMan->strTemplate, hallOfFameMan->string_1C30, hallOfFameMan->string_1C4C);

    xOffset = (256 - Font_CalcStringWidth(FONT_SYSTEM, hallOfFameMan->string_1C30, 0)) / 2;
    Text_AddPrinterWithParamsAndColor(&hallOfFameMan->window, FONT_SYSTEM, hallOfFameMan->string_1C30, xOffset, 172, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    Window_LoadTiles(&hallOfFameMan->window);
}

void HallOfFame_ShowPartySprites(HallOfFameMan *hallOfFameMan, int taskID);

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

#include "battle/battle_display.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle/battle_anim.h"
#include "constants/battle/battle_controller.h"
#include "constants/battle/battle_script.h"
#include "constants/heap.h"
#include "constants/sound.h"
#include "constants/species.h"
#include "generated/battle_boot_states.h"
#include "generated/battle_message_tags.h"
#include "generated/items.h"
#include "generated/trainer_classes.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/fraction.h"
#include "struct_defs/move_animation.h"
#include "struct_defs/sprite_animation_frame.h"
#include "struct_defs/trainer.h"

#include "battle/battle_anim_battler_context.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_lib.h"
#include "battle/battle_main.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/healthbox.h"
#include "battle/idle_bounce_anim.h"
#include "battle/message_defs.h"
#include "battle/party_gauge.h"
#include "battle/trainer_ai.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/const_ov12_0223B0A0.h"
#include "battle_anim/ov12_02235E94.h"
#include "battle_anim/ov12_02237EFC.h"
#include "battle_anim/ov12_022380BC.h"
#include "battle_anim/struct_ball_rotation_decl.h"
#include "battle_anim/struct_ov12_02223764.h"
#include "battle_anim/struct_ov12_02235FE0_decl.h"
#include "battle_anim/struct_ov12_02236030.h"
#include "battle_anim/struct_ov12_02237728.h"
#include "battle_anim/struct_ov12_02237F38.h"
#include "battle_anim/struct_ov12_022380DC.h"
#include "battle_sub_menus/battle_bag.h"
#include "battle_sub_menus/battle_bag_utils.h"
#include "battle_sub_menus/battle_party.h"

#include "assert.h"
#include "bg_window.h"
#include "brightness_controller.h"
#include "character_sprite.h"
#include "enums.h"
#include "flags.h"
#include "heap.h"
#include "item.h"
#include "message.h"
#include "move_table.h"
#include "narc.h"
#include "palette.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "unk_0201567C.h"

#include "res/text/bank/battle_strings.h"

typedef struct TrainerEncounterData {
    BattleSystem *battleSys;
    Terrain *terrain;
    ManagedSprite *managedSprite;
    u8 command;
    u8 battler;
    u8 state;
    u8 face;
    s16 targetX;
    u16 ballFlashStarted : 1;
    u16 padding_12_1 : 15;
    int battlerType;
    int delay;
    int enterFrameCount;
} TrainerEncounterData;

static void Task_SetEncounter(SysTask *task, void *data);
static void Task_SetGiratinaEncounter(SysTask *task, void *data);
static void Task_ShowEncounter(SysTask *task, void *data);
static void Task_ShowPokemon(SysTask *task, void *data);
static void Task_ReturnPokemon(SysTask *task, void *data);
static void Task_OpenCaptureBall(SysTask *task, void *data);
static void Task_SetTrainerEncounter(SysTask *task, void *data);
static void Task_ThrowTrainerBall(SysTask *task, void *data);
static void Task_SlideTrainerOut(SysTask *task, void *data);
static void Task_SlideHealthBoxIn(SysTask *task, void *data);
static void Task_SlideHealthBoxOut(SysTask *task, void *data);
static void Task_PlayerSetCommandSelection(SysTask *task, void *data);
static void Task_TrainerSetCommandSelection(SysTask *task, void *data);
static void Task_LinkSetCommandSelection(SysTask *task, void *data);
static void Task_SafariPokemonSetCommandSelection(SysTask *task, void *data);
static void Task_PalParkPokemonSetCommandSelection(SysTask *task, void *data);
static void Task_RecordingSetCommandSelection(SysTask *task, void *data);
static void Task_PlayerShowMoveSelectMenu(SysTask *task, void *data);
static void Task_TrainerShowMoveSelectMenu(SysTask *task, void *data);
static void Task_LinkShowMoveSelectMenu(SysTask *task, void *data);
static void Task_RecordingShowMoveSelectMenu(SysTask *task, void *data);
static void Task_PlayerShowTargetSelectMenu(SysTask *task, void *data);
static void Task_TrainerShowTargetSelectMenu(SysTask *task, void *data);
static void Task_LinkShowTargetSelectMenu(SysTask *task, void *data);
static void Task_RecordingShowTargetSelectMenu(SysTask *task, void *data);
static void Task_PlayerShowBagMenu(SysTask *task, void *data);
static void Task_TrainerShowBagMenu(SysTask *task, void *data);
static void Task_LinkShowBagMenu(SysTask *task, void *data);
static void Task_RecordingShowBagMenu(SysTask *task, void *data);
static void Task_PlayerShowPartyMenu(SysTask *task, void *data);
static void Task_TrainerShowPartyMenu(SysTask *task, void *data);
static void Task_LinkShowPartyMenu(SysTask *task, void *data);
static void Task_RecordingShowPartyMenu(SysTask *task, void *data);
static void Task_PlayerShowYesNoMenu(SysTask *task, void *data);
static void Task_TrainerShowYesNoMenu(SysTask *task, void *data);
static void Task_LinkShowYesNoMenu(SysTask *task, void *data);
static void Task_RecordingShowYesNoMenu(SysTask *task, void *data);
static void Task_SetMoveAnimation(SysTask *task, void *data);
static void Task_FlickerBattler(SysTask *task, void *data);
static void Task_UpdateHPGauge(SysTask *task, void *data);
static void Task_UpdateExpGauge(SysTask *task, void *data);
static void Task_PlayFaintingSequence(SysTask *task, void *data);
static void Task_FadeOut(SysTask *task, void *data);
static void Task_ToggleVanish(SysTask *task, void *data);
static void Task_PlayLevelUpAnimation(SysTask *task, void *data);
static void Task_WaitForBattleMessagePrint(SysTask *task, void *data);
static void Task_WaitForAlertMessagePrint(SysTask *task, void *data);
static void SysTask_SetupUI(SysTask *task, void *data);
static void Task_ForgetMove(SysTask *task, void *data);
static void Task_SetMosaic(SysTask *task, void *data);
static void Task_ShowPartyGauge(SysTask *task, void *data);
static void Task_HidePartyGauge(SysTask *task, void *data);
static void Task_SpriteToOAM(SysTask *task, void *data);
static void Task_OAMToSprite(SysTask *task, void *data);
static PokemonSprite *BattleDisplay_NewPokemonSprite(BattleSystem *battleSys, PokemonSpriteManager *monSpriteMan, PokemonSpriteTemplate *spriteTemplate, int x, int y, int z, int yOffset, int height, int xOffset, int shadowSize, int battler, SpriteAnimFrame *animFrames, PokemonSpriteCallback *callback);
static void LoadRecallMessage(BattleSystem *battleSys, BattlerData *battlerData, RecallMsgMessage *message, BattleMessage *battleMsg);
static void LoadSendOutMessage(BattleSystem *battleSys, BattlerData *battlerData, SendOutMsgMessage *message, BattleMessage *battleMsg);
static void LoadBattleStartMessage(BattleSystem *battleSys, BattlerData *battlerData, BattleMessage *battleMsg);
static void LoadLeadMonMessage(BattleSystem *battleSys, BattlerData *battlerData, LeadMonMsgMessage *message, BattleMessage *battleMsg);
static void LoadResultMessage(BattleSystem *battleSys, BattlerData *battlerData, BattleMessage *battleMsg);
static void LoadEscapeMessage(BattleSystem *battleSys, BattlerData *battlerData, EscapeMsgMessage *message, BattleMessage *battleMsg);
static void LoadForfeitMessage(BattleSystem *battleSys, BattlerData *battlerData, BattleMessage *battleMsg);
static ManagedSprite *BattleDisplay_NewManagedSpriteTrainer(BattleSystem *battleSys, int side, int trainerClass, int battlerType, s16 x, s16 y);
static void BattleDisplay_PlayMoveAnimation(BattleSystem *battleSys, BattlerData *battlerData, BattleAnimSystem *battleAnimSystem, MoveAnimation *animation);
static void BattleDisplay_PopulateBattlerContext(BattleSystem *battleSys, MoveAnimation *animation, BattlerSpriteContext *battlerSpriteCtx, int battler);
static void BattleDisplay_GetAnimHideFlags(u8 *hideHealthboxes, u8 *hideShadows, int animMode, int secondaryAnimID, u16 move);
static BOOL BattleDisplay_AdvanceTrainerThrowAnim(TrainerEncounterData *trainerEncounterData, ManagedSprite *unused);
static void SysTask_ScreenFlashForThrow(SysTask *task, void *data);
static void BattleDisplay_StopPlayback(BattleSystem *battleSys);
static void BattleDisplay_StopPlaybackAlt(BattleSystem *battleSys);
static u8 BattleDisplay_GetLinkTrainerClass(BattleSystem *battleSys, u8 battler, u8 trainerClass);

extern const u16 sFadeColors[17];


typedef struct SlideTrainerInDataDP {
    BattleSystem *battleSys;
    PokemonSprite *sprite;
    u8 command;
    u8 battler;
    u8 state;
    u8 face;
    s16 x;
    u16 unused;
} SlideTrainerInDataDP;

void Task_SlideTrainerIn(SysTask *task, void *data)
{
    SlideTrainerInDataDP *slideTrainerInData = data;
    s16 x;

    switch (slideTrainerInData->state) {
    case 0:
        if (slideTrainerInData->face == FACE_BACK) {
            PokemonSprite_AddAttribute(slideTrainerInData->sprite, MON_SPRITE_X_CENTER, 5);
            x = slideTrainerInData->x;

            if (PokemonSprite_GetAttribute(slideTrainerInData->sprite, MON_SPRITE_X_CENTER) >= x) {
                PokemonSprite_SetAttribute(slideTrainerInData->sprite, MON_SPRITE_X_CENTER, x);
                slideTrainerInData->state++;
            }
        } else {
            PokemonSprite_AddAttribute(slideTrainerInData->sprite, MON_SPRITE_X_CENTER, -5);
            x = slideTrainerInData->x;

            if (PokemonSprite_GetAttribute(slideTrainerInData->sprite, MON_SPRITE_X_CENTER) <= x) {
                PokemonSprite_SetAttribute(slideTrainerInData->sprite, MON_SPRITE_X_CENTER, x);
                slideTrainerInData->state++;
            }
        }
        break;
    case 1:
        BattleController_EmitClearCommand(slideTrainerInData->battleSys, slideTrainerInData->battler, slideTrainerInData->command);
        Heap_Free(data);
        SysTask_Done(task);
        break;
    }
}

#include "battle/battle_main.h"

#include <dwc.h>
#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_controller.h"
#include "constants/communication/comm_error.h"
#include "constants/heap.h"
#include "generated/game_records.h"
#include "generated/trainer_classes.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/link_battle_comm_state.h"

#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_display.h"
#include "battle/battle_io_command.h"
#include "battle/battle_lib.h"
#include "battle/battle_main.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/healthbox.h"
#include "battle/stop_recording_task_data.h"
#include "battle/terrain.h"
#include "battle_anim/battle_anim_system.h"
#include "overlay010/ov10_0221F800.h"
#include "overlay011/particle_helper.h"

#include "bag.h"
#include "bg_window.h"
#include "cell_transfer.h"
#include "comm_manager.h"
#include "communication_system.h"
#include "evolution.h"
#include "field_battle_data_transfer.h"
#include "flags.h"
#include "font.h"
#include "font_special_chars.h"
#include "g3d_pipeline.h"
#include "game_options.h"
#include "game_overlay.h"
#include "game_records.h"
#include "graphics.h"
#include "gx_layers.h"
#include "hardware_palette.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "render_text.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "trainer_info.h"
#include "unk_0202419C.h"
#include "unk_0202F1D4.h"
#include "unk_02033200.h"
#include "unk_020363E8.h"
#include "unk_02038F8C.h"
#include "unk_0207A6DC.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"

#include "res/text/bank/battle_strings.h"

FS_EXTERN_OVERLAY(overlay10);
FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
FS_EXTERN_OVERLAY(battle_sub_menus);
FS_EXTERN_OVERLAY(trainer_ai);
FS_EXTERN_OVERLAY(pokedex);

extern const u32 BattleServerVersion;

static void BattleMain_InitGraphics(ApplicationManager *appMan);
static int BattleMain_ExecuteBattlerCommands(ApplicationManager *appMan);
static void BattleMain_CopyBattleSysToDTOAndFree(ApplicationManager *appMan);
static BOOL BattleMain_InitPartnerIntro(ApplicationManager *appMan);
static BOOL BattleMain_WaitPartnerIntro(ApplicationManager *appMan);
static BOOL BattleMain_InitTrainerIntro(ApplicationManager *appMan);
static BOOL BattleMain_WaitTrainerIntro(ApplicationManager *appMan);
static BOOL BattleMain_HandleLinkBattleResult(ApplicationManager *appMan);
static BOOL BattleMain_WaitLinkBattleEnd(ApplicationManager *appMan);
static void BattleMain_InitLinkCommScreen(ApplicationManager *appMan, FieldBattleDTO *dto);
static BOOL BattleMain_HandleLinkCommHandshake(ApplicationManager *appMan);
static void BattleMain_FreeeLinkCommScreen(ApplicationManager *appMan);
static void BattleMain_InitBattleGraphics(BattleSystem *battleSys, BgConfig *bgConfig);
static void BattleMain_InitTerrains(BattleSystem *battleSys);
static void BattleMain_FreeBgLayers(BgConfig *bgConfig);
static void Dummy_0223C2BC(BattleSystem *battleSys);
void BattleSys_New(BattleSystem *battleSys, FieldBattleDTO *dto);
void BattleMain_InitParticleSystem(void);
void BattleMain_VBlankCallback(void *inBattleSys);
void BattleMain_LinkCommVBlankCallback(void *inBattleSys);
void SysTask_DrawSprites(SysTask *task, void *inBattleSys);
void SysTask_UpdateRedHPSound(SysTask *task, void *inBattleSys);
G3DPipelineBuffers *InitG3DPipelineBuffers(void);
void FreeG3DPipelineBuffers(G3DPipelineBuffers *pipelineBuffers);
void G3DPipeline_SetupCallback(void);
static void BattleSys_SetRenderControlFlags(BattleSystem *battleSys);
void SysTask_FlyInMessageBox(SysTask *task, void *inBattleSys);
BOOL TrainerIsGymLeaderE4OrChampion(u16 trainerClass);
static void BattleMain_AssignRecordingRoles(BattleSystem *battleSys, FieldBattleDTO *dto);
static void BattleMain_SetNetworkIconStrength(void);

extern const RenderOamTemplate sOamTemplate;

extern const CharTransferTemplateWithModes sTransferTemplate;

extern const SpriteResourceCapacities sCapacities;

enum BattleState {
    BATTLE_STATE_CREATE_HEAP,
    BATTLE_STATE_INIT_LINK_COMM,
    BATTLE_STATE_WAIT_LINK_COMM,
    BATTLE_STATE_INIT_PARTNER_INTRO,
    BATTLE_STATE_WAIT_PARTNER_INTRO,
    BATTLE_STATE_INIT_TRAINER_INTRO,
    BATTLE_STATE_WAIT_TRAINER_INTRO,
    BATTLE_STATE_SYNC_BATTLE_START,
    BATTLE_STATE_INIT_GRAPHICS,
    BATTLE_STATE_MAIN,
    BATTLE_STATE_HANDLE_BATTLE_RESULT,
    BATTLE_STATE_LINK_BATTLE_END,
    BATTLE_STATE_LINK_BATTLE_FINISH,
    BATTLE_STATE_CHECK_EVOLUTION,
    BATTLE_STATE_WAIT_FOR_EVOLUTION,
    BATTLE_STATE_FINISH,
};

BOOL Battle_Main(ApplicationManager *appMan, int *state);

void BattleSystem_EnterSubMenu(BattleSystem *battleSys);

void BattleSystem_FreeGraphics(BattleSystem *battleSys);

void BattleSystem_ExitSubMenu(BattleSystem *battleSys);

void BattleSystem_HideBattleScreen(BattleSystem *battleSys);

void BattleSystem_SetupBattleScreen(BattleSystem *battleSys);

void BattleSystem_LoadFightOverlay(BattleSystem *battleSys, int flags);

// clang-format off
extern const int sBackgroundColors[][3];
// clang-format on

void BattleMain_InitGraphics(ApplicationManager *appMan);

int BattleMain_ExecuteBattlerCommands(ApplicationManager *appMan);

void BattleMain_CopyBattleSysToDTOAndFree(ApplicationManager *appMan);

void BattleMain_InitBattleGraphics(BattleSystem *battleSys, BgConfig *bgConfig);

void BattleMain_InitTerrains(BattleSystem *battleSys);

void BattleMain_FreeBgLayers(BgConfig *bgConfig);

void Dummy_0223C2BC(BattleSystem *battleSys) // CLEANUP: remove
;

extern const u8 sSingleBattleBattlerTypes[2];

extern const u8 sLinkSingleBattleBattlerTypes[2][MAX_BATTLERS / 2];

extern const u8 sDoubleBattleBattlerTypes[4];

extern const u8 sLinkDoubleBattleBattlerTypes[2][MAX_BATTLERS];

extern const u8 sLink2vs2BattleBattlerTypes[4][MAX_BATTLERS];

void BattleSys_New(BattleSystem *battleSys, FieldBattleDTO *dto);

BOOL TrainerIsGymLeaderE4OrChampion(u16 trainerClass)
{
    switch (trainerClass) {
    case TRAINER_CLASS_LEADER_ROARK:
    case TRAINER_CLASS_LEADER_GARDENIA:
    case TRAINER_CLASS_LEADER_WAKE:
    case TRAINER_CLASS_LEADER_MAYLENE:
    case TRAINER_CLASS_LEADER_FANTINA:
    case TRAINER_CLASS_LEADER_CANDICE:
    case TRAINER_CLASS_LEADER_BYRON:
    case TRAINER_CLASS_LEADER_VOLKNER:
    case TRAINER_CLASS_ELITE_FOUR_AARON:
    case TRAINER_CLASS_ELITE_FOUR_BERTHA:
    case TRAINER_CLASS_ELITE_FOUR_FLINT:
    case TRAINER_CLASS_ELITE_FOUR_LUCIAN:
    case TRAINER_CLASS_CHAMPION_CYNTHIA:
        return TRUE;
        break;
    }

    return FALSE;
}

G3DPipelineBuffers *InitG3DPipelineBuffers(void)
{
    return G3DPipeline_Init(
        HEAP_ID_BATTLE,
        TEXTURE_VRAM_SIZE_256K,
        PALETTE_VRAM_SIZE_32K,
        G3DPipeline_SetupCallback);
}

void G3DPipeline_SetupCallback(void)
{
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, TRUE);

    G2_SetBG0Priority(1);
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(TRUE);
    G3X_AlphaTest(FALSE, 0);
    G3X_AlphaBlend(TRUE);
    G3X_EdgeMarking(FALSE);
    G3X_SetFog(FALSE, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
    G3X_SetClearColor(GX_RGB(0, 0, 0), 0, G3X_DEPTH_MAX, 63, 0);
    G3_ViewPort(0, 0, HW_LCD_WIDTH - 1, HW_LCD_HEIGHT - 1);
}

void FreeG3DPipelineBuffers(G3DPipelineBuffers *pipelineBuffers)
{
    G3DPipelineBuffers_Free(pipelineBuffers);
}

void BattleMain_InitParticleSystem(void)
{
    NNSGfdTexKey texKey = NNS_GfdAllocTexVram(0x2000 * 4, 0, 0);
    NNSGfdPlttKey plttKey = NNS_GfdAllocPlttVram(0x20 * (4 + 2), 0, 0);

    GF_ASSERT(texKey != NNS_GFD_ALLOC_ERROR_TEXKEY);
    GF_ASSERT(plttKey != NNS_GFD_ALLOC_ERROR_PLTTKEY);

    ParticleSystem_ZeroAll();
}

void BattleMain_VBlankCallback(void *inBattleSys);

void BattleMain_LinkCommVBlankCallback(void *commState);

void SysTask_DrawSprites(SysTask *task, void *inBattleSys);

void SysTask_UpdateRedHPSound(SysTask *task, void *inBattleSys);

void SysTask_FlyInMessageBox(SysTask *task, void *inBattleSys);

void NitroStaticInit(void);

void BattleMain_InitLinkCommScreen(ApplicationManager *appMan, FieldBattleDTO *dto);

BOOL BattleMain_HandleLinkCommHandshake(ApplicationManager *appMan);

void BattleMain_FreeeLinkCommScreen(ApplicationManager *appMan);

BOOL BattleMain_InitPartnerIntro(ApplicationManager *appMan);

BOOL BattleMain_WaitPartnerIntro(ApplicationManager *appMan);

BOOL BattleMain_InitTrainerIntro(ApplicationManager *appMan);

BOOL BattleMain_WaitTrainerIntro(ApplicationManager *appMan);

BOOL BattleMain_HandleLinkBattleResult(ApplicationManager *appMan);

BOOL BattleMain_WaitLinkBattleEnd(ApplicationManager *appMan);

void BattleSys_SetRenderControlFlags(BattleSystem *battleSys);

void BattleMain_AssignRecordingRoles(BattleSystem *battleSys, FieldBattleDTO *dto);

void BattleMain_SetNetworkIconStrength(void);

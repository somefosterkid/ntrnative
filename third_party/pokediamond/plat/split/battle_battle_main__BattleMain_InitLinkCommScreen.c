#include "pch/global_pch.h"
#define ApplicationManager_NewData OverlayManager_CreateAndGetData
#define BgConfig_New BgConfig_Alloc
#define Bg_ClearTilemap BgClearTilemapBufferAndCommit
#define Bg_InitFromTemplate InitBgFromTemplate
#define GXLayers_DisableEngineALayers GfGfx_DisableEngineAPlanes
#define GXLayers_EngineAToggleLayers GfGfx_EngineATogglePlanes
#define GXLayers_SetBanks GfGfx_SetBanks
#define GXLayers_TurnBothDispOn GfGfx_BothDispOn
#define MessageLoader_Free DestroyMsgData
#define MessageLoader_GetString ReadMsgDataIntoString
#define MessageLoader_Init NewMsgDataFromNarc
#define Options_Frame Options_GetFrame
#define PaletteData_AllocBuffer PaletteData_AllocBuffers
#define PaletteData_FillBufferRange PaletteData_FillPalette
#define PaletteData_LoadBufferFromFileStart PaletteData_LoadNarc
#define SetAllGraphicsModes SetBothScreensModesAndDisable
#define SetVBlankCallback Main_SetVBlankIntrCB
#define String_Free String_Delete
#define String_Init String_New
#define Text_AddPrinterWithParams AddTextPrinterParameterized
#define Window_Add AddWindowParameterized
#define Window_AddWaitDial WaitingIcon_New
#define Window_DrawMessageBoxWithScrollCursor DrawFrameAndWindow2
#define Window_FillTilemap FillWindowPixelBuffer
#define Window_New AllocWindows
#define sub_0207A744 sub_0206BFF0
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
void BattleMain_CopyBattleSysToDTOAndFree(ApplicationManager *appMan);
static BOOL BattleMain_InitPartnerIntro(ApplicationManager *appMan);
static BOOL BattleMain_WaitPartnerIntro(ApplicationManager *appMan);
static BOOL BattleMain_InitTrainerIntro(ApplicationManager *appMan);
static BOOL BattleMain_WaitTrainerIntro(ApplicationManager *appMan);
static BOOL BattleMain_HandleLinkBattleResult(ApplicationManager *appMan);
static BOOL BattleMain_WaitLinkBattleEnd(ApplicationManager *appMan);
void BattleMain_InitLinkCommScreen(ApplicationManager *appMan, FieldBattleDTO *dto);
static BOOL BattleMain_HandleLinkCommHandshake(ApplicationManager *appMan);
static void BattleMain_FreeeLinkCommScreen(ApplicationManager *appMan);
void BattleMain_InitBattleGraphics(BattleSystem *battleSys, BgConfig *bgConfig);
void BattleMain_InitTerrains(BattleSystem *battleSys);
void BattleMain_FreeBgLayers(BgConfig *bgConfig);
void Dummy_0223C2BC(BattleSystem *battleSys);
static void BattleSys_New(BattleSystem *battleSys, FieldBattleDTO *dto);
static void BattleMain_InitParticleSystem(void);
static void BattleMain_VBlankCallback(void *inBattleSys);
static void BattleMain_LinkCommVBlankCallback(void *inBattleSys);
static void SysTask_DrawSprites(SysTask *task, void *inBattleSys);
static void SysTask_UpdateRedHPSound(SysTask *task, void *inBattleSys);
static G3DPipelineBuffers *InitG3DPipelineBuffers(void);
static void FreeG3DPipelineBuffers(G3DPipelineBuffers *pipelineBuffers);
static void G3DPipeline_SetupCallback(void);
static void BattleSys_SetRenderControlFlags(BattleSystem *battleSys);
static void SysTask_FlyInMessageBox(SysTask *task, void *inBattleSys);
static BOOL TrainerIsGymLeaderE4OrChampion(u16 trainerClass);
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

BOOL TrainerIsGymLeaderE4OrChampion(u16 trainerClass);

G3DPipelineBuffers *InitG3DPipelineBuffers(void);

void G3DPipeline_SetupCallback(void);

void FreeG3DPipelineBuffers(G3DPipelineBuffers *pipelineBuffers);

void BattleMain_InitParticleSystem(void);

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

#include "network_icon.h"
// D/P: the local initializers live in the shared battle_main rodata blob (asm data file)
extern const GXBanks ov11_0225DA40;
extern const GraphicsModes ov11_0225D9B8;
extern const BgTemplate ov11_0225DA04;

void BattleMain_InitLinkCommScreen(ApplicationManager *appMan, FieldBattleDTO *dto)
{
    LinkBattleCommState *linkBattleCommState = ApplicationManager_NewData(appMan, sizeof(LinkBattleCommState), HEAP_ID_BATTLE);

    linkBattleCommState->dto = dto;
    linkBattleCommState->recvCount = 0;
    linkBattleCommState->handshakeStep = 0;
    linkBattleCommState->syncTimer = 0;
    linkBattleCommState->paletteData = PaletteData_New(HEAP_ID_BATTLE);

    PaletteData_SetAutoTransparent(linkBattleCommState->paletteData, TRUE);
    PaletteData_AllocBuffer(linkBattleCommState->paletteData, PLTTBUF_MAIN_BG, 0x200, HEAP_ID_BATTLE);
    PaletteData_FillBufferRange(linkBattleCommState->paletteData, PLTTBUF_MAIN_BG, PLTTSEL_BOTH, 0, 0, 256);

    linkBattleCommState->bgConfig = BgConfig_New(HEAP_ID_BATTLE);
    linkBattleCommState->window = Window_New(HEAP_ID_BATTLE, 1);

    sub_0207A744(linkBattleCommState);
    GXLayers_DisableEngineALayers();

    GXBanks banks = ov11_0225DA40;

    GXLayers_SetBanks(&banks);

    MI_CpuClear32((void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClear32((void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClear32((void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClear32((void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClear16((void *)HW_BG_PLTT, HW_BG_PLTT_SIZE);

    GraphicsModes graphicsModes = ov11_0225D9B8;

    SetAllGraphicsModes(&graphicsModes);

    BgTemplate bgTemplate = ov11_0225DA04;

    Bg_InitFromTemplate(linkBattleCommState->bgConfig, BG_LAYER_MAIN_1, &bgTemplate, 0);
    Bg_ClearTilemap(linkBattleCommState->bgConfig, BG_LAYER_MAIN_1);

    int frame = Options_Frame(dto->options);

    ReplaceTransparentTiles(linkBattleCommState->bgConfig, 1, 1, 10, (u8)frame, HEAP_ID_BATTLE);
    PaletteData_LoadBufferFromFileStart(linkBattleCommState->paletteData, NARC_INDEX_GRAPHIC__PL_FONT, 7, HEAP_ID_BATTLE, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(11));
    PaletteData_LoadBufferFromFileStart(linkBattleCommState->paletteData, NARC_INDEX_GRAPHIC__PL_WINFRAME, GetMessageBoxPaletteNARCMember(frame), HEAP_ID_BATTLE, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(10));
    PaletteData_FillBufferRange(linkBattleCommState->paletteData, PLTTBUF_MAIN_BG, PLTTSEL_FADED, 0, 0, 256);

    GXLayers_TurnBothDispOn();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);
    Window_Add(linkBattleCommState->bgConfig, linkBattleCommState->window, 1, 2, 0x13, 27, 4, 11, (18 + 12) + 1);
    Window_FillTilemap(linkBattleCommState->window, 0xFF);
    Window_DrawMessageBoxWithScrollCursor(linkBattleCommState->window, 0, 1, 10);


    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 324, HEAP_ID_BATTLE);
    String *string = String_Init(0x100, HEAP_ID_BATTLE);

    MessageLoader_GetString(msgLoader, 923, string);
    Text_AddPrinterWithParams(linkBattleCommState->window, FONT_MESSAGE, string, 0, 0, 0, NULL);

    String_Free(string);
    MessageLoader_Free(msgLoader);

    SetVBlankCallback(BattleMain_LinkCommVBlankCallback, linkBattleCommState);
    PaletteData_StartFade(linkBattleCommState->paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_MAIN_OBJ_F, 0xFFFF, 0, 16, 0, 0);

    linkBattleCommState->waitDial = Window_AddWaitDial(linkBattleCommState->window, 1);

    NetworkIcon_Init();
}

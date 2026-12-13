/* ov11_0222DB50: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle_anim/battle_anim_system.h"
#include "bg_window.h"
#include "cell_transfer.h"
#include "char_transfer.h"
#include "communication_system.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "font.h"
#include "font_special_chars.h"
#include "g3d_pipeline.h"
#include "hardware_palette.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "nitro/fx/fx.h"
#include "nitro/gx/gx.h"
#include "nitro/rtc/ARM9/api.h"
#include "nnsys/g2d/g2d_Image.h"
#include "overlay_manager.h"
#include "palette.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "render_window.h"
#include "rtc.h"
#include "spl_resource.h"
#include "sprite_system.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/battle_system.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "touch_pad.h"
#include "unk_0201567C.h"
#include "vram_transfer.h"

#include "battle/battle_main.h"
#include <nitro.h>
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
#include "system.h"
#include "rtc.h"

extern const RenderOamTemplate ov11_0225DA20;
extern const CharTransferTemplateWithModes ov11_0225D9D8;
extern const SpriteResourceCapacities ov11_0225D9EC;
extern const int ov11_0225DB88[][3];

void SysTask_DrawSprites(SysTask *task, void *data);

void SysTask_UpdateRedHPSound(SysTask *task, void *data);

void SysTask_FlyInMessageBox(SysTask *task, void *data);
void BattleMain_InitBattleGraphics(BattleSystem *battleSys, BgConfig *bgConfig);
void BattleMain_InitParticleSystem(void);
void BattleMain_InitTerrains(BattleSystem *battleSys);
void BattleSys_SetRenderControlFlags(BattleSystem *battleSys);
G3DPipelineBuffers *InitG3DPipelineBuffers(void);

void ov11_0222DB50(ApplicationManager *appMan)
{
    BattleSystem *battleSys = ApplicationManager_Data(appMan);
    int idx;
    RTCDate date;
    RTCTime time;

    MI_CpuClear16((void *)GetHardwareMainBgPaletteAddress(), GetHardwareMainBgPaletteSize());
    MI_CpuClear16((void *)GetHardwareSubBgPaletteAddress(), GetHardwareSubBgPaletteSize());

    battleSys->seedLCRNG = LCRNG_GetSeed();

    GetCurrentDateTime(&date, &time);
    u32 seed = date.year + date.month * 0x100 * date.day * 0x10000 + time.hour * 0x10000 + (time.minute + time.second) * 0x1000000 + gSystem.vblankCounter;
    LCRNG_SetSeed(seed);

    battleSys->pipelineBuffers = InitG3DPipelineBuffers();

    DisableHBlank();
    Font_InitManager(FONT_SUBSCREEN, HEAP_ID_BATTLE);

    battleSys->specialCharsHP = FontSpecialChars_Init(14, 1, 15, HEAP_ID_BATTLE);

    battleSys->specialCharsLevel = battleSys->specialCharsHP;
    battleSys->paletteData = PaletteData_New(HEAP_ID_BATTLE);

    PaletteData_SetAutoTransparent(battleSys->paletteData, TRUE);
    PaletteData_AllocBuffer(battleSys->paletteData, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_BATTLE);
    PaletteData_AllocBuffer(battleSys->paletteData, PLTTBUF_SUB_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_BATTLE);
    PaletteData_AllocBuffer(battleSys->paletteData, PLTTBUF_MAIN_OBJ, PALETTE_SIZE_BYTES * 14, HEAP_ID_BATTLE);
    PaletteData_AllocBuffer(battleSys->paletteData, PLTTBUF_SUB_OBJ, PALETTE_SIZE_BYTES * 16, HEAP_ID_BATTLE);

    battleSys->bgConfig = BgConfig_New(HEAP_ID_BATTLE);
    battleSys->windows = Window_New(HEAP_ID_BATTLE, 3);

    for (idx = 0; idx < 4; idx++) {
        battleSys->pokemonSpriteDataArray[idx].tiles = Heap_Alloc(HEAP_ID_BATTLE, 32 * 10 * 10);
    }

    VramTransfer_New(64, HEAP_ID_BATTLE);

    battleSys->btlSubscreen = BattleSubscreen_New(battleSys, BattleSystem_GetTrainerGender(battleSys, CommSys_CurNetId()));

    BattleMain_InitBattleGraphics(battleSys, battleSys->bgConfig);

    Window_Add(battleSys->bgConfig, &battleSys->windows[0], 1, 2, 0x13, 27, 4, 11, (18 + 12) + 1);
    Window_FillTilemap(&battleSys->windows[0], 0xFF);
    Window_DrawMessageBoxWithScrollCursor(&battleSys->windows[0], 0, 1, 10);

    battleSys->spriteSys = SpriteSystem_Alloc(HEAP_ID_BATTLE);

    SpriteSystem_Init(battleSys->spriteSys, &ov11_0225DA20, &ov11_0225D9D8, 16 + 16);
    ReserveVramForWirelessIconChars(NNS_G2D_VRAM_TYPE_2DMAIN, GX_OBJVRAMMODE_CHAR_1D_64K);
    ReserveSlotsForWirelessIconPalette(NNS_G2D_VRAM_TYPE_2DMAIN);

    battleSys->spriteMan = SpriteManager_New(battleSys->spriteSys);

    SpriteSystem_InitSprites(battleSys->spriteSys, battleSys->spriteMan, 64 + 64);
    SpriteSystem_InitManagerWithCapacities(battleSys->spriteSys, battleSys->spriteMan, &ov11_0225D9EC);
    SetSubScreenViewRect(SpriteSystem_GetRenderer(battleSys->spriteSys), 0, (192 + 80) << FX32_SHIFT);

    BattleSubscreen_LoadGraphics(battleSys->btlSubscreen);
    BattleSubscreen_SetupBackground(battleSys->btlSubscreen, 0, 1, 0);
    BattleSubscreen_LoadSprites(battleSys->btlSubscreen);

    battleSys->monSpriteMan = PokemonSpriteManager_New(HEAP_ID_BATTLE);
    PokemonSpriteManager_SetPlttBaseAddrAndSize(battleSys->monSpriteMan, 0, PALETTE_SIZE_BYTES * 6);

    BattleSystem_CreateHealthboxes(battleSys);
    BattleMain_InitParticleSystem();

    battleSys->battleAnimSys = BattleAnimSystem_New(HEAP_ID_BATTLE);

    BattleMain_InitTerrains(battleSys);

    EnableTouchPad();
    InitializeTouchPad(4);

    battleSys->msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 324, HEAP_ID_BATTLE);
    battleSys->attackMsgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0, HEAP_ID_BATTLE);
    battleSys->strFormatter = StringTemplate_Default(HEAP_ID_BATTLE);
    battleSys->msgBuffer = String_Init(2 * 160, HEAP_ID_BATTLE);

    MI_CpuCopy16(PaletteData_GetUnfadedBuffer(battleSys->paletteData, 0), &battleSys->savedBgPalettes[0], PALETTE_SIZE_BYTES * 7);
    MI_CpuCopy16(PaletteData_GetUnfadedBuffer(battleSys->paletteData, 2), &battleSys->savedObjPalettes[0], PALETTE_SIZE_BYTES * 7);

    int offset = BattleSystem_GetBackgroundTimeOffset(battleSys);

    PaletteData_FillBufferRange(battleSys->paletteData, PLTTBUF_MAIN_BG, PLTTSEL_BOTH, ov11_0225DB88[battleSys->background][offset], 0, 112);
    PaletteData_FillBufferRange(battleSys->paletteData, PLTTBUF_MAIN_BG, PLTTSEL_BOTH, ov11_0225DB88[battleSys->background][offset], 0xC * 16, 0xC * 16 + 4 * 16);
    PaletteData_FillBufferRange(battleSys->paletteData, PLTTBUF_MAIN_OBJ, PLTTSEL_BOTH, ov11_0225DB88[battleSys->background][offset], 0, ((16 - 2) * 16) - 1);

    PaletteData_FillBufferRange(battleSys->paletteData, PLTTBUF_MAIN_BG, PLTTSEL_FADED, 0, 10 * 16, 10 * 16 + 2 * 16);
    PaletteData_FillBufferRange(battleSys->paletteData, PLTTBUF_SUB_BG, PLTTSEL_FADED, 0xFFFF, 0, 255);
    PaletteData_FillBufferRange(battleSys->paletteData, PLTTBUF_SUB_OBJ, PLTTSEL_FADED, 0xFFFF, 0, 255);

    battleSys->paletteAnimator = sub_0201567C(battleSys->paletteData, 0, 11, HEAP_ID_BATTLE);
    sub_02015738(battleSys->paletteAnimator, 1);

    battleSys->taskDrawSprites = SysTask_Start(SysTask_DrawSprites, battleSys, 60000);
    battleSys->taskUpdateRedHPSound = SysTask_Start(SysTask_UpdateRedHPSound, battleSys, 50000);
    battleSys->taskFlyInMessageBox = SysTask_ExecuteOnVBlank(SysTask_FlyInMessageBox, battleSys, 1200);
    battleSys->yOffset = -51;

    BattleSys_SetRenderControlFlags(battleSys);
    BagCursor_ResetBattle(BattleSystem_GetBagCursor(battleSys));

    battleSys->monAnimMan = PokemonAnimManager_New(HEAP_ID_BATTLE, 4, FALSE);
    battleSys->cellTransferState = CellTransfer_New(2, HEAP_ID_BATTLE);
}

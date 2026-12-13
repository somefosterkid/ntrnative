/* BattleMain_CopyBattleSysToDTOAndFree: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_io_command.h"
#include "battle/battle_lib.h"
#include "battle/battle_main.h"
#include "battle/battle_system.h"
#include "battle_anim/battle_anim_system.h"
#include "bg_window.h"
#include "cell_transfer.h"
#include "comm_manager.h"
#include "constants/battle.h"
#include "constants/colors.h"
#include "constants/graphics.h"
#include "field_battle_data_transfer.h"
#include "font.h"
#include "font_special_chars.h"
#include "g3d_pipeline.h"
#include "game_overlay.h"
#include "generated/battle_context_params.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "nitro/fs/overlay.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "render_text.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_template.h"
#include "struct_defs/battle_system.h"
#include "sys_task.h"
#include "touch_pad.h"
#include "trainer_info.h"
#include "unk_0201567C.h"

FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
FS_EXTERN_OVERLAY(pokedex);



void BattleSystem_FreeGraphics(BattleSystem *battleSys);
void FreeG3DPipelineBuffers(G3DPipelineBuffers *pipelineBuffers);
void BattleMain_CopyBattleSysToDTOAndFree(ApplicationManager *appMan);

void BattleMain_CopyBattleSysToDTOAndFree(ApplicationManager *appMan)
{
    BattleSystem *battleSys = ApplicationManager_Data(appMan);
    FieldBattleDTO *dto = ApplicationManager_Args(appMan);
    int battlerId;

    SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
    SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
    BattleSystem_SetBurmyForm(battleSys);

    if (battleSys->resultMask != BATTLE_RESULT_CAPTURED_MON) {
        BattleSystem_InitCaptureAttempt(battleSys, Party_GetPokemonBySlotIndex(battleSys->parties[BATTLER_ENEMY_1], 0));
    }

    for (battlerId = 0; battlerId < MAX_BATTLERS; battlerId++) {
        Party_Copy(battleSys->parties[battlerId], dto->parties[battlerId]);
        Heap_Free(battleSys->parties[battlerId]);
        TrainerInfo_Copy(battleSys->trainerInfo[battlerId], dto->trainerInfo[battlerId]);
        Heap_Free(battleSys->trainerInfo[battlerId]);
    }

    sub_02015760(battleSys->paletteAnimator);
    Bag_Copy(battleSys->bag, dto->bag);
    Heap_Free(battleSys->bag);
    Pokedex_Copy(battleSys->pokedex, dto->pokedex);
    Heap_Free(battleSys->pokedex);
    dto->pcBoxes = battleSys->pcBoxes;
    dto->bagCursor = battleSys->bagCursor;
    dto->poketch = battleSys->poketch;
    dto->captureAttempt = battleSys->captureAttempt;
    dto->countSafariBalls = battleSys->safariBalls;
    dto->resultMask = battleSys->resultMask & (0xC0 ^ 0xFF);
    dto->caughtBattlerIdx = battleSys->caughtBattlerIdx;
    dto->leveledUpMonsMask = BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_LEVEL_UP_MONS, 0);
    dto->battleRecords.totalTurns += BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_TOTAL_TURNS, 0);
    dto->battleRecords.totalFainted += BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_TOTAL_FAINTED_FOR, BATTLER_PLAYER_1) + BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_TOTAL_FAINTED_FOR, BATTLER_PLAYER_2);
    dto->battleRecords.totalDamage += BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_TOTAL_DAMAGE_FOR, BATTLER_PLAYER_1) + BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_TOTAL_DAMAGE_FOR, BATTLER_PLAYER_2);

    for (battlerId = 0; battlerId < MAX_BATTLERS; battlerId++) {
        Heap_Free(battleSys->pokemonSpriteDataArray[battlerId].tiles);
    }

    Heap_Free(battleSys->msgBuffer);
    PaletteData_FreeBuffer(battleSys->paletteData, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffer(battleSys->paletteData, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffer(battleSys->paletteData, PLTTBUF_MAIN_OBJ);
    PaletteData_FreeBuffer(battleSys->paletteData, PLTTBUF_SUB_OBJ);
    PaletteData_Free(battleSys->paletteData);
    MessageLoader_Free(battleSys->msgLoader);
    MessageLoader_Free(battleSys->attackMsgLoader);
    StringTemplate_Free(battleSys->strFormatter);
    PokemonAnimManager_Free(battleSys->monAnimMan);
    ParticleSystem_FreeAll();

    BattleAnimSystem_Delete(battleSys->battleAnimSys);
    BattleContext_Free(battleSys->battleCtx);

    for (battlerId = 0; battlerId < battleSys->maxBattlers; battlerId++) {
        BattlerData_Delete(battleSys, battleSys->battlers[battlerId], battleSys->renderMode);
    }

    PokemonSpriteManager_Free(battleSys->monSpriteMan);

    if (battleSys->renderMode != 2) {
        BattleSystem_FreeGraphics(battleSys);
    }

    RenderControlFlags_SetCanABSpeedUpPrint(FALSE);
    RenderControlFlags_SetAutoScrollFlags(AUTO_SCROLL_DISABLED);
    RenderControlFlags_SetSpeedUpOnTouch(FALSE);
    Windows_Delete(battleSys->windows, 3);
    Heap_Free(battleSys->bgConfig);
    Heap_Free(battleSys->bgTileSnapshot);
    Heap_Free(battleSys->bgPaletteSnapshot);
    FontSpecialChars_Free(battleSys->specialCharsHP);
    Font_Free(FONT_SUBSCREEN);
    SysTask_Done(battleSys->taskDrawSprites);
    SysTask_Done(battleSys->taskUpdateRedHPSound);
    DisableTouchPad();

    FreeG3DPipelineBuffers(battleSys->pipelineBuffers);

    LCRNG_SetSeed(battleSys->seedLCRNG);

    if (BattleSystem_GetRedHPSoundFlag(battleSys)) {
        Sound_StopEffect(SEQ_SE_DP_HINSI_sseq, 0);
    }

    CellTransfer_Free(battleSys->cellTransferState);

    Heap_Free(battleSys);
    Overlay_UnloadByID((u32)(uintptr_t)&SDK_OVERLAY_battle_anim_ID);

    if (!CommManager_IsConnectedToWifi()) {
        Overlay_UnloadByID((u32)(uintptr_t)&SDK_OVERLAY_pokedex_ID);
    }
}

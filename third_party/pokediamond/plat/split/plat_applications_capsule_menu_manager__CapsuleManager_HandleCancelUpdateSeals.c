#include "pch/global_pch.h"
#define Bg_SetPriority SetBgPriority
#define CapsuleManager_LoadThrownMonSprite ov62_022301AC
#define GXLayers_EngineAToggleLayers GfGfx_EngineATogglePlanes
#define GXLayers_EngineBToggleLayers GfGfx_EngineBTogglePlanes
#define GameRecords_IncrementTrainerScore GameStats_AddSpecial
#define PokemonSprite_IsAnimActive sub_02007390
#define Pokemon_GetValue GetMonData
#define Pokemon_SetValue SetMonData
#define SaveData_GetGameRecords Save_GameStats_Get
#define SealCase_GetCapsuleById SealCase_GetCapsuleI
#define Sound_PlayEffect PlaySE
#define TouchScreen_GetHoldState sub_02020AB0
#define Window_ClearAndCopyToVRAM ClearWindowTilemapAndCopyToVram
#define Window_EraseMessageBox ClearFrameAndWindow2
#define Window_Remove RemoveWindow
#define YesNoTouchMenu_Free sub_020145A8
#define ov12_02236004 ov08_02228218
#define ov12_02236320 ov08_02228524
#define ov12_02236374 ov08_02228570
#define ov12_022363B4 ov08_022285A4
#define ov12_022363C4 ov08_022285B4
#define ov12_02236428 ov08_02228618
#define ov12_02237728 ov08_02229918
#define ov12_022377F8 ov08_022299E8
#define ov12_02237810 ov08_02229A00
#define ov12_0223783C ov08_02229A2C
#define ov76_0223DE78 ov62_02230290
#define ov76_0223DEF4 ov62_0223030C
#include "pch/global_pch.h"
#include "applications/capsule_menu/manager.h"

#include <nitro.h>
#include <string.h>

#include "generated/trainer_score_events.h"

#include "struct_decls/font_oam.h"
#include "struct_defs/seal_case.h"
#include "struct_defs/sprite_animation_frame.h"

#include "applications/capsule_menu/defs.h"
#include "applications/capsule_menu/graphics.h"
#include "applications/capsule_menu/main.h"
#include "applications/capsule_menu/placement.h"
#include "battle_anim/ov12_02235E94.h"
#include "battle_anim/struct_ov12_02236030.h"
#include "battle_anim/struct_ov12_02237728.h"

#include "ball_seal_info.h"
#include "bg_window.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "menu.h"
#include "narc.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "string_list.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"
#include "unk_02012744.h"
#include "vram_transfer.h"
#include "yes_no_touch_menu.h"
#define FWD_NEED_CapsuleGraphics_Dummy
#include "notwin/fwd_decls_dp.h"

#define CANCEL_FADE_IN_STATE_ID              0
#define CANCEL_WAIT_MENU_STATE_ID            1
#define CANCEL_TOGGLE_BG0_STATE_ID           2
#define CANCEL_GET_INPUT_STATE_ID            3
#define CANCEL_FADE_OUT_STATE_ID             4
#define CANCEL_PROCESS_INPUT_STATE_ID        5
#define CAPSULE_MON_SPRITE_X                 192
#define CAPSULE_MON_SPRITE_Y_BASE            48
#define CAPSULE_MON_SPRITE_Z                 -640
#define THROW_INIT_GFX_STATE_ID              0
#define THROW_WAIT_INIT_THROW_STATE_ID       1
#define THROW_SET_CAPSULE_STATE_ID           2
#define THROW_WAIT_FOR_END_STATE_ID          3
#define THROW_WAIT_FOR_ROTATION_END_STATE_ID 4
#define THROW_WAIT_FOR_ANIMS_END_STATE_ID    5
#define THROW_WAIT_AFTER_ANIMS_END_STATE_ID  6
#define THROW_WAIT_FREE_STATE_ID             7
#define SEAL_PAGE_SPRITE_ID                  0
#define UI_PAGE_UP_SPRITE_ID                 8
#define UI_PAGE_DOWN_SPRITE_ID               9
#define UI_THROW_SPRITE_ID                   10
#define UI_CONFIRM_SPRITE_ID                 11
#define UI_CANCEL_SPRITE_ID                  12
#define CAPSULE_SEAL_SPRITE_ID               13

typedef struct {
    int frame;
    ManagedSprite *sprite;
    FontOAM *fontOAM;
} CapsuleUIPressTask;

BOOL CapsuleManager_SelectionActions(CapsuleAppManager *appMan);
BOOL CapsuleManager_HandleCancelUpdateSeals(CapsuleAppManager *appMan);
BOOL CapsuleManager_HandleFades(CapsuleAppManager *appMan);
BOOL ov76_0223E950(CapsuleAppManager *appMan);
BOOL CapsuleManager_HandleSpritesAndInputs(CapsuleAppManager *appMan);
BOOL CapsuleManager_Dummy(CapsuleAppManager *appMan);

void CapsuleManager_CopyToActiveCapsule(CapsuleAppManager *appMan);

void CapsuleManager_CopyFromActiveCapsule(CapsuleAppManager *appMan);

void CapsuleManager_GetSealCounts(CapsuleAppManager *appMan);

void CapsuleManager_SetSealCounts(CapsuleAppManager *appMan);

void CapsuleManager_SetNormalAlpha(void);

void CapsuleManager_LoadLeadingPokemon(CapsuleAppManager *appMan);

int CapsuleManager_AnySealsOnCapsule(BallCapsule *capsule);

int CapsuleManager_CapsuleSelectionField(CapsuleAppManager *appMan, int index);

void CapsuleManager_UpdateStates(CapsuleAppManager *appMan, int funcIndex, int stateID, int alternateState);

int CapsuleManager_FreeMenuWindow(CapsuleAppManager *appMan);

int ov76_0223D4FC(CapsuleAppManager *appMan);

int ov76_0223D50C(CapsuleAppManager *appMan);

int ov76_0223D530(CapsuleAppManager *appMan);

int ov76_0223D540(CapsuleAppManager *appMan);

extern const SealListMenuEntry gSealListMenuEntries[5];

extern BOOL (*const sCapsuleFunctions[6])(CapsuleAppManager *appMan);

BOOL CapsuleManager_CallFunction(CapsuleAppManager *appMan);

BOOL CapsuleManager_HandleCapsulePadMovement(int *capsuleIndex);

void CapsuleManager_MoveCursorToCapsule(CapsuleAppManager *appMan, int index, BOOL moveBoth);

BOOL CapsuleManager_SelectionActions(CapsuleAppManager *appMan);

void CapsuleManager_SetUIAnimationFromTouch(ManagedSprite *sprite, int touchscreenState);

void CapsuleManager_OffsetFontOAM(FontOAM *fontOAM, int xOffset, int yOffset);

void CapsuleManager_CapsuleUIPressTask(SysTask *sysTask, void *capsuleUIPressTask);

void CapsuleManager_PressCapsuleUI(ManagedSprite *sprite, FontOAM *fontOAM);

void CapsuleManager_HandleSpritePress(u32 field, enum TouchScreenButtonState touchScreenState, void *appMan);

BOOL CapsuleManager_GetGraphicsTaskResult(CapsuleAppManager *appMan);

void CapsuleManager_SetSelectedCapsule(CapsuleAppManager *appMan, BOOL value);

extern const TouchScreenRect CapsuleUIRects[13];

void CapsuleManager_InitTouchRects(CapsuleAppManager *appMan);

void CapsuleManager_LoadThrownMonSprite(CapsuleAppManager *appMan);

void CapsuleManager_LoadThrownMonAnim(CapsuleAppManager *appMan);

void CapsuleManager_ZeroThrownMonScale(CapsuleAppManager *appMan);

BOOL ov76_0223DE78(CapsuleAppManager *appMan);

BOOL ov76_0223DEF4(CapsuleAppManager *appMan);

void CapsuleManager_SetThrownMonSpriteHidden(CapsuleAppManager *appMan, int value);

void CapsuleManager_FreeThrownMonSprite(CapsuleAppManager *appMan);

BOOL CapsuleManager_HandleCancelUpdateSeals(CapsuleAppManager *appMan)
{
    switch (appMan->stateID) {
    case CAPSULE_INIT_STATE_ID:
        CapsuleManager_SetSelectedCapsule(appMan, 0);
        CapsuleGraphics_PrintMessage(appMan->graphicsMan.windows, 0xFFFF);
        CapsuleGraphics_InitWindows(appMan);
        CapsuleGraphics_UpdateAllSealCountText(appMan);
        CapsuleGraphics_TaskStart(appMan, 1, 4);
        CapsuleManager_CopyToActiveCapsule(appMan);
        CapsuleManager_GetSealCounts(appMan);
        appMan->graphicsMan.sealsChanged = 0;
        appMan->stateID++;
        break;
    case CAPSULE_FADE_IN_STATE_ID:
        if (CapsuleManager_GetGraphicsTaskResult(appMan) == 1) {
            break;
        }

        PaletteData_StartFade(appMan->graphicsMan.paletteData, 1, 3, 0, 0, 16, 0);
        PaletteData_StartFade(appMan->graphicsMan.paletteData, 4, 0xFFFF, 0, 0, 16, 0);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 0);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 1);
        Bg_SetPriority(BG_LAYER_SUB_3, 1);
        CapsuleGraphics_SetPageSpritesDrawFlag(appMan, 1);
        CapsuleGraphics_SetSelectionIndicatorDrawFlags(appMan, 1);
        CapsuleGraphics_SetFontOAMDrawFlag(appMan, 1);
        appMan->stateID++;
        break;
    case CAPSULE_FADE_IN_WAIT_STATE_ID:
        if (PaletteData_GetSelectedBuffersMask(appMan->graphicsMan.paletteData) != 0) {
            break;
        }
        Bg_SetPriority(BG_LAYER_MAIN_3, 1);
        PaletteData_StartFade(appMan->graphicsMan.paletteData, 1, 2, 0, 16, 0, 0);
        appMan->stateID++;
        break;
    case CAPSULE_CAPSULE_SELECTION_STATE_ID:
        if (PaletteData_GetSelectedBuffersMask(appMan->graphicsMan.paletteData) != 0) {
            break;
        }
        CapsuleManager_SetSelectedCapsule(appMan, 1);
        appMan->stateID++;
        break;
    case CAPSULE_CAPSULE_MENU_STATE_ID:
        break;
    case CAPSULE_FADE_OUT_STATE_ID: {
        switch (appMan->throwStateID) {
        case THROW_INIT_GFX_STATE_ID:
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
            PaletteData_StartFade(appMan->graphicsMan.paletteData, 2, 0x80B, 0, 0, 10, 0);
            PaletteData_StartFade(appMan->graphicsMan.paletteData, 8, 0xFFFF, 0, 0, 10, 0);
            CapsuleManager_SetSelectedCapsule(appMan, 0);
            appMan->yesNoResult = 0;
            CapsuleManager_LoadLeadingPokemon(appMan);
            CapsuleManager_LoadThrownMonSprite(appMan);
            CapsuleManager_SetThrownMonSpriteHidden(appMan, 1);
            CapsuleGraphics_PrintMessage(appMan->graphicsMan.windows, 13);
            appMan->throwStateID++;
            break;
        case THROW_WAIT_INIT_THROW_STATE_ID:
            if (PaletteData_GetSelectedBuffersMask(appMan->graphicsMan.paletteData) != 0) {
                break;
            }

            {
                BallThrow ballThrow;

                ballThrow.type = 1;
                ballThrow.heapID = HEAP_ID_53;
                ballThrow.mode = BALL_THROW_MODE_SEND_OUT;
                ballThrow.target = 0xFF;
                ballThrow.bgPrio = 0;
                ballThrow.surface = 1;
                ballThrow.cellActorSys = appMan->graphicsMan.spriteSystem;
                ballThrow.paletteSys = appMan->graphicsMan.paletteData;
                ballThrow.ballID = Pokemon_GetValue(appMan->pokemon, MON_DATA_POKEBALL, NULL);

                appMan->graphicsMan.ballRotation = ov12_02237728(&ballThrow);
                appMan->throwStateID++;
            }
            break;
        case THROW_SET_CAPSULE_STATE_ID: {
            int capsuleIndex;
            BallCapsule capsule;
            BallCapsuleConfig ballCapCfg = { 0 };

            ballCapCfg.battlerType = 1;
            ballCapCfg.mon = appMan->pokemon;
            capsuleIndex = *appMan->capsuleIndex + 1;

            SealPlacement_GetCapsuleSeals(&capsule, appMan);
            Pokemon_SetValue(appMan->pokemon, MON_DATA_BALL_CAPSULE_ID, (u8 *)&capsuleIndex);
            Pokemon_SetValue(appMan->pokemon, MON_DATA_BALL_CAPSULE, &capsule);

            appMan->graphicsMan.sealEffect = ov12_02236004(HEAP_ID_53, &ballCapCfg);
            ov12_02236320(appMan->graphicsMan.sealEffect);
        }
            appMan->throwStateID++;
            appMan->yesNoResult = 0;
            break;
        case THROW_WAIT_FOR_END_STATE_ID:
            if (ov12_02236374(appMan->graphicsMan.sealEffect) != 1) {
                break;
            }

            if (ov12_02237810(appMan->graphicsMan.ballRotation) == 1) {
                ov76_0223DE78(appMan);
                ov12_022363B4(appMan->graphicsMan.sealEffect);
                CapsuleManager_SetThrownMonSpriteHidden(appMan, 0);
                CapsuleManager_ZeroThrownMonScale(appMan);
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM05_sseq);
                appMan->throwStateID++;
            }
            break;
        case THROW_WAIT_FOR_ROTATION_END_STATE_ID: {
            BOOL v4 = ov76_0223DE78(appMan);

            if (ov12_022377F8(appMan->graphicsMan.ballRotation) != 0) {
                break;
            }

            if (v4 == 0) {
                ov12_0223783C(appMan->graphicsMan.ballRotation);
                GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 0);
                CapsuleManager_LoadThrownMonAnim(appMan);
                appMan->yesNoResult = 0;
                appMan->throwStateID++;
            }
        } break;
        case THROW_WAIT_FOR_ANIMS_END_STATE_ID:
            if (ov12_022363C4(appMan->graphicsMan.sealEffect) != 0) {
                break;
            }

            if (PokemonAnimManager_HasAnimCompleted(appMan->graphicsMan.pokemonAnimManager, 0) != TRUE) {
                break;
            }

            if (PokemonSprite_IsAnimActive(appMan->graphicsMan.pokemonSprite) != 0) {
                break;
            }

            ov12_02236428(appMan->graphicsMan.sealEffect);
            appMan->throwStateID++;
            break;
        case THROW_WAIT_AFTER_ANIMS_END_STATE_ID:
            if ((++appMan->frameCounter) < 30) {
                break;
            }

            appMan->yesNoResult = 0;
            {
                BallThrow ballThrow;

                ballThrow.type = 1;
                ballThrow.heapID = HEAP_ID_53;
                ballThrow.mode = 5;
                ballThrow.target = 0xFF;
                ballThrow.bgPrio = 0;
                ballThrow.surface = 1;
                ballThrow.cellActorSys = appMan->graphicsMan.spriteSystem;
                ballThrow.paletteSys = appMan->graphicsMan.paletteData;
                ballThrow.ballID = Pokemon_GetValue(appMan->pokemon, MON_DATA_POKEBALL, NULL);

                appMan->graphicsMan.ballRotation = ov12_02237728(&ballThrow);

                CapsuleManager_SetNormalAlpha();
                GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

                appMan->throwStateID++;
            }
            break;
        case THROW_WAIT_FREE_STATE_ID: {
            BOOL v6 = ov76_0223DEF4(appMan);

            if ((ov12_022377F8(appMan->graphicsMan.ballRotation) == 0) && (v6 == 0)) {
                PaletteData_StartFade(appMan->graphicsMan.paletteData, 2, 0x80B, 0, 10, 0, 0);
                PaletteData_StartFade(appMan->graphicsMan.paletteData, 8, 0xFFFF, 0, 10, 0, 0);
                CapsuleManager_SetThrownMonSpriteHidden(appMan, 1);
                CapsuleManager_FreeThrownMonSprite(appMan);
                ov12_0223783C(appMan->graphicsMan.ballRotation);
                appMan->throwStateID++;
            }
        } break;
        default:
            if (PaletteData_GetSelectedBuffersMask(appMan->graphicsMan.paletteData) != 0) {
                break;
            }

            GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 0);
            CapsuleManager_SetSelectedCapsule(appMan, 1);
            appMan->throwStateID = THROW_INIT_GFX_STATE_ID;
            appMan->stateID = CAPSULE_CAPSULE_MENU_STATE_ID;
            CapsuleGraphics_PrintMessage(appMan->graphicsMan.windows, 0xFFFF);
            break;
        }
    } break;
    case CAPSULE_FADE_OUT_WAIT_STATE_ID:
        CapsuleGraphics_PrintMessage(appMan->graphicsMan.windows, 12);

        if (SealPlacement_AnySealsChanged(appMan) == 1) {
            appMan->graphicsMan.sealsChanged = 1;
        }

        SealPlacement_LoadCapsuleSeals(appMan);
        CapsuleGraphics_SetCapsuleSpriteAnim(appMan);

        GameRecords *gameRecords;
        gameRecords = SaveData_GetGameRecords(appMan->appData->saveData);

        GameRecords_IncrementTrainerScore(gameRecords, TRAINER_SCORE_EVENT_UNK_06);

        Pokemon *pokemon;

        if (appMan->capsuleSprites[*appMan->capsuleIndex].pokemonIndex != 0xFF) {
            pokemon = appMan->appData->pokemon[appMan->capsuleSprites[*appMan->capsuleIndex].pokemonIndex];

            Pokemon_SetValue(pokemon, MON_DATA_BALL_CAPSULE, SealCase_GetCapsuleById(appMan->appData->sealCase, *appMan->capsuleIndex));
        }

        appMan->stateID = CAPSULE_EXIT_FADE_OUT_STATE_ID;
        break;
    case CAPSULE_CANCEL_PRESSED_STATE_ID: {
        switch (appMan->cancelStateID) {
        case CANCEL_FADE_IN_STATE_ID:
            if (SealPlacement_AnySealsChanged(appMan) == 0) {
                appMan->stateID = CAPSULE_EXIT_FADE_OUT_STATE_ID;
                break;
            }

            PaletteData_StartFade(appMan->graphicsMan.paletteData, 2, 0x80B, 0, 0, 10, 0);
            PaletteData_StartFade(appMan->graphicsMan.paletteData, 8, 0xFFFF, 0, 0, 10, 0);
            CapsuleManager_SetSelectedCapsule(appMan, 0);
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 0);
            appMan->cancelStateID++;
            break;
        case CANCEL_WAIT_MENU_STATE_ID:
            if (PaletteData_GetSelectedBuffersMask(appMan->graphicsMan.paletteData) != 0) {
                break;
            }

            PaletteData_SetAutoTransparent(appMan->graphicsMan.paletteData, FALSE);
            CapsuleGraphics_InitMessageWindow(appMan->graphicsMan.bgConfig, &appMan->graphicsMan.windows[2], CAPSULE_WINDOW_WIDTH, CAPSULE_WINDOW_HEIGHT, 1, 27, 4, CAPSULE_BASE_TILE_1 - MESSAGE_WINDOW_TILE_COUNT);

            YesNoTouchMenuParams yesNoParams;

            yesNoParams.bgConfig = appMan->graphicsMan.bgConfig;
            yesNoParams.bgLayer = BG_LAYER_SUB_0;
            yesNoParams.baseTile = CAPSULE_BASE_TILE_9;
            yesNoParams.palette = 5;
            yesNoParams.tilemapLeft = 25;
            yesNoParams.tilemapTop = 6;

            appMan->graphicsMan.yesNoTouchMenu = YesNoTouchMenu_New(HEAP_ID_53);
            YesNoTouchMenu_InitWithParams(appMan->graphicsMan.yesNoTouchMenu, &yesNoParams);

            CapsuleGraphics_PrintMessage(&appMan->graphicsMan.windows[2], 14);
            appMan->cancelStateID++;
            break;
        case CANCEL_TOGGLE_BG0_STATE_ID:
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 1);
            appMan->cancelStateID++;
        case CANCEL_GET_INPUT_STATE_ID: {
            u32 yesNoInput;
            yesNoInput = YesNoTouchMenu_ProcessInput(appMan->graphicsMan.yesNoTouchMenu);

            switch (yesNoInput) {
            case YES_NO_TOUCH_MENU_YES:
            case YES_NO_TOUCH_MENU_NO:
                appMan->yesNoResult = yesNoInput;
                PaletteData_SetAutoTransparent(appMan->graphicsMan.paletteData, TRUE);
                YesNoTouchMenu_Reset(appMan->graphicsMan.yesNoTouchMenu);
                YesNoTouchMenu_Free(appMan->graphicsMan.yesNoTouchMenu);
                Window_EraseMessageBox(&appMan->graphicsMan.windows[2], 1);
                Window_ClearAndCopyToVRAM(&appMan->graphicsMan.windows[2]);
                Window_Remove(&appMan->graphicsMan.windows[2]);
                appMan->cancelStateID++;
                break;
            case YES_NO_TOUCH_MENU_NOTHING_CHOSEN:
            default:
                break;
            }
        } break;
        case CANCEL_FADE_OUT_STATE_ID:
            PaletteData_StartFade(appMan->graphicsMan.paletteData, 2, 0x80B, 0, 10, 0, 0);
            PaletteData_StartFade(appMan->graphicsMan.paletteData, 8, 0xFFFF, 0, 10, 0, 0);
            appMan->cancelStateID++;
            break;
        case CANCEL_PROCESS_INPUT_STATE_ID:
            if (PaletteData_GetSelectedBuffersMask(appMan->graphicsMan.paletteData) != 0) {
                break;
            }

            switch (appMan->yesNoResult) {
            case YES_NO_TOUCH_MENU_YES:
                CapsuleManager_CopyFromActiveCapsule(appMan);
                CapsuleManager_SetSealCounts(appMan);
                CapsuleGraphics_UpdateAllSealCountText(appMan);
                SealPlacement_FreeInactiveSeals(appMan);
                SealPlacement_UpdateSealsFromCapsule(appMan);
                SealPlacement_DrawActiveSeals(appMan, 1);
                appMan->stateID = CAPSULE_FADE_OUT_WAIT_STATE_ID;
                break;
            case YES_NO_TOUCH_MENU_NO:
                appMan->stateID = CAPSULE_CAPSULE_MENU_STATE_ID;
                break;
            case YES_NO_TOUCH_MENU_NOTHING_CHOSEN:
            default:
                break;
            }

            CapsuleManager_SetSelectedCapsule(appMan, 1);
            appMan->cancelStateID = CANCEL_FADE_IN_STATE_ID;
        }
    } break;
    case CAPSULE_EXIT_FADE_OUT_STATE_ID:
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
        PaletteData_StartFade(appMan->graphicsMan.paletteData, 1, 2, 0, 0, 16, 0);
        appMan->stateID++;
        break;
    case CAPSULE_DEINIT_GFX_STATE_ID:

        if (PaletteData_GetSelectedBuffersMask(appMan->graphicsMan.paletteData) != 0) {
            break;
        }

        PaletteData_StartFade(appMan->graphicsMan.paletteData, 1, 1, 0, 16, 0, 0);
        PaletteData_StartFade(appMan->graphicsMan.paletteData, 4, 0xFFFF, 0, 16, 0, 0);
        Bg_SetPriority(BG_LAYER_MAIN_3, 3);
        Bg_SetPriority(BG_LAYER_SUB_3, 3);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 0);
        CapsuleGraphics_SetPageSpritesDrawFlag(appMan, 0);
        CapsuleGraphics_SetSelectionIndicatorDrawFlags(appMan, 0);
        CapsuleGraphics_SetFontOAMDrawFlag(appMan, 0);
        CapsuleGraphics_TaskStart(appMan, -1, 4);
        CapsuleManager_SetSelectedCapsule(appMan, 0);
        appMan->stateID++;
        break;
    case CAPSULE_WAIT_EXIT_STATE_ID:
        if (PaletteData_GetSelectedBuffersMask(appMan->graphicsMan.paletteData) != 0) {
            break;
        }

        if (CapsuleManager_GetGraphicsTaskResult(appMan) == 1) {
            break;
        }

        ManagedSprite_SetDrawFlag(appMan->cursor[1], 0);
        CapsuleManager_UpdateStates(appMan, 0, 0xFF, 0);
        CapsuleGraphics_PrintMessage(appMan->graphicsMan.windows, 7);
        CapsuleGraphics_FreeSealCountWindows(appMan);

        return 1;
    }

    if (appMan->graphicsMan.index == 0xFF) {
        TouchScreenActions_HandleAction(appMan->graphicsMan.touchScreenActions);
    } else {
        u32 x, y;
        int index;
        BOOL isScreenHeld;

        index = appMan->graphicsMan.index;
        isScreenHeld = TouchScreen_GetHoldState(&x, &y);

        if (isScreenHeld) {
            int sealIndex;

            sealIndex = CapsuleMenu_GetSealNameIndex(appMan->sealRenderInfo[index].type);
            CapsuleGraphics_UpdateSealNameText(appMan->graphicsMan.windows, sealIndex);
            ManagedSprite_SetPositionXY(appMan->sealRenderInfo[index].sprite, x, y);
            SealPlacement_UpdateSealOamMode(appMan, index);
            SealPlacement_UpdateSealXY(appMan, index);
        } else {
            BOOL valid;

            valid = SealPlacement_SealIsValid(appMan, index);
            SealPlacement_UpdateSealTouchRect(appMan->sealRenderInfo[index].touchScreenRect, appMan->sealRenderInfo[index].sprite, 0);

            if (valid == 0) {
                GiveOrTakeSeal2(appMan->appData->sealCase, appMan->sealRenderInfo[index].type, 1);
                CapsuleGraphics_UpdateAllSealCountText(appMan);
                SealPlacement_FreeSeal(appMan, index);
            }

            Sound_PlayEffect(SEQ_SE_DP_BOX01_sseq);
            appMan->graphicsMan.index = 0xFF;
            CapsuleGraphics_UpdateSealNameText(appMan->graphicsMan.windows, 0xFFFF);
        }
    }

    CapsuleGraphics_Dummy(appMan);
    CapsuleGraphics_TickSelectionIndicator(appMan);
    CapsuleGraphics_TickPokemonSprites(appMan);
    CapsuleGraphics_TickCursor(appMan);

    return 1;
}

BOOL CapsuleManager_HandleFades(CapsuleAppManager *appMan);

void CapsuleManager_AssignCapsuleMon(CapsuleAppManager *appMan, int capsuleIndex);

BOOL ov76_0223E950(CapsuleAppManager *appMan);

BOOL CapsuleManager_HandleSpritesAndInputs(CapsuleAppManager *appMan);

BOOL CapsuleManager_Dummy(CapsuleAppManager *appMan);

void CapsuleManager_InitGraphicsPlane(int unused);

void CapsuleManager_Deinit(int unused);

void CapsuleManager_InitBgConfig(BgConfig *bgConfig);

void CapsuleManager_VBlankCallback(void *appMan);

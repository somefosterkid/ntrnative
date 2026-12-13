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

BOOL CapsuleManager_SelectionActions(CapsuleAppManager *appMan)
{
    switch (appMan->stateID) {
    case CAPSULE_INIT_STATE_ID:
        CapsuleGraphics_LoadPokemonIcons(appMan);
        CapsuleGraphics_InitPokemonIcons(appMan);
        CapsuleGraphics_SetPokemonSpritesPosition(appMan);
        CapsuleGraphics_LoadBgLayer2Tilemap(appMan);
        CapsuleGraphics_LoadBgLayer5Tilemap(appMan);
        CapsuleGraphics_LoadBgLayer7Tilemap(appMan);
        CapsuleGraphics_AssignCapsules(appMan);
        CapsuleGraphics_InitCapsuleSprites(appMan);
        CapsuleGraphics_InitMessageWindow(appMan->graphicsMan.bgConfig, appMan->graphicsMan.windows, 1, 2, 21, 27, 2, 1 + 18 + 12 + 9);
        SealPlacement_UpdateSealsFromCapsule(appMan);
        SealPlacement_DrawActiveSeals(appMan, 1);
        SealPlacement_OffsetSeals(appMan);
        CapsuleGraphics_LoadCapsuleUI(appMan);
        CapsuleGraphics_InitCapsuleUI(appMan);
        CapsuleGraphics_LoadSelectionResources(appMan);
        CapsuleGraphics_InitSelectionIndicator(appMan);
        CapsuleManager_CopyToActiveCapsule(appMan);
        CapsuleManager_GetSealCounts(appMan);
        CapsuleGraphics_PopulateSealPage(appMan, appMan->sealPages.page);
        CapsuleGraphics_LoadPageSprites(appMan);
        CapsuleGraphics_InitPageSprites(appMan);
        CapsuleGraphics_SetPageSpritesDrawFlag(appMan, 0);
        CapsuleGraphics_SetSelectionIndicatorDrawFlags(appMan, 0);
        ov76_0223B940(appMan);
        CapsuleGraphics_SetFontOAMDrawFlag(appMan, 0);
        CapsuleGraphics_PrintMessage(appMan->graphicsMan.windows, 7);
        CapsuleGraphics_StartDisplay();
        CapsuleManager_SetSelectedCapsule(appMan, 0);
        appMan->stateID++;
        break;

    case CAPSULE_FADE_IN_STATE_ID:
        CapsuleGraphics_FadeIn();
        appMan->stateID++;
        break;

    case CAPSULE_FADE_IN_WAIT_STATE_ID:
        if (IsScreenFadeDone() != 1) {
            break;
        }

        appMan->stateID++;

    case CAPSULE_CAPSULE_SELECTION_STATE_ID: {
        BOOL cursorMoved;
        int initialCapsuleIndex;
        int newCapsuleIndex;

        if (TouchScreen_Tapped() == 1) {
            ov76_0223D4FC(appMan);
            break;
        }

        initialCapsuleIndex = *appMan->capsuleIndex;
        cursorMoved = CapsuleManager_HandleCapsulePadMovement(appMan->capsuleIndex);
        newCapsuleIndex = *appMan->capsuleIndex;
        *appMan->capsuleIndex = initialCapsuleIndex;

        if (cursorMoved == 1) {
            SealPlacement_UpdateSeals(appMan);
            SealPlacement_LoadCapsuleSeals(appMan);
            CapsuleGraphics_SetCapsuleSpriteAnim(appMan);

            *appMan->capsuleIndex = newCapsuleIndex;

            CapsuleManager_MoveCursorToCapsule(appMan, 0, 1);
            SealPlacement_FreeInactiveSeals(appMan);
            SealPlacement_UpdateSealsFromCapsule(appMan);
            SealPlacement_DrawActiveSeals(appMan, 1);
            SealPlacement_OffsetSeals(appMan);

            Sound_PlayEffect(SE_CONFIRM_sseq_3);
        } else if (gSystem.pressedKeys & PAD_BUTTON_A) {
            appMan->stateID++;
            CapsuleGraphics_PrintMessage(appMan->graphicsMan.windows, 8);
            CapsuleGraphics_OpenCapsuleSelectionMenu(appMan->graphicsMan.bgConfig, &appMan->graphicsMan.windows[1], 1, appMan, *appMan->capsuleIndex);
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
        } else if (gSystem.pressedKeys & PAD_BUTTON_B) {
            appMan->stateID = CAPSULE_FADE_OUT_STATE_ID;
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        }
    } break;
    case CAPSULE_CAPSULE_MENU_STATE_ID: {
        SealMenuCallback callback;
        u32 result = Menu_ProcessInput(appMan->graphicsMan.menu);

        switch (result) {
        case MENU_CANCEL:
            CapsuleManager_FreeMenuWindow(appMan);
            CapsuleGraphics_PrintMessage(appMan->graphicsMan.windows, 7);
            appMan->stateID = CAPSULE_CAPSULE_SELECTION_STATE_ID;
            break;
        case MENU_NOTHING_CHOSEN:
            break;
        default:
            callback = (SealMenuCallback)result;

            if (callback != NULL) {
                int result = callback(appMan);

                if (result != 1) {
                    CapsuleManager_FreeMenuWindow(appMan);
                    break;
                }

                CapsuleGraphics_PrintMessage(appMan->graphicsMan.windows, 7);
                appMan->stateID = CAPSULE_CAPSULE_SELECTION_STATE_ID;
            }
            break;
        }
    } break;
    case CAPSULE_FADE_OUT_STATE_ID:
        CapsuleGraphics_FadeOut();
        appMan->stateID++;
        break;
    case CAPSULE_FADE_OUT_WAIT_STATE_ID:
        if (IsScreenFadeDone() != 1) {
            break;
        }
        Window_Remove(appMan->graphicsMan.windows);
        CapsuleGraphics_FreeCapsuleSprites(appMan);
        CapsuleGraphics_FreePokemonSprites(appMan);
        CapsuleGraphics_FreeUISprites(appMan);
        CapsuleGraphics_FreeSelectionIndicator(appMan);
        CapsuleGraphics_FreePageSprites(appMan);
        CapsuleMenu_SetAction(appMan->appData, CAPSULE_MENU_GO_TO_FIELD);
        return 0;
    }

    CapsuleGraphics_TickPokemonSprites(appMan);
    CapsuleGraphics_TickCursor(appMan);

    return 1;
}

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

BOOL CapsuleManager_HandleCancelUpdateSeals(CapsuleAppManager *appMan);

BOOL CapsuleManager_HandleFades(CapsuleAppManager *appMan);

void CapsuleManager_AssignCapsuleMon(CapsuleAppManager *appMan, int capsuleIndex);

BOOL ov76_0223E950(CapsuleAppManager *appMan);

BOOL CapsuleManager_HandleSpritesAndInputs(CapsuleAppManager *appMan);

BOOL CapsuleManager_Dummy(CapsuleAppManager *appMan);

void CapsuleManager_InitGraphicsPlane(int unused);

void CapsuleManager_Deinit(int unused);

void CapsuleManager_InitBgConfig(BgConfig *bgConfig);

void CapsuleManager_VBlankCallback(void *appMan);

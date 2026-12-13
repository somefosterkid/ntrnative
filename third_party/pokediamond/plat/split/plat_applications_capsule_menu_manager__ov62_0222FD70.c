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

BOOL CapsuleManager_SelectionActions(CapsuleAppManager *appMan);

void CapsuleManager_SetUIAnimationFromTouch(ManagedSprite *sprite, int touchscreenState)
{
    switch (touchscreenState) {
    case TOUCH_BUTTON_PRESSED:
        ManagedSprite_SetAnimationFrame(sprite, 1);
        break;
    case TOUCH_BUTTON_HELD:
        ManagedSprite_SetAnimationFrame(sprite, 2);
        break;
    case TOUCH_BUTTON_RELEASED:
    case TOUCH_BUTTON_HELD_OUT_OF_BOUNDS:
        ManagedSprite_SetAnimationFrame(sprite, 0);
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }
}

void CapsuleManager_OffsetFontOAM(FontOAM *fontOAM, int xOffset, int yOffset)
{
    int x;
    int y;

    if (fontOAM != NULL) {
        FontOAM_GetXY(fontOAM, &x, &y);
        FontOAM_SetXY(fontOAM, x + xOffset, y + yOffset);
    }
}

void CapsuleManager_CapsuleUIPressTask(SysTask *sysTask, void *capsuleUIPressTask)
{
    CapsuleUIPressTask *capsuleUIPressTask_dupe = capsuleUIPressTask;

    switch (capsuleUIPressTask_dupe->frame) {
    case 3:
        CapsuleManager_OffsetFontOAM(capsuleUIPressTask_dupe->fontOAM, 0, -1);
        ManagedSprite_SetAnimationFrame(capsuleUIPressTask_dupe->sprite, 2);
        capsuleUIPressTask_dupe->frame++;
        break;
    case 6:
        CapsuleManager_OffsetFontOAM(capsuleUIPressTask_dupe->fontOAM, 0, 2);
        ManagedSprite_SetAnimationFrame(capsuleUIPressTask_dupe->sprite, 0);
        SysTask_Done(sysTask);
        Heap_Free(capsuleUIPressTask_dupe);
        break;
    default:
        capsuleUIPressTask_dupe->frame++;
        break;
    }
}

void CapsuleManager_PressCapsuleUI(ManagedSprite *sprite, FontOAM *fontOAM)
{
    CapsuleUIPressTask *capsuleUIPressTask = Heap_Alloc(HEAP_ID_53, sizeof(CapsuleUIPressTask));

    capsuleUIPressTask->frame = 1;
    capsuleUIPressTask->sprite = sprite;
    capsuleUIPressTask->fontOAM = fontOAM;

    CapsuleManager_OffsetFontOAM(capsuleUIPressTask->fontOAM, 0, -1);
    SysTask_Start(CapsuleManager_CapsuleUIPressTask, capsuleUIPressTask, 1000);
}

void CapsuleManager_HandleSpritePress(u32 field, enum TouchScreenButtonState touchScreenState, void *appMan)
{
    CapsuleAppManager *appMan_dupe = (CapsuleAppManager *)appMan;

    if (appMan_dupe->graphicsMan.selectedCapsule == FALSE) {
        return;
    }

    switch (field) {
    case UI_PAGE_UP_SPRITE_ID:
        if (touchScreenState == TOUCH_BUTTON_PRESSED) {
            if (appMan_dupe->sealPages.page > 0) {
                appMan_dupe->sealPages.page--;
            } else {
                appMan_dupe->sealPages.page = appMan_dupe->sealPages.maxPage - 1;
            }

            CapsuleGraphics_FreePageSprites(appMan_dupe);
            CapsuleGraphics_PopulateSealPage(appMan_dupe, appMan_dupe->sealPages.page);
            CapsuleGraphics_LoadPageSprites(appMan_dupe);
            CapsuleGraphics_InitPageSprites(appMan_dupe);
            CapsuleGraphics_UpdateAllSealCountText(appMan_dupe);
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM02_sseq);
        }

        CapsuleManager_SetUIAnimationFromTouch(appMan_dupe->pageSprites.sprites[8], touchScreenState);
        break;
    case UI_PAGE_DOWN_SPRITE_ID:
        if (touchScreenState == TOUCH_BUTTON_PRESSED) {
            appMan_dupe->sealPages.page++;
            appMan_dupe->sealPages.page %= appMan_dupe->sealPages.maxPage;

            CapsuleGraphics_FreePageSprites(appMan_dupe);
            CapsuleGraphics_PopulateSealPage(appMan_dupe, appMan_dupe->sealPages.page);
            CapsuleGraphics_LoadPageSprites(appMan_dupe);
            CapsuleGraphics_InitPageSprites(appMan_dupe);
            CapsuleGraphics_UpdateAllSealCountText(appMan_dupe);
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM02_sseq);
        }
        CapsuleManager_SetUIAnimationFromTouch(appMan_dupe->pageSprites.sprites[9], touchScreenState);
        break;
    case UI_THROW_SPRITE_ID:
        if (touchScreenState == TOUCH_BUTTON_PRESSED) {
            if (appMan_dupe->stateID != CAPSULE_FADE_OUT_STATE_ID) {
                appMan_dupe->stateID = CAPSULE_FADE_OUT_STATE_ID;
                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            }

            CapsuleManager_PressCapsuleUI(appMan_dupe->pageSprites.sprites[10], NULL);
        }

        CapsuleManager_SetUIAnimationFromTouch(appMan_dupe->pageSprites.sprites[10], touchScreenState);
        break;
    case UI_CONFIRM_SPRITE_ID:
        if (touchScreenState == TOUCH_BUTTON_PRESSED) {
            if (appMan_dupe->stateID != CAPSULE_FADE_OUT_WAIT_STATE_ID) {
                appMan_dupe->stateID = CAPSULE_FADE_OUT_WAIT_STATE_ID;
                CapsuleManager_SetSelectedCapsule(appMan_dupe, 0);
                Sound_PlayEffect(SEQ_SE_DP_PIRORIRO_sseq);
            }

            CapsuleManager_PressCapsuleUI(appMan_dupe->pageSprites.sprites[11], appMan_dupe->graphicsMan.fontOAM[0]);
        }

        CapsuleManager_SetUIAnimationFromTouch(appMan_dupe->pageSprites.sprites[11], touchScreenState);
        break;
    case UI_CANCEL_SPRITE_ID:
        if (touchScreenState == TOUCH_BUTTON_PRESSED) {
            if (appMan_dupe->stateID != CAPSULE_CANCEL_PRESSED_STATE_ID) {
                appMan_dupe->stateID = CAPSULE_CANCEL_PRESSED_STATE_ID;
                CapsuleManager_SetSelectedCapsule(appMan_dupe, 0);
                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            }

            CapsuleManager_PressCapsuleUI(appMan_dupe->pageSprites.sprites[12], appMan_dupe->graphicsMan.fontOAM[1]);
        }

        CapsuleManager_SetUIAnimationFromTouch(appMan_dupe->pageSprites.sprites[12], touchScreenState);
        break;
    case SEAL_PAGE_SPRITE_ID:
    case SEAL_PAGE_SPRITE_ID + 1:
    case SEAL_PAGE_SPRITE_ID + 2:
    case SEAL_PAGE_SPRITE_ID + 3:
    case SEAL_PAGE_SPRITE_ID + 4:
    case SEAL_PAGE_SPRITE_ID + 5:
    case SEAL_PAGE_SPRITE_ID + 6:
    case SEAL_PAGE_SPRITE_ID + 7: {
        int sealIdx;

        if (touchScreenState == TOUCH_BUTTON_PRESSED) {
            if (SealPlacement_NotMaxSeals(appMan_dupe) == FALSE) {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
                CapsuleGraphics_PrintMessage(appMan_dupe->graphicsMan.windows, 15);
            } else if ((appMan_dupe->sealPages.sealIDs[field] != 0) && (SealCase_GetSealCount(appMan_dupe->sealCount, appMan_dupe->sealPages.sealIDs[field] - 1) != 0)) {
                appMan_dupe->graphicsMan.index = SealPlacement_GetTouchedSeal(appMan_dupe, field);
                sealIdx = CapsuleMenu_GetSealNameIndex(appMan_dupe->sealPages.sealIDs[field]);

                CapsuleGraphics_UpdateSealNameText(appMan_dupe->graphicsMan.windows, sealIdx);
                GiveOrTakeSeal(appMan_dupe->appData->sealCase, appMan_dupe->sealPages.sealIDs[field], -1);
                CapsuleGraphics_UpdateSealCountText(appMan_dupe, field);
                Sound_PlayEffect(SEQ_SE_DP_BOX02_sseq);
            } else if (appMan_dupe->sealPages.sealIDs[field] != 0) {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
                CapsuleGraphics_PrintMessage(appMan_dupe->graphicsMan.windows, 16);
            }
        }
    } break;
    case CAPSULE_SEAL_SPRITE_ID:
    case CAPSULE_SEAL_SPRITE_ID + 1:
    case CAPSULE_SEAL_SPRITE_ID + 2:
    case CAPSULE_SEAL_SPRITE_ID + 3:
    case CAPSULE_SEAL_SPRITE_ID + 4:
    case CAPSULE_SEAL_SPRITE_ID + 5:
    case CAPSULE_SEAL_SPRITE_ID + 6:
    case CAPSULE_SEAL_SPRITE_ID + 7: {
        int renderedIndex;
        int sealIndex;

        if (touchScreenState == TOUCH_BUTTON_PRESSED) {
            renderedIndex = field - 13;
            SealPlacement_HandleTouchscreen(appMan_dupe, touchScreenState, renderedIndex);
            sealIndex = CapsuleMenu_GetSealNameIndex(appMan_dupe->sealRenderInfo[renderedIndex].type);

            CapsuleGraphics_UpdateSealNameText(appMan_dupe->graphicsMan.windows, sealIndex);
            Sound_PlayEffect(SEQ_SE_DP_BOX02_sseq);
        }
    } break;
    default:
        GF_ASSERT(FALSE);
        break;
    }
}

BOOL CapsuleManager_GetGraphicsTaskResult(CapsuleAppManager *appMan)
{
    return appMan->graphicsMan.graphicsTaskResult;
}

void CapsuleManager_SetSelectedCapsule(CapsuleAppManager *appMan, BOOL value)
{
    appMan->graphicsMan.selectedCapsule = value;
}

extern const TouchScreenRect CapsuleUIRects[13];

void CapsuleManager_InitTouchRects(CapsuleAppManager *appMan)
{
    int i;
    const TouchScreenRect emptyRect = { 0, 0, 0, 0 };

    for (i = 0; i < 13; i++) {
        appMan->graphicsMan.touchScreenRects[i] = CapsuleUIRects[i];
    }

    for (; i < CAPSULE_TOUCH_RECTS; i++) {
        appMan->graphicsMan.touchScreenRects[i] = emptyRect;
        appMan->sealRenderInfo[i - 13].touchScreenRect = &appMan->graphicsMan.touchScreenRects[i];
    }

    appMan->graphicsMan.touchScreenActions = TouchScreenActions_RegisterHandler(appMan->graphicsMan.touchScreenRects, CAPSULE_TOUCH_RECTS, CapsuleManager_HandleSpritePress, appMan, HEAP_ID_53);
}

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

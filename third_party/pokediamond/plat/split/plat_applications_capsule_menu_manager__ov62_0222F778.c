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

void CapsuleManager_CopyToActiveCapsule(CapsuleAppManager *appMan)
{
    BallCapsule_Copy(appMan->capsules[*appMan->capsuleIndex].capsule, &appMan->activeCapsule);
}

void CapsuleManager_CopyFromActiveCapsule(CapsuleAppManager *appMan)
{
    BallCapsule_Copy(&appMan->activeCapsule, appMan->capsules[*appMan->capsuleIndex].capsule);
}

void CapsuleManager_GetSealCounts(CapsuleAppManager *appMan)
{
    for (int i = 0; i < SEAL_ID_MAX; i++) {
        appMan->sealCounts[i] = SealCase_GetSealCount(appMan->sealCount, i);
    }
}

void CapsuleManager_SetSealCounts(CapsuleAppManager *appMan)
{
    for (int i = 0; i < SEAL_ID_MAX; i++) {
        SealCase_SetSealQuantity(appMan->sealCount, i, appMan->sealCounts[i]);
    }
}

void CapsuleManager_SetNormalAlpha(void)
{
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2, 11, 7);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, 7, 8);
}

void CapsuleManager_LoadLeadingPokemon(CapsuleAppManager *appMan)
{
    int isEgg;
    Pokemon *pokemon;

    if (appMan->capsules[*appMan->capsuleIndex].pokemonIndex != 0xFF) {
        pokemon = appMan->appData->pokemon[appMan->capsules[*appMan->capsuleIndex].pokemonIndex];
        Pokemon_Copy(pokemon, appMan->pokemon);

        return;
    }

    for (int i = 0; i < appMan->appData->partySize; i++) {
        pokemon = appMan->appData->pokemon[i];
        isEgg = Pokemon_GetValue(pokemon, MON_DATA_IS_EGG, NULL);

        if (isEgg != 0) {
            continue;
        }

        Pokemon_Copy(pokemon, appMan->pokemon);
        break;
    }
}

int CapsuleManager_AnySealsOnCapsule(BallCapsule *capsule)
{
    int i;
    int result = 0;
    int sealCount;
    BallSeal *seal;

    sealCount = 0;

    for (i = 0; i < SEALS_PER_CAPSULE; i++) {
        seal = BallCapsule_GetBallSeals(capsule, i);

        if (BallSeal_GetSealType(seal) != 0) {
            sealCount++;
        }
    }

    if (sealCount != 0) {
        result = 1;
    }

    return result;
}

int CapsuleManager_CapsuleSelectionField(CapsuleAppManager *appMan, int index)
{
    int pokemonIndex;
    int animIdx;
    int result;

    pokemonIndex = appMan->capsuleSprites[index].pokemonIndex;
    animIdx = appMan->capsuleSprites[index].animIdx;

    if ((pokemonIndex == 0xFF) && (animIdx == 0)) {
        result = CAPSULE_MENU_EMPTY_CAPSULE;
    } else if ((pokemonIndex == 0xFF) && (animIdx == 1)) {
        result = CAPSULE_MENU_HAS_SEALS;
    } else if ((pokemonIndex != 0xFF) && (animIdx == 1)) {
        result = CAPSULE_MENU_HAS_POKEMON;
    } else {
        result = CAPSULE_MENU_UNREACHABLE_CASE;
    }

    return result;
}

void CapsuleManager_UpdateStates(CapsuleAppManager *appMan, int funcIndex, int stateID, int alternateState)
{
    if (stateID == 0xFF) {
        appMan->stateID = appMan->alternateState;
    } else {
        appMan->stateID = stateID;
    }

    appMan->funcIndex = funcIndex;
    appMan->alternateState = alternateState;
    appMan->throwStateID = 0;
}

int CapsuleManager_FreeMenuWindow(CapsuleAppManager *appMan)
{
    Window_EraseStandardFrame(&appMan->graphicsMan.windows[1], 1);
    Window_ClearAndCopyToVRAM(&appMan->graphicsMan.windows[1]);
    Menu_Free(appMan->graphicsMan.menu, NULL);
    StringList_Free(appMan->graphicsMan.stringList);
    Window_Remove(&appMan->graphicsMan.windows[1]);

    return 1;
}

int ov76_0223D4FC(CapsuleAppManager *appMan)
{
    CapsuleManager_UpdateStates(appMan, 1, 0, 3);
    return 0;
}

int ov76_0223D50C(CapsuleAppManager *appMan)
{
    SealPlacement_UpdateSeals(appMan);
    SealPlacement_LoadCapsuleSeals(appMan);
    CapsuleGraphics_SetCapsuleSpriteAnim(appMan);
    CapsuleManager_UpdateStates(appMan, 2, 0, 0);

    return 0;
}

int ov76_0223D530(CapsuleAppManager *appMan)
{
    CapsuleManager_UpdateStates(appMan, 3, 0, 3);
    return 0;
}

int ov76_0223D540(CapsuleAppManager *appMan)
{
    CapsuleManager_UpdateStates(appMan, 4, 0, 3);
    return 0;
}

extern const SealListMenuEntry gSealListMenuEntries[5];

extern BOOL (*const sCapsuleFunctions[6])(CapsuleAppManager *appMan);

BOOL CapsuleManager_CallFunction(CapsuleAppManager *appMan)
{
    BOOL result = sCapsuleFunctions[appMan->funcIndex](appMan);
    SpriteSystem_DrawSprites(appMan->graphicsMan.spriteManager);

    return result;
}

BOOL CapsuleManager_HandleCapsulePadMovement(int *capsuleIndex)
{
    int *capsuleIndex_dupe = capsuleIndex;

    if (gSystem.pressedKeysRepeatable & PAD_KEY_RIGHT) {
        (*capsuleIndex_dupe)++;
        (*capsuleIndex_dupe) %= CAPSULE_NUM;
    } else if (gSystem.pressedKeysRepeatable & PAD_KEY_LEFT) {
        if (*capsuleIndex_dupe > 0) {
            (*capsuleIndex_dupe)--;
        } else {
            *capsuleIndex_dupe = CAPSULE_NUM - 1;
        }
    } else if (gSystem.pressedKeysRepeatable & PAD_KEY_UP) {
        if ((*capsuleIndex_dupe / 4) != 0) {
            (*capsuleIndex_dupe) -= 4;
            (*capsuleIndex_dupe) %= CAPSULE_NUM;
        } else {
            return FALSE;
        }
    } else if (gSystem.pressedKeysRepeatable & PAD_KEY_DOWN) {
        if ((*capsuleIndex_dupe / 4) != 2) {
            (*capsuleIndex_dupe) += 4;
            (*capsuleIndex_dupe) %= CAPSULE_NUM;
        } else {
            return FALSE;
        }
    } else {
        return FALSE;
    }

    return TRUE;
}

void CapsuleManager_MoveCursorToCapsule(CapsuleAppManager *appMan, int index, BOOL moveBoth)
{
    s16 x, y;
    int cursorIndex = 0;

    if (index == 0) {
        cursorIndex = 1;
    }

    CapsuleGraphics_GetCapsuleGridLocation(appMan->capsuleIndex[index], &x, &y);
    ManagedSprite_SetPositionXY(appMan->cursor[index], x, y);

    if (moveBoth == 1) {
        appMan->capsuleIndex[cursorIndex] = appMan->capsuleIndex[index];
        CapsuleGraphics_GetCapsuleGridLocation(appMan->capsuleIndex[cursorIndex], &x, &y);
        ManagedSprite_SetPositionXY(appMan->cursor[cursorIndex], x, y);
    }
}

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

#include "gts_application/avatar.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "gts_application/application.h"
#include "gts_application/gts.h"

#include "appearance.h"
#include "graphics.h"
#include "heap.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct AvatarAnimationData {
    int state;
    int y;
    int gender;
    GTSApplicationState *appState;
} AvatarAnimationData;

enum AvatarAnimState {
    AVATARANIM_INITIAL_SLIDE,
    AVATARANIM_WAIT_FOR_ANIM,
    AVATARANIM_SECONDARY_SLIDE,
    AVATARANIM_FINISH
};

void GTSAvatar_LoginAnimTask(SysTask *task, void *param);
void GTSAvatar_LogoutAnimTask(SysTask *task, void *param);
void GTSAvatar_SetSpritePosition(Sprite *sprite, int x, int y);
void GTSAvatar_SetPlayerAnimation(AvatarAnimationData *animData, int animIndex);
void GTSAvatar_LoadGraphics(GTSApplicationState *appState);
void GTSAvatar_LoadTrainerSprite(NNSG2dCharacterData *charData, NNSG2dPaletteData *plttData, int slotIndex, int appearance, int gender);
int GTSAvatar_GetSlotBaseAnim(int slotIndex);

extern const u16 sSearchResultSpritePositions[7][2];

void GTSAvatar_Init(GTSApplicationState *appState, int gender);

void GTSAvatar_BeginLoginAnimation(GTSApplicationState *appState, int gender);

void GTSAvatar_SetPlayerAnimation(AvatarAnimationData *animData, int animIndex);

void GTSAvatar_LoginAnimTask(SysTask *task, void *param);

void GTSAvatar_BeginLogoutAnimation(GTSApplicationState *appState, int gender);

void GTSAvatar_LogoutAnimTask(SysTask *task, void *param);

void GTSAvatar_SetSpritePosition(Sprite *sprite, int x, int y);

extern const TouchScreenRect sSearchResultTouchRects[8];

int GTSAvatar_GetTouchedSearchResult(int resultCount);

void GTSAvatar_ShowSearchResults(GTSApplicationState *appState, int resultCount, int showIdle)
{
    if ((resultCount != 0) && (showIdle == 1)) {
        Sound_PlayEffect(SEQ_SE_DP_TELE2_sseq);
    }

    for (int i = 0; i < GTS_MAX_SEARCH_RESULTS; i++) {
        if (i < resultCount) {
            int appearance = appState->searchResults[i].trainerAppearance;
            int gender = appState->searchResults[i].trainerGender;

            GTSAvatar_LoadTrainerSprite(appState->avatarCharData, appState->avatarPaletteData, i, appearance, gender);

            if (showIdle) {
                Sprite_SetAnim(appState->avatarSprites[i + 1], 14 + i * 4);
            } else {
                Sprite_SetAnim(appState->avatarSprites[i + 1], 17 + i * 4);
            }

            Sprite_SetDrawFlag(appState->avatarSprites[i + 1], TRUE);
        } else {
            Sprite_SetDrawFlag(appState->avatarSprites[i + 1], FALSE);
        }
    }
}

int GTSAvatar_GetSlotBaseAnim(int slotIndex);

void GTSAvatar_HighlightSearchResults(GTSApplicationState *appState);

void GTSAvatar_LoadGraphics(GTSApplicationState *appState);

extern const u16 sSearchResultVRAMAddresses[7];

void GTSAvatar_LoadTrainerSprite(NNSG2dCharacterData *charData, NNSG2dPaletteData *plttData, int slotIndex, int appearance, int gender);

void GTSAvatar_FreeGraphics(GTSApplicationState *appState);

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

void GTSAvatar_ShowSearchResults(GTSApplicationState *appState, int resultCount, int showIdle);

int GTSAvatar_GetSlotBaseAnim(int slotIndex);

void GTSAvatar_HighlightSearchResults(GTSApplicationState *appState);

void GTSAvatar_LoadGraphics(GTSApplicationState *appState);

extern const u16 sSearchResultVRAMAddresses[7];

void GTSAvatar_LoadTrainerSprite(NNSG2dCharacterData *charData, NNSG2dPaletteData *plttData, int slotIndex, int appearance, int gender)
{
    int appearanceIdx;
    u8 *charRawData, *plttRawData;

    appearanceIdx = Appearance_GetIndex(gender, appearance);
    charRawData = (u8 *)charData->pRawData;
    plttRawData = (u8 *)plttData->pRawData;

    GXS_LoadOBJ(&charRawData[((4 * 4) * 3) * appearanceIdx * 0x20], sSearchResultVRAMAddresses[slotIndex], (4 * 4) * 0x20);
    GXS_LoadOBJPltt(&plttRawData[appearanceIdx * 32], (slotIndex + 2) * 32, 32);
}

void GTSAvatar_FreeGraphics(GTSApplicationState *appState);

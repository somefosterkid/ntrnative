#include "applications/capsule_menu/placement.h"

#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */
#include <string.h>

#include "struct_defs/seal_case.h"

#include "applications/capsule_menu/main.h"
#include "battle_anim/ov12_02237E54.h"

#include "ball_seal_info.h"
#include "game_overlay.h"
#include "palette.h"
#include "sprite_system.h"
#include "system.h"
#include "touch_screen.h"

FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);

void NitroStaticInit(void)
{
    Overlay_LoadByID(FS_OVERLAY_ID(overlay11), 2);
    Overlay_LoadByID(FS_OVERLAY_ID(battle_anim), 2);
}

void SealPlacement_SealTouchRange(TouchScreenRect *rect, u8 x, u8 y);

void SealPlacement_ScreenRect(TouchScreenRect *rect);

void SealPlacement_UpdateSealTouchRect(TouchScreenRect *rect, ManagedSprite *sprite, BOOL touchingSprite);

void SealPlacement_OffsetSeals(CapsuleAppManager *appMan);

void SealPlacement_UpdateSealsFromCapsule(CapsuleAppManager *appMan);

int SealPlacement_GetTouchedSeal(CapsuleAppManager *appMan, u8 sealIndex);

BOOL SealPlacement_NotMaxSeals(CapsuleAppManager *appMan);

void SealPlacement_SetSealRenderPriorities(CapsuleAppManager *appMan, u8 index);

void SealPlacement_LoadSeal(CapsuleAppManager *appMan, u8 type, u8 sealIndex);

void SealPlacement_UpdateSeals(CapsuleAppManager *appMan);

BOOL SealPlacement_InitSeal(CapsuleAppManager *appMan, u8 sealIndex);

BOOL SealPlacement_HandleTouchscreen(CapsuleAppManager *appMan, u32 touchscreenState, u8 index);

void SealPlacement_FreeInactiveSeals(CapsuleAppManager *appMan);

void SealPlacement_DrawActiveSeals(CapsuleAppManager *appMan, int flag);

BOOL SealPlacement_SealIsValid(CapsuleAppManager *appMan, int index);

void SealPlacement_FreeSeal(CapsuleAppManager *appMan, int sealIndex);

void SealPlacement_UpdateSealOamMode(CapsuleAppManager *appMan, int index);

BOOL SealPlacement_AnySealsChanged(CapsuleAppManager *appMan);

void SealPlacement_UpdateSealXY(CapsuleAppManager *appMan, int sealIndex);

void SealPlacement_LoadCapsuleSeals(CapsuleAppManager *appMan);

void SealPlacement_GetCapsuleSeals(BallCapsule *capsule, CapsuleAppManager *appMan);

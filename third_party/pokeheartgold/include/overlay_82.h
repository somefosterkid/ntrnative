#ifndef POKEHEARTGOLD_OVERLAY_82_H
#define POKEHEARTGOLD_OVERLAY_82_H

#include "global.h"
#include "overlay_manager.h"
#include "gf_gfx_planes.h"
#include "bg_window.h"
#include "sys_task.h"
#include "yes_no_prompt.h"

struct BattleHallApp;

s32 ov82_0223DF74(OverlayManager *arg0);

void ov82_0223E070(struct BattleHallApp *arg0);

void ov82_0223E8C4(struct BattleHallApp *arg0);

void ov82_0223EB3C(void *arg0);
void ov82_0223EB9C(struct BattleHallApp *arg0);

void ov82_0223EECC(struct BattleHallApp *arg0, GFBgLayer layer);

void ov82_0223F10C(void *arg0, Window *arg1, u32 arg2, u32 arg3, u32 arg4);

void ov82_0223F224(void *arg0);

s32 ov82_0223F53C(void *arg0);

void ov82_0223F74C(void *arg0, s16 arg1);
void ov82_0223F764(int netID, int unused, void *unused2, void *unused3);
void ov82_0223F770(void *arg0, s16 arg1, s16 arg2);

void ov82_0223F7B4(s32 netID, s32 unused, void *data, void *context);

void ov82_0223F808(void *arg0, s16 arg1, s16 arg2);

void ov82_0223F814(s32 netID, s32 unused, void *data, void *context);

void ov82_0223F84C(struct BattleHallApp *arg0);

void ov82_0223F8E4(struct BattleHallApp *arg0);

void ov82_0223F948(s32 arg0);

YesNoPrompt *ov82_0223FDB8(enum HeapID heapID);

YesNoResponse ov82_0223FE18(YesNoPrompt *yesNoPrompt);
struct BattleHallAppSprite;
void ov82_0223FCB0(struct BattleHallAppSprite *sprite, BOOL draw);

#endif // POKEHEARTGOLD_OVERLAY_82_H

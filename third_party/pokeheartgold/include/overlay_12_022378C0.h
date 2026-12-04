#ifndef POKEHEARTGOLD_OVERLAY_12_022378C0_H
#define POKEHEARTGOLD_OVERLAY_12_022378C0_H

#include "global.h"
#include "sys_task.h"
#include "overlay_manager.h"
#include "gf_3d_vramman.h"

void ov12_022396E8(GF3DVramMan *vramMan);
void ov12_022396F0(void);

void ov12_022397E4(void *commState);

void ov12_0223998C(SysTask *arg0, void *arg1);
void ov12_022399BC(void);

BOOL ov12_0223A0D4(OverlayManager *man);
BOOL ov12_0223A218(OverlayManager *man);

BOOL ov12_0223A3A8(OverlayManager *man);

BOOL ov12_0223A5E4(OverlayManager *man);

void ov12_0223A7A0(void);

struct BattleSystem;
struct FieldBattleDTO;
struct OpponentData;

u32 ov12_022395BC(s32 trainerClass);
void ov12_0223A664(struct BattleSystem *battleSys, struct FieldBattleDTO *dto);
void ov12_02260EA4(struct BattleSystem *battleSystem, struct OpponentData *battlerData);
void sub_02074E5C(struct BattleSystem *battleSystem);

#endif // POKEHEARTGOLD_OVERLAY_12_022378C0_H

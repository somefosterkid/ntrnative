#ifndef POKEHEARTGOLD_OVERLAY_80_022340E8
#define POKEHEARTGOLD_OVERLAY_80_022340E8

#include "frontier_graphics.h"
#include "frontier/frontier_map.h"
#include "frontier/overlay_80_02229EE0.h"

#include "battle_arcade_game_board.h"
#include "overlay_80_battle_arcade.h"
#include "save.h"
#include "overlay_80_battle_arcade.h"


struct BattleArcade *BattleArcadeData_Alloc(SaveData *saveData, u32 a1, u8 a2, u32 a3, u32 a4, u32 a5, u16 *a6);
void BattleArcadeData_Init(void *a0, u32 a1);
void BattleArcadeData_Free(void *a0);
int BattleArcade_GetWonBattlePoints(BattleArcade *ctx, Party *playerParty, Party *opponentParty, int a3);
void ov80_02235364(Party *party, Party *playerParty, int a2, int a3);
BOOL ov80_02237D8C(u8 a0);
void ov80_02234550(BattleArcade *battleArcade, GAME_BOARD_ARGS *args);
void BattleArcade_SetPartyBeforeBattle(BattleArcade *ctx);
void BattleArcade_SetPartyAfterBattle(BattleArcade *ctx);
void ov80_02234588(BattleArcade *ctx, u8 a1);
u32 ov80_02234764(BattleArcade *ctx);
u16 ov80_02234774(BattleArcade *ctx, u8 a0);
void ov80_022347B8(BattleArcade *ctx);
void ov80_022347C4(BattleArcade *ctx);
u16 ov80_02234770(BattleArcade *ctx);
void ov80_02234A74(BattleArcade *ctx, FrontierGraphics *map, u16 a2);
void ov80_02234B24(BattleArcade *ctx, FrontierGraphics *map, u16 a2);
void ov80_02234BEC(BattleArcade *ctx, FrontierGraphics *map, u16 a2);
void ov80_02234CB0(BattleArcade *ctx, FrontierGraphics *map, u16 a2);
void ov80_02234968(BattleArcade *ctx, FrontierGraphics *map);
void ov80_02234A38(BattleArcade *ctx, FrontierGraphics *map);
u32 ov80_022347A8(BattleArcade *ctx, u32 a1);
void ov80_02234B7C(BattleArcade *ctx, FrontierGraphics *map, u16 a2, u16 a3);
void ov80_02234BB4(BattleArcade *ctx, FrontierGraphics *map, u16 a2, u16 a3);
void ov80_02234DC4(u8 a0, u8 a1);
u32 ov80_02235324(BattleArcade *ctx);
BOOL ov80_02234E50(BattleArcade *ctx, u32 a1, u32 a2);
void ov80_02234E98(BattleArcade *ctx, u8 a1);
void ov80_02234D04(BattleArcade *ctx, FrontierGraphics *map, u32 a0, u32 a1, u32 a2);

#endif

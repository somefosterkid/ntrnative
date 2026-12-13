#include "battle_sub_menus/battle_sub_menu_cursor.h"

#include "battle/cursor_renderer.h"

#include "heap.h"
#include "sound_playback.h"
#include "system.h"

#define CURSOR_STARTING_INDEX      0
#define NULL_POSITION_INDEX        0xff
#define ALL_POSITIONS_ENABLED_MASK 0xffffffff

BattleSubMenuCursor *MakeBattleSubMenuCursor(enum HeapID heapID);

void DeleteBattleSubMenuCursor(BattleSubMenuCursor *cursor);

CursorRenderer *GetBattleSubMenuCursorSprites(BattleSubMenuCursor *cursor);

BOOL IsBattleSubMenuCursorVisible(BattleSubMenuCursor *cursor);

void sub_0202B40C(BattleSubMenuCursor *cursor, BOOL isVisible)
{
    cursor->isVisible = isVisible;
}

void SetBattleSubMenuCursorSprites(BattleSubMenuCursor *cursor, CursorRenderer *sprites);

void SetBattleSubMenuCursorCurrentPosition(BattleSubMenuCursor *cursor, u8 positionIndex);

void ResetBattleSubMenuCursorCurrentPosition(BattleSubMenuCursor *cursor);

void SetBattleSubMenuCursorPositions(BattleSubMenuCursor *cursor, const GridMenuCursorPosition *positions);

void SetBattleSubMenuCursorEnabledPositionsMask(BattleSubMenuCursor *cursor, u32 mask);

u8 IsCursorVisible(BattleSubMenuCursor *cursor);

BOOL CheckShouldStorePreviousPosition(const GridMenuCursorPosition *newPosition, u8 incomingDirection);

u32 BattleSubMenuCursorTick(BattleSubMenuCursor *cursor);

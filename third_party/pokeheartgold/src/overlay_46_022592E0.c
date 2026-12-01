#include "global.h"
#include "bg_window.h"
#include "sprite.h"

struct BattleFactoryAppCursorSprite;
struct CoordinatesS16;
struct Sprite;
typedef struct CoordinatesS16 CoordinatesS16;
typedef struct BattleFactoryAppCursorSprite {
    u8 numSlots;
    u8 cursorMode;
    u8 currentSlot;
    u8 selectionActive;
    const CoordinatesS16 *positions;
    const u8 *animIDs;
    BgConfig *bgConfig;
    u8 numBallSlots;
} BattleFactoryAppCursor;

void ov46_022592E0(BattleFactoryAppCursor *cursor);

void ov46_022592E0(BattleFactoryAppCursor *cursor)
{
    DoScheduledBgGpuUpdates(cursor->bgConfig);
}

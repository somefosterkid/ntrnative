// SaveTargetSelectMenuCursorPos: the target select menu's cursor, remembered for the battler's next turn. Stands for
// arm9/overlays/11/asm/SaveTargetSelectMenuCursorPos.s (D/P overlay 11, 0x0225C420). Hand-written from the asm and
// Platinum's BattleSubscreen (the offsets 0x69E and 0x6A0 of the DS struct are its battlerType and targetingLayout); the
// decomp's export (m2c) had a loop whose bound was computed once and pointers as s32, so it is not used.
#include "battle/battle_display.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "struct_defs/battler_data.h"

// ov11_0225F690: three rows (by y) of two bytes: the target slot a cursor position (x, y) stands for
extern const u8 ov11_0225F690[3][2];

void SaveTargetSelectMenuCursorPos(BattleSubscreen *btlSubscreen, int target)
{
    int x, y;
    BattlerData *battlerData;
    SavedCursorPosition *savedPos;

    if (target == 4) {
        return;
    }

    battlerData = BattleSystem_GetBattlerData(btlSubscreen->battleSys, BattleSystem_GetBattlerOfType(btlSubscreen->battleSys, btlSubscreen->battlerType));
    savedPos = BattlerData_GetSavedCursorPosition(battlerData);
    savedPos->targetingLayout = btlSubscreen->targetingLayout;

    for (y = 0; y < 3; y++) {
        for (x = 0; x < 2; x++) {
            if (target == ov11_0225F690[y][x]) {
                savedPos->targetSelectX = x;
                savedPos->targetSelectY = y;
                return;
            }
        }
    }
}

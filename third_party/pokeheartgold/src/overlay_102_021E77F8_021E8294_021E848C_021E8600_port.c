#include "global.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
// Asm-only on the DS (asm/overlay_102_021E77F8_021E8294_021E848C.s); typed body for the native port.
// Moves the category cursor of the easy chat group screen with the D-pad (up/down/left/right neighbour table).
#include "overlay_102_easy_chat_app.h"

BOOL ov102_021E8600(EasyChatApp *easyChatApp);

BOOL ov102_021E8600(EasyChatApp *easyChatApp) {
    static const struct {
        u8 up;
        u8 down;
        u8 left;
        u8 right;
    } adjacentGroups[] = {
        { 0xFE, 3, 2, 1 },  // pokemon
        { 0xFE, 4, 0, 2 },      // pokemon 2
        { 0xFE, 5, 1, 0 },      // move
        { 0, 6, 5, 4 },         // move 2
        { 1, 7, 3, 5 },         // status
        { 2, 8, 4, 3 },         // trainer
        { 3, 9, 8, 7 },         // people
        { 4, 10, 6, 8 },        // greetings
        { 5, 11, 7, 6 },        // lifestyle
        { 6, 0xFE, 11, 10 },    // feelings
        { 7, 0xFE, 9, 11 },     // tough words
        { 8, 0xFE, 10, 9 },     // union
        { 9, 0, 0xFE, 0xFE },   // mode / cancel
    };
    u32 cursorPos = easyChatApp->categoryCursorPos;

    if (cursorPos == 0xFE) {
        cursorPos = 12;
    }

    if (easyChatApp->categoryCursorPos != 0xFE) {
        easyChatApp->prevCategoryCursorPos = easyChatApp->categoryCursorPos;

        if (easyChatApp->pressedKeysRepeatable & 0x0040) {
            easyChatApp->categoryCursorPos = adjacentGroups[cursorPos].up;
            return TRUE;
        }
        if (easyChatApp->pressedKeysRepeatable & 0x0080) {
            easyChatApp->categoryCursorPos = adjacentGroups[cursorPos].down;
            return TRUE;
        }
        if (easyChatApp->pressedKeysRepeatable & 0x0020) {
            easyChatApp->categoryCursorPos = adjacentGroups[cursorPos].left;
            return TRUE;
        }
        if (easyChatApp->pressedKeysRepeatable & 0x0010) {
            easyChatApp->categoryCursorPos = adjacentGroups[cursorPos].right;
            return TRUE;
        }
    } else {
        if (easyChatApp->pressedKeysRepeatable & 0x0040) {
            easyChatApp->categoryCursorPos = adjacentGroups[12].up + (easyChatApp->prevCategoryCursorPos % 3);
            return TRUE;
        }
        if (easyChatApp->pressedKeysRepeatable & 0x0080) {
            easyChatApp->categoryCursorPos = adjacentGroups[12].down + (easyChatApp->prevCategoryCursorPos % 3);
            return TRUE;
        }
    }

    return FALSE;
}
#endif

#include "global.h"
#include "constants/heap.h"
#include "voice_chat.h"

int VCT_AddConferenceClient(u8 aid);

BOOL ov00_021E7AF4(int newClientsBitmap, int currentClientID);

BOOL ov00_021E7AF4(int newClientsBitmap, int currentClientID) {
    int i, clientAddError;

    if (!(_0221A684.manager) || (_0221A684.manager->mode != VCT_MODE_CONFERENCE)) {
        return 0;
    }

    for (i = 0; i < 4; i++) {
        if (i == currentClientID) {
            continue;
        }

        if (newClientsBitmap & (1 << i)) {
            if (_0221A684.manager->occupiedConfSeats[i] == 1) {
                continue;
            }

            clientAddError = VCT_AddConferenceClient(i);

            if (clientAddError != 0) {
                return 0;
            } else {
                _0221A684.manager->occupiedConfSeats[i] = 1;
            }
        }
    }

    return 1;
}

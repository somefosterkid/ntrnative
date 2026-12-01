#include "global.h"

#include "unk_02035900_work.h"

void sub_02036BE4(void);

// Asm-only on the DS (asm/unk_02035900_0203690C_02036AD8.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
enum MovementState {
    MOVEMENT_STATE_NORMAL = 0,
    MOVEMENT_STATE_RANDOM,
    MOVEMENT_STATE_REVERSE,
};

#define DIRECTION_KEYS (PAD_KEY_LEFT | PAD_KEY_RIGHT | PAD_KEY_UP | PAD_KEY_DOWN)

// Rewrites the held direction keys of the send buffer by the player's movement state.
void sub_02036BE4(void) {
    CommunicationSystem *comm = _021D4140.sCommunicationSystem;
    u16 newHeldKeys = 0;

    if (comm->playerMovementState == MOVEMENT_STATE_NORMAL) {
        return;
    }
    if (!(comm->sendHeldKeys & DIRECTION_KEYS)) {
        return;
    }

    if (comm->playerMovementState == MOVEMENT_STATE_REVERSE) {
        if (comm->sendHeldKeys & PAD_KEY_LEFT) {
            newHeldKeys |= PAD_KEY_RIGHT;
        }
        if (comm->sendHeldKeys & PAD_KEY_RIGHT) {
            newHeldKeys |= PAD_KEY_LEFT;
        }
        if (comm->sendHeldKeys & PAD_KEY_UP) {
            newHeldKeys |= PAD_KEY_DOWN;
        }
        if (comm->sendHeldKeys & PAD_KEY_DOWN) {
            newHeldKeys |= PAD_KEY_UP;
        }
    } else if (comm->randomPadKey) {
        newHeldKeys = comm->randomPadKey;
        comm->randomPadKeyTimer--;
        if (comm->randomPadKeyTimer < 0) {
            comm->randomPadKey = 0;
        }
    } else {
        switch (MATH_Rand32(&comm->rand, 4)) {
        case 0:
            newHeldKeys = PAD_KEY_LEFT;
            break;
        case 1:
            newHeldKeys = PAD_KEY_RIGHT;
            break;
        case 2:
            newHeldKeys = PAD_KEY_UP;
            break;
        case 3:
            newHeldKeys = PAD_KEY_DOWN;
            break;
        }
        comm->randomPadKeyTimer = MATH_Rand32(&comm->rand, 16);
        comm->randomPadKey = newHeldKeys;
    }

    comm->sendHeldKeys &= ~DIRECTION_KEYS;
    comm->sendHeldKeys += newHeldKeys;
}
#endif

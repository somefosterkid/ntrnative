#include "global.h"
#include "unk_02031B0C.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
// asm-only on the DS (asm/unk_02031B0C_02031BD4_02032354.s); this typed body is the PC build's.
// Ages the mixing apricorn juice: each queued apricorn (3 bits of queuedApricorns) shifts the five flavors by a row
// of _020F68DE (5 signed bytes per apricorn kind), clamped to 0..63; the total is capped at 100.
extern const s8 _020F68DE[];

void sub_02032354(SaveApricornBox *box);

void sub_02032354(SaveApricornBox *box) {
    s8 flavors[5];
    s8 order[5];
    u32 queued;
    int round;
    int i;
    int j;

    queued = box->queuedApricorns;
    for (i = 0; i < 5; i++) {
        flavors[i] = box->juice.flavors[i];
    }
    for (round = 0; round < 5; round++) {
        BOOL penalize = FALSE;
        u32 kind = (u8)(queued & 7);
        u32 total = 0;
        u32 bestIdx = 0;
        u32 bestVal = 0;
        u32 val = 0;
        const s8 *delta;

        if (kind == 0) {
            break;
        }
        kind = (u8)(kind - 1);
        for (i = 0; i < 5; i++) {
            order[i] = i;
        }
        for (i = 0; i < 2; i++) {
            for (j = i + 1; j < 5; j++) {
                s8 a = order[i];
                s8 b = order[j];
                if (flavors[a] <= flavors[b] && (flavors[a] != flavors[b] || a >= b)) {
                    order[i] = b;
                    order[j] = a;
                }
            }
        }
        delta = &_020F68DE[kind * 5];
        for (i = 0; i < 5; i++) {
            val = (s8)(flavors[i] + delta[i]);
            if (delta[i] > 0 && flavors[order[0]] != 0 && order[0] != i && flavors[order[1]] != 0 && order[1] != i) {
                penalize = TRUE;
            }
            if ((s32)val >= 0x3F) {
                val = 0x3F;
            } else if ((s32)val < 0) {
                val = 0;
            }
            if ((kind == 6 || (s32)val <= flavors[i]) && (s32)val > (s32)bestVal) {
                bestVal = val & 0xFF;
                bestIdx = i;
            }
            flavors[i] = val;
            total = (total + val) & 0xFF;
        }
        queued >>= 3;
        if (penalize) {
            if (box->juice.mildness < 10) {
                box->juice.mildness = 0;
            } else {
                box->juice.mildness -= 10;
            }
        }
        if (kind != 5 && total > 100) {
            flavors[bestIdx] -= total - 100;
        }
    }
    for (i = 0; i < 5; i++) {
        box->juice.flavors[i] = flavors[i];
    }
    box->juiceServings = 3;
    box->queuedApricorns = 0;
}
#endif

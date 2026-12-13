
#include "mystery_gift.h"

#include <nitro.h>
#include <string.h>

#include "error_handling.h"

/* Diamond/Pearl MysteryGift save block: every PGT / WonderCard slot is in use when its validity word is set
 * (MYSTERY_GIFT_SLOT_VALID), not when its gift type is valid as in Platinum; D/P does not refresh the checksum here. */

BOOL sub_0202ADF0(MysteryGift *mysteryGift);
BOOL sub_0202AE0C(MysteryGift *mysteryGift);
BOOL sub_0202AC98(MysteryGift *mysteryGift, const PGT *pgt, int wondercardSlot);
void sub_0202AEC4(MysteryGift *mysteryGift, int wondercardSlot);

/* Platinum: MysteryGift_SaveSize */
int sub_0202AC20(void)
{
    return sizeof(MysteryGift);
}

/* Platinum: MysteryGift_Init (D/P link name MysteryGift_TryGetPgt is a misnomer) */
void MysteryGift_TryGetPgt(MysteryGift *mysteryGift)
{
}

/* Platinum: MysteryGift_TryGetPgt; an invalid slot is cleared */
PGT *sub_0202AC2C(MysteryGift *mysteryGift, int pgtSlot)
{
    GF_ASSERT(pgtSlot < NUM_PGT_SLOTS);

    if (mysteryGift->pgtSlotValid[pgtSlot] == MYSTERY_GIFT_SLOT_VALID) {
        return &mysteryGift->pgts[pgtSlot];
    }

    mysteryGift->pgtSlotValid[pgtSlot] = 0;
    return NULL;
}

/* Platinum: MysteryGift_TryGetWonderCard */
WonderCard *sub_0202AC64(MysteryGift *mysteryGift, int wcSlot)
{
    GF_ASSERT(wcSlot < NUM_WONDERCARD_SLOTS);

    if (mysteryGift->wcSlotValid[wcSlot] != 0) {
        return &mysteryGift->wonderCards[wcSlot];
    }

    return NULL;
}

/* Platinum: MysteryGift_TrySavePgt */
BOOL sub_0202AC98(MysteryGift *mysteryGift, const PGT *pgt, int wondercardSlot)
{
    int pgtSlot;

    if (sub_0202ADF0(mysteryGift) == FALSE) {
        return FALSE;
    }

    for (pgtSlot = 0; pgtSlot < NUM_PGT_SLOTS; pgtSlot++) {
        if (mysteryGift->pgtSlotValid[pgtSlot] == 0) {
            MI_CpuCopy8(pgt, &mysteryGift->pgts[pgtSlot], sizeof(PGT));
            mysteryGift->pgtSlotValid[pgtSlot] = MYSTERY_GIFT_SLOT_VALID;
            mysteryGift->pgts[pgtSlot].wondercardSlot = wondercardSlot;
            return TRUE;
        }
    }

    return FALSE;
}

/* Platinum: MysteryGift_TrySaveWondercard */
BOOL sub_0202AD08(MysteryGift *mysteryGift, const WonderCard *wonderCard)
{
    int wondercardSlot;

    if (sub_0202AE0C(mysteryGift) == FALSE) {
        return FALSE;
    }

    if (wonderCard->eventHeader.savePgt == TRUE && sub_0202ADF0(mysteryGift) == FALSE) {
        return FALSE;
    }

    for (wondercardSlot = 0; wondercardSlot < NUM_WONDERCARD_SLOTS; wondercardSlot++) {
        if (mysteryGift->wcSlotValid[wondercardSlot] == 0) {
            MI_CpuCopy8(wonderCard, &mysteryGift->wonderCards[wondercardSlot], sizeof(WonderCard));
            mysteryGift->wcSlotValid[wondercardSlot] = MYSTERY_GIFT_SLOT_VALID;

            if (wonderCard->eventHeader.savePgt == TRUE) {
                sub_0202AC98(mysteryGift, &wonderCard->pgt, wondercardSlot + 1);
            }

            return TRUE;
        }
    }

    return FALSE;
}

/* Platinum: MysteryGift_FreePgtSlotInternal (D/P takes a 1-based slot) */
BOOL sub_0202AD94(MysteryGift *mysteryGift, int pgtSlot)
{
    GF_ASSERT(pgtSlot - 1 < NUM_PGT_SLOTS);

    pgtSlot--;
    mysteryGift->pgtSlotValid[pgtSlot] = 0;
    mysteryGift->pgts[pgtSlot].wondercardSlot = 0;
    return TRUE;
}

/* Platinum: MysteryGift_FreeWcErasePgt (D/P does not unset the received ID) */
BOOL sub_0202ADC8(MysteryGift *mysteryGift, int wondercardSlot)
{
    GF_ASSERT(wondercardSlot < NUM_WONDERCARD_SLOTS);

    mysteryGift->wcSlotValid[wondercardSlot] = 0;
    sub_0202AEC4(mysteryGift, wondercardSlot + 1);
    return TRUE;
}

/* Platinum: MysteryGift_CheckFreePgtSlotExists */
BOOL sub_0202ADF0(MysteryGift *mysteryGift)
{
    int pgtSlot;

    for (pgtSlot = 0; pgtSlot < NUM_PGT_SLOTS; pgtSlot++) {
        if (mysteryGift->pgtSlotValid[pgtSlot] == 0) {
            return TRUE;
        }
    }

    return FALSE;
}

/* Platinum: MysteryGift_CheckFreeWcSlotExists */
BOOL sub_0202AE0C(MysteryGift *mysteryGift)
{
    int wondercardSlot;

    for (wondercardSlot = 0; wondercardSlot < NUM_WONDERCARD_SLOTS; wondercardSlot++) {
        if (mysteryGift->wcSlotValid[wondercardSlot] == 0) {
            return TRUE;
        }
    }

    return FALSE;
}

/* Platinum: MysteryGift_CheckIsPgtSlotOccupied */
BOOL sub_0202AE28(const MysteryGift *mysteryGift, int pgtSlot)
{
    GF_ASSERT(pgtSlot < NUM_PGT_SLOTS);

    if (mysteryGift->pgtSlotValid[pgtSlot] == 0) {
        return FALSE;
    }

    return TRUE;
}

/* Platinum: MysteryGift_CheckIsWcSlotOccupied */
BOOL sub_0202AE4C(const MysteryGift *mysteryGift, int wondercardSlot)
{
    GF_ASSERT(wondercardSlot < NUM_WONDERCARD_SLOTS);

    if (mysteryGift->wcSlotValid[wondercardSlot] == 0) {
        return FALSE;
    }

    return TRUE;
}

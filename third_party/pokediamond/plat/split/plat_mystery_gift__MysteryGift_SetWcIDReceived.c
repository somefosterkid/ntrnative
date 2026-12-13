#include "pch/global_pch.h"
#define ErrorHandling_AssertFail GF_AssertFail
#include "mystery_gift.h"

#include <nitro.h>
#include <string.h>

#include "constants/savedata/save_table.h"

#include "savedata/save_table.h"

#include "savedata.h"
#include "notwin/fwd_decls/GF_AssertFail.h"

static PGT *MysteryGift_TryGetPgt(MysteryGift *mysteryGift, int pgtSlot);
static BOOL MysteryGift_FreePgtSlotInternal(MysteryGift *mysteryGift, int pgtSlot);
static BOOL MysteryGift_CheckIsPgtSlotOccupied(const MysteryGift *mysteryGift, int pgtSlot);
static void MysteryGift_FreePgtSlotForWc(MysteryGift *mysteryGift, int wondercardSlot);
static void MysteryGift_UnsetWcIDReceived(MysteryGift *mysteryGift, int wonderCardID);

int MysteryGift_SaveSize(void);

void MysteryGift_Init(MysteryGift *mysteryGift);

BOOL CheckIsValidWcType(u16 type);

PGT *MysteryGift_TryGetPgt(MysteryGift *mysteryGift, int pgtSlot);

WonderCard *MysteryGift_TryGetWonderCard(MysteryGift *mysteryGift, int wcSlot);

BOOL MysteryGift_TrySavePgt(MysteryGift *mysteryGift, const PGT *pgt, int wondercardSlot);

BOOL MysteryGift_TrySaveWondercard(MysteryGift *mysteryGift, const WonderCard *wonderCard);

BOOL MysteryGift_FreePgtSlotInternal(MysteryGift *mysteryGift, int pgtSlot);

BOOL MysteryGift_FreeWcErasePgt(MysteryGift *mysteryGift, int wondercardSlot);

BOOL MysteryGift_FreeWcSlot(MysteryGift *mysteryGift, int wondercardSlot);

BOOL MysteryGift_CheckFreePgtSlotExists(MysteryGift *mysteryGift);

BOOL MysteryGift_CheckFreeWcSlotExists(MysteryGift *mysteryGift);

BOOL MysteryGift_CheckIsPgtSlotOccupied(const MysteryGift *mysteryGift, int pgtSlot);

BOOL MysteryGift_CheckIsWcSlotOccupied(const MysteryGift *mysteryGift, int wondercardSlot);

BOOL MysteryGift_CheckHasWonderCards(const MysteryGift *mysteryGift);

BOOL MysteryGift_CheckWcHasPgtSaved(const MysteryGift *mysteryGift, int wondercardSlot);

void MysteryGift_FreePgtSlotForWc(MysteryGift *mysteryGift, int wondercardSlot);

BOOL MysteryGift_GetWcIDReceived(MysteryGift *mysteryGift, int wondercardID);

void MysteryGift_SetWcIDReceived(MysteryGift *mysteryGift, int wonderCardID)
{
    GF_ASSERT(wonderCardID < NUM_WONDERCARD_FLAGS);

    mysteryGift->received[wonderCardID / 8] |= 1 << (wonderCardID & 7);
}

void MysteryGift_UnsetWcIDReceived(MysteryGift *mysteryGift, int wondercardID);

BOOL MysteryGift_GetMysteryGiftUnlockedFlag(MysteryGift *mysteryGift);

void MysteryGift_SetMysteryGiftUnlockedFlag(MysteryGift *mysteryGift);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern MysteryGift *sMysteryGift __asm__("dp_plat_mystery_gift_sMysteryGift");
#else
extern MysteryGift *sMysteryGift;
#endif

void MysteryGift_Load(SaveData *saveData, int unused);

void MysteryGift_Unload(SaveData *saveData, int unused);

int MysteryGift_TryGetFirstValidPgtSlot(void);

int MysteryGift_TryGetPgtType(int pgtSlot);

GiftData *MysteryGift_TryGetPgtData(int pgtSlot);

void MysteryGift_FreePgtSlot(int pgtSlot);

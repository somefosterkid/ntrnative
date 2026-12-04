#include "global.h"

#include "heap.h"
#include "overlay_80_battle_tower.h"
#include "scrcmd_9.h"

void *ov80_02229F04(void *, u32, u32, u32);

#if defined(SDK_PORT) || defined(NONMATCHING)
BOOL ov80_022364A4(BattleTower *param_1, u16 *param_2, u8 param_3, FrontierPokemon *param_4, u8 param_5, u16 *param_6, u16 *param_7, BattleTowerPartnerData *param_8, u32 param_9);
#else
BOOL ov80_022364A4(BattleTower *param_1, u16 *param_2, u32 param_3, FrontierPokemon *param_4, u8 param_5, u16 *param_6, u16 *param_7, BattleTowerPartnerData *param_8, u32 param_9);
#endif

u32 ov80_02236B04(u8);

u32 ov80_02236450(BattleTower *param_1, FrontierOpponent *param_2, u32 param_3, u32 param_4, u16 *param_5, u16 *param_6, BattleTowerPartnerData *param_7, u32 param_8);

u32 ov80_02236450(BattleTower *param_1, FrontierOpponent *param_2, u32 param_3, u32 param_4, u16 *param_5, u16 *param_6, BattleTowerPartnerData *param_7, u32 param_8) {
    BOOL bVar1;
    u32 uVar2;
    u16 *ptr;

    uVar2 = ov80_02236B04(param_1->challengeMode);
    ptr = ov80_02229F04(param_2, param_3, param_8, uVar2);
    bVar1 = ov80_022364A4(param_1, ptr, param_3, param_2->pokemon, (u8)param_4, param_5, param_6, param_7, param_8);
    Heap_Free(ptr);
    return (u32)bVar1;
}

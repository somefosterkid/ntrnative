#include "global.h"

#include "pokeathlon/pokeathlon_save.h"

void ov96_021EDF84(u32 *param_1, Pokeathlon_UnkSubStruct_B00 *param_2);

void ov96_021EDF84(u32 *param_1, Pokeathlon_UnkSubStruct_B00 *param_2) {
    s32 iVar1;
    s32 iVar2;
#if !defined(SDK_PORT) && !defined(NONMATCHING)
    u32 *puVar5;
#endif
    u32 *puVar3;
    iVar1 = (iVar2 = 0);
    do {
        iVar2 = iVar2 + (s32)param_2->unk44[iVar1];
        iVar1 = iVar1 + 1;
    } while (iVar1 < 10);
    *param_1 = param_2->unk4;
    param_1[1] = param_2->unk8;
    param_1[2] = param_2->unkC;
    param_1[3] = iVar2;
    param_1[4] = param_2->unk6C;
    param_1[5] = param_2->unk10;
    param_1[6] = param_2->unk14;
    param_1[7] = param_2->unk18;
    param_1[8] = param_2->unk1C;
    param_1[9] = param_2->unk20;
    param_1[10] = param_2->unk24;
    param_1[0xb] = param_2->unk28;
    param_1[0xc] = param_2->unk2C;
    param_1[0xd] = param_2->unk30;
    param_1[0xe] = param_2->unk38;
    param_1[0xf] = param_2->unk3C;
    param_1[0x10] = param_2->unk40;
    iVar1 = 0;
    puVar3 = param_1;
#if defined(SDK_PORT) || defined(NONMATCHING)
    do {
        puVar3[0x11] = param_2->unk44[iVar1];
        iVar1 = iVar1 + 1;
        puVar3 = puVar3 + 1;
#else
    puVar5 = (u32 *)param_2;
    do {
        iVar1 = iVar1 + 1;
        puVar3[0x11] = puVar5[0x11];
        puVar5 = puVar5 + 1;
        puVar3 = puVar3 + 1;
#endif
    } while (iVar1 < 10);
    param_1[0x1b] = param_2->unk34;
    param_1[0x1c] = param_2->unk70;
    return;
}

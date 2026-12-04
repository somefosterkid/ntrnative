#include "global.h"

#include "pokeathlon/pokeathlon.h"

void ov96_021E9858(int arg0, int arg1, void *arg2, void *arg3);

void ov96_021E98D0(int param_1, int param_2, void *param_3, void *param_4);
void ov96_021E98F4(int param_1, int param_2, void *param_3, void *param_4);

void ov96_021E9858(int arg0, int arg1, void *arg2, void *data) {
    PokeathlonCourse_SetStateTransitionType(data, 0xAU);
    PokeathlonCourse_SetStateField07(data, 0x12U);
}

void ov96_021E9870(int arg0, int arg1, void *arg2, void *arg3);

void ov96_021E9870(int arg0, int arg1, void *arg2, void *data) {
    void *v0;
    u32 v1;
    u8 *v3;
    u8 v2;

    v0 = arg2;
    v3 = PokeathlonCourse_GetDataCopyArea(data);
    if (ov96_021E5F24(data) == 0) {
        v1 = PokeathlonCourse_GetUnkConstant4(data);
        memcpy(ov96_021E8A20(v3 + 0x28) + (arg0 * v1), v0, v1);
        PokeathlonCourse_IncrementField1EF(data);
        v2 = PokeathlonCourse_GetParticipantCount(data);
        if (v2 == PokeathlonCourse_GetField1EF(data)) {
            PokeathlonCourse_ResetField1EF(data);
            PokeathlonCourse_SetStateField07(data, 0x15U);
        }
    }
}

void ov96_021E98D0(int param_1, int param_2, void *param_3, void *param_4) {
    u8 *puVar1;

    puVar1 = PokeathlonCourse_GetDataCopyArea(param_4);
    memcpy(puVar1 + 0xf0, param_3, param_2);
    PokeathlonCourse_SetStateField07(param_4, 0x16);
    return;
}

void ov96_021E98F4(int param_1, int param_2, void *param_3, void *param_4) {
    PokeathlonFieldWords *src = param_3;
    u8 uVar1;
    u8 uVar2;
    BOOL BVar3;
    PokeathlonFieldData *pPVar4;
    u32 uVar7;

    PokeathlonCourse_GetDataCopyArea(param_4);
    BVar3 = ov96_021E5F24(param_4);
    if (BVar3 == 0) {
        pPVar4 = PokeathlonCourse_GetFieldData_AtIndex(param_4, param_1 & 0xff);
        uVar7 = 0;
        do {
            pPVar4->words[uVar7].w[0] = pPVar4->words[uVar7].w[0] + src[uVar7].w[0];
            pPVar4->words[uVar7].w[1] = pPVar4->words[uVar7].w[1] + src[uVar7].w[1];
            pPVar4->words[uVar7].w[2] = pPVar4->words[uVar7].w[2] + src[uVar7].w[2];
            pPVar4->words[uVar7].w[3] = pPVar4->words[uVar7].w[3] + src[uVar7].w[3];
            pPVar4->words[uVar7].w[4] = pPVar4->words[uVar7].w[4] + src[uVar7].w[4];
            pPVar4->words[uVar7].w[5] = pPVar4->words[uVar7].w[5] + src[uVar7].w[5];
            pPVar4->words[uVar7].w[6] = pPVar4->words[uVar7].w[6] + src[uVar7].w[6];
            pPVar4->words[uVar7].w[7] = pPVar4->words[uVar7].w[7] + src[uVar7].w[7];
            uVar7 = uVar7 + 1 & 0xff;
        } while (uVar7 < 3);
        PokeathlonCourse_IncrementField1EF(param_4);
        uVar1 = PokeathlonCourse_GetParticipantCount(param_4);
        uVar2 = PokeathlonCourse_GetField1EF(param_4);
        if (uVar1 == uVar2) {
            PokeathlonCourse_ResetField1EF(param_4);
            PokeathlonCourse_SetStateField07(param_4, 0x1e);
        }
    }
    return;
}

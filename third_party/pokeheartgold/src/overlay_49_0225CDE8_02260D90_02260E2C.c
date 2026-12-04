#include "global.h"
#include "overlay_45_wifi_plaza_api.h"

#include "error_handling.h"
#include "system.h"
#include "unk_02005D10.h"
#include "list_menu_items.h"
#include "overlay_45_unk_struct_ov66_0222e294.h"
#include "pm_string.h"
#include "overlay_49_unk_struct_ov70_0226da18.h"
#include "overlay_49_plaza_api.h"
#include "overlay_49_getters.h"
#include "overlay_49_unk_struct_ov70_02265104.h"

struct UnkStruct_ov70_02261E10_t;
typedef struct UnkStruct_ov70_02261E10_t UnkStruct_ov70_02261E10;

void ov49_022611D4(UnkStruct_ov70_02265104 *param0, UnkStruct_ov70_02260AD4 *param1);
BOOL ov49_022611F4(const UnkStruct_ov70_02265104 *param0, const UnkStruct_ov70_02261E10 *param1);
BOOL ov49_02261234(UnkStruct_ov70_02265104 *param0, UnkStruct_ov70_02261E10 *param1, UnkStruct_ov70_02260AD4 *param2);
BOOL ov49_022613AC(UnkStruct_ov70_02265104 *param0, UnkStruct_ov70_02261E10 *param1);
void ov49_02261434(UnkStruct_ov70_02265104 *param0, UnkStruct_ov70_02261E10 *param1, UnkStruct_ov70_0225DEE8 *param2);
void ov49_02261460(UnkStruct_ov70_02265104 *param0, UnkStruct_ov70_02261E10 *param1, UnkStruct_ov70_0225DEE8 *param2);

extern const UnkStruct_ov70_0226DA18 ov49_02269B38;

s32 ov45_0222AE44(WiFiPlazaSystem *);
void ov49_02259130(UnkStruct_ov70_0225CC54 *param0, BOOL param1);
void ov49_02259154(UnkStruct_ov70_0225CC54 *param0, VecFx32 *param1);
void ov49_02259160(UnkStruct_ov70_0225CC54 *param0, s32 arg1);
void ov49_0225916C(UnkStruct_ov70_0225CC54 *param0, BOOL param1);
void ov49_022591B4(UnkStruct_ov70_0225CC54 *param0, s32 arg1);
UnkStruct_ov70_02261E10 *ov49_02259FF8(UnkStruct_ov70_0225DEE8 *param0);
void ov49_0225A034(UnkStruct_ov70_0225DEE8 *param0, BOOL param1);
void ov49_0225A038(UnkStruct_ov70_0225DEE8 *param0, BOOL param1);
int ov49_0225A040(const UnkStruct_ov70_0225DEE8 *param0);
void ov49_0225A09C(UnkStruct_ov70_0225DEE8 *param0, const String *param1);
BOOL ov49_0225A0AC(const UnkStruct_ov70_0225DEE8 *param0);
BOOL ov49_0225A0EC(const UnkStruct_ov70_0225DEE8 *param0);
void ov49_0225A510(UnkStruct_ov70_0225DEE8 *param0);
void *ov49_0225EF40(void *param0, u32 size);
void *ov49_0225EF84(void *param0);
void ov49_0225EF68(void *param0);
void ov49_0225A044(UnkStruct_ov70_0225DEE8 *arg0);
void ov49_0225CC44(UnkStruct_ov70_02260AD4 *arg0);

s32 ov49_02260E2C(void *arg0, UnkStruct_ov70_0225DEE8 *arg1, s32 arg2);

s32 ov49_02260E2C(void *arg0, UnkStruct_ov70_0225DEE8 *arg1, s32 arg2) {
    VecFx32 sp10;
    UnkStruct_ov70_02260AD4 *spC;
    UnkStruct_ov70_0225CA20 *sp8;
    WiFiPlazaSystem *sp4;
    s32 sp0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    UnkStruct_ov70_02261E10 *temp_r7;
    UnkStruct_ov70_022630A4 *temp_r7_2;
    u32 temp_r0;
    UnkStruct_ov70_02265104 *temp_r4;
    UnkStruct_ov70_02265104 *temp_r4_2;

    sp0 = arg2;
    sp8 = ov49_02259FF0(arg1);
    temp_r7 = ov49_02259FF8(arg1);
    spC = ov49_0225A008(arg1);
    sp4 = ov49_02259FE8(arg1);
    temp_r4 = ov49_0225EF84(arg0);
    temp_r0 = ov49_0225EF88(arg0);
    switch (temp_r0) {
    case 0:
        temp_r4_2 = ov49_0225EF40(arg0, sizeof(UnkStruct_ov70_02265104));
        temp_r4_2->unk_0C = ov49_02258D70(sp8, sp0);
        temp_r0_2 = ov49_0225A040(arg1);
        switch (temp_r0_2) {
        case 33:
            temp_r4_2->unk_06 = 2;
            break;
        case 34:
            temp_r4_2->unk_06 = 1;
            break;
        case 35:
            temp_r4_2->unk_06 = 0;
            break;
        default:
            GF_AssertFail();
            break;
        }
        ov49_0225EF8C(arg0, 1U);
        break;
    case 1:
        if (ov45_0222A374(sp4) == 0) {
            temp_r4->unk_04 = 8U;
            ov49_0225EF8C(arg0, 6U);
        } else if (ov45_0222A330(sp4) == 1) {
            temp_r4->unk_04 = 0xAU;
            ov49_0225EF8C(arg0, 6U);
        } else {
            temp_r0_3 = ov45_0222ADB8(sp4, sp0, temp_r4->unk_06);
            temp_r4->unk_00 = temp_r0_3;
            if (temp_r0_3 != -1) {
                ov49_0225EF8C(arg0, 2U);
                ov49_0225A09C(arg1, ov49_0225A30C(arg1, 0, 0x1F));
                ov49_0225A0BC(arg1);
            } else {
                temp_r4->unk_04 = 9U;
                ov49_0225EF8C(arg0, 6U);
            }
        }
        break;
    case 2:
        if ((2 & gSystem.newKeys) || (gSystem.newKeys & 0x80)) {
            ov45_0222ADC8(sp4, sp0);
            ov49_0225A0CC(arg1);
            temp_r4->unk_0A = 6U;
            temp_r4->unk_04 = 0xFU;
            ov49_0225EF8C(arg0, 0xCU);
        } else {
            if (ov49_022611F4(temp_r4, temp_r7) != 1) {
                break;
            }
            ov49_0225A0CC(arg1);
            ov45_0222AE44(sp4);
            temp_r4->unk_08 = 0;
            ov45_0222A5E8(ov49_02259FE8(arg1), 0xA);
            ov49_0225A044(arg1);
            ov49_0225CC44(spC);
            ov49_02259130(temp_r4->unk_0C, 0);
            ov49_0225916C(temp_r4->unk_0C, 1);
            PlaySE(0x5C1U);
            ov49_0225A510(arg1);
            temp_r4->unk_0A = 3U;
            ov49_0225EF8C(arg0, 0xCU);
        }
        break;
    case 3:
        if (ov49_02261234(temp_r4, temp_r7, spC) == 1) {
            ov49_0225916C(temp_r4->unk_0C, 0);
            ov49_02259160(temp_r4->unk_0C, 2);
            ov49_022591B4(temp_r4->unk_0C, 8);
            ov49_0225EF8C(arg0, 4U);
            temp_r4->unk_08 = 0;
        }
        break;
    case 4:
        ov49_02261434(temp_r4, temp_r7, arg1);
        ov49_022611D4(temp_r4, spC);
        if (ov49_022613AC(temp_r4, temp_r7) == 1) {
            ov49_0225EF8C(arg0, 5U);
            ov49_0225A53C(arg1, 0);
        }
        break;
    case 5:
        ov49_02261434(temp_r4, temp_r7, arg1);
        ov49_022611D4(temp_r4, spC);
        ov49_02259154(temp_r4->unk_0C, &sp10);
        ov49_02261460(temp_r4, temp_r7, arg1);
        if (sp10.x < 0x60000) {
            temp_r4->unk_0B = 0U;
            ov49_0225EF8C(arg0, 0xDU);
        }
        break;
    case 6:
        ov49_02258EAC(sp8, temp_r4->unk_0C, 2, 1);
        ov49_0225EF8C(arg0, 7U);
        break;
    case 7:
        if (ov49_02258E60(temp_r4->unk_0C, 5) != 0) {
            break;
        }
        ov49_0225EF8C(arg0, temp_r4->unk_04);
        break;
    case 8:
        ov49_0225A08C(arg1, ov49_0225A30C(arg1, 0, 0x1E));
        temp_r4->unk_04 = 0xFU;
        ov49_0225EF8C(arg0, 0xBU);
        break;
    case 9:
        ov49_0225A08C(arg1, ov49_0225A30C(arg1, 0, 0x20));
        temp_r4->unk_04 = 0xFU;
        ov49_0225EF8C(arg0, 0xBU);
        break;
    case 10:
        ov49_0225A08C(arg1, ov49_0225A30C(arg1, 0, 0x21));
        temp_r4->unk_04 = 0xFU;
        ov49_0225EF8C(arg0, 0xBU);
        break;
    case 11:
        if (ov49_0225A0AC(arg1) == 1) {
            ov49_0225EF8C(arg0, temp_r4->unk_04);
        }
        break;
    case 12:
        ov49_0225A0EC(arg1);
        ov49_0225EF8C(arg0, (u16)temp_r4->unk_0A);
        break;
    case 13:
        ov49_02261434(temp_r4, temp_r7, arg1);
        ov49_02261460(temp_r4, temp_r7, arg1);
        temp_r4->unk_0B = (u8)(temp_r4->unk_0B + 1);
        if ((u32)temp_r4->unk_0B > 0x78U) {
            ov49_0225A034(arg1, 1);
            ov49_0225A038(arg1, 0);
            ov49_0225A0EC(arg1);
            ov45_0222A5E8(ov49_02259FE8(arg1), 0xB);
            ov49_0225EF8C(arg0, 0xEU);
        }
        break;
    case 14:
        ov49_02261434(temp_r4, temp_r7, arg1);
        ov49_02261460(temp_r4, temp_r7, arg1);
        break;
    case 15:
        temp_r7_2 = ov49_0225A010(arg1);
        ov49_0225A0EC(arg1);
        ov49_02258EEC(sp8, temp_r4->unk_0C, 1);
        ov49_0225EF68(arg0);
        ov49_0225EF98(temp_r7_2, sp0, &ov49_02269B38, 0);
        break;
    }
    return 0;
}

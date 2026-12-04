#include "global.h"
#include "sprite.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "camera.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "pokepic.h"
#include "save.h"
#include "sys_task.h"
#include "unk_0200A090.h"
#include "overlay_45_wifi_plaza_system.h"
#include "overlay_41_sprite_resource_collection.h"
#include "g2d_renderer.h"

s32 ov45_0222B79C(void *, void *);

u8 *ov45_0222A214(u8 *arg0);

const UnkStruct_ov66_02231428 *ov45_0222A22C(const WiFiPlazaSystem *param0);
BOOL ov45_0222A230(WiFiPlazaSystem *param0, u32 param1);
BOOL ov45_0222A25C(WiFiPlazaSystem *param0, u32 param1);
BOOL ov45_0222A288(WiFiPlazaSystem *param0, int param1);
BOOL ov45_0222A2A0(WiFiPlazaSystem *param0, u32 param1);
struct SaveData *ov45_0222A2C8(const WiFiPlazaSystem *param0);

u8 *ov45_0222A214(u8 *arg0) {
    ov45_0222B79C(arg0 + 0x108, arg0 + 0xC);
    return arg0 + 0xC;
}

const UnkStruct_ov66_02231428 *ov45_0222A22C(const WiFiPlazaSystem *param0) {
    return &param0->unk_04.unk_D0;
}

BOOL ov45_0222A230(WiFiPlazaSystem *param0, u32 param1) {
    if (param0->unk_F8.unk_00 & (1 << param1)) {
        param0->unk_F8.unk_00 &= ~(1 << param1);
        return 1;
    }

    return 0;
}

BOOL ov45_0222A25C(WiFiPlazaSystem *param0, u32 param1) {
    if (param0->unk_F8.unk_04 & (1 << param1)) {
        param0->unk_F8.unk_04 &= ~(1 << param1);
        return 1;
    }

    return 0;
}

BOOL ov45_0222A288(WiFiPlazaSystem *param0, int param1) {
    if (param0->unk_F8.unk_08 & (1 << param1)) {
        return 1;
    }

    return 0;
}

BOOL ov45_0222A2A0(WiFiPlazaSystem *param0, u32 param1) {
    if (param0->unk_F8.unk_0C & (1 << param1)) {
        param0->unk_F8.unk_0C &= ~(1 << param1);
        return 1;
    }

    return 0;
}

struct SaveData *ov45_0222A2C8(const WiFiPlazaSystem *param0) {
    return param0->saveData;
}

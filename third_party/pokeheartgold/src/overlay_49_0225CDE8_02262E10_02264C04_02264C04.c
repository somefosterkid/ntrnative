#include "global.h"

#include "overlay_45_unk_struct_ov66_02234548.h"

#include "constants/heap.h"

#include "struct_defs/resdat_narc_structs.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "billboard.h"
#include "billboard_gfx_sequence.h"
#include "easy_chat.h"
#include "filesystem.h"
#include "gf_3d_loader.h"
#include "gf_3d_vramman.h"
#include "list_menu.h"
#include "message_format.h"
#include "msgdata.h"
#include "pm_string.h"
#include "save.h"
#include "sprite.h"
#include "touch_hitbox_controller.h"
#include "touchscreen.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "overlay_49_unk_struct_ov70_0225_dee8_t.h"
#include "overlay_49_unk_struct_ov70_02261_e10_t.h"
#include "overlay_49_unk_struct_ov70_022629_fc.h"
#include "overlay_49_unk_struct_ov70_0225_ec20.h"
#include "overlay_49_unk_struct_ov70_0225_e9_c8.h"
#include "overlay_49_unk_struct_ov70_0225_e4_ec.h"
#include "overlay_45_wifi_plaza_system.h"
#include "overlay_45_unk_struct_ov66_022309a4.h"
#include "overlay_45_unk_struct_ov66_02230a6c.h"
#include "overlay_45_unk_struct_ov66_02231_e94.h"
#include "overlay_90_unk_struct_ov70_0225_ca20_t.h"
#include "overlay_49_unk_struct_ov70_0225f208.h"
#include "overlay_49_unk_struct_ov70_0225f350.h"
#include "overlay_45_unk_struct_ov66_0223177_c_t.h"
#include "overlay_45_unk_struct_ov66_02234798.h"
#include "overlay_49_unk_struct_ov70_0226_c6f8.h"
#include "overlay_49_plaza_api.h"
#include "overlay_49_unk_struct_ov70_02269800.h"

typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;

typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;

typedef struct UnkStruct_ov66_0223177C_t UnkStruct_ov66_0223177C;

typedef struct UnkStruct_0207E060_t UnkStruct_0207E060;

typedef struct UnkStruct_ov66_02231FB0_t UnkStruct_ov66_02231FB0;


typedef struct UnkStruct_ov70_0225C894_t UnkStruct_ov70_0225C894;

typedef struct UnkStruct_ov70_02261E10_t UnkStruct_ov70_02261E10;

typedef struct UnkStruct_ov70_02269204_t UnkStruct_ov70_02269204;

typedef struct UnkStruct_ov70_02260E8C_t UnkStruct_ov70_02260E8C;

typedef struct UnkStruct_ov70_02260BB8_t UnkStruct_ov70_02260BB8;

typedef struct UnkStruct_ov70_022610B8_t UnkStruct_ov70_022610B8;

typedef u16 charcode_t;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

struct UnkStruct_ov66_02231FB0_t {
    u8 unk_00;
    u32 unk_04[3];
    String *unk_10[4];
    u16 unk_20[4];
    u16 unk_28;
    s16 unk_2A;
    struct UnkStruct_ov66_02231FB0_t *unk_2C;
    struct UnkStruct_ov66_02231FB0_t *unk_30;
};



typedef struct {
    fx32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    u32 unk_0C;
} UnkStruct_ov70_0225D220;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    s8 unk_02;
    s8 unk_03;
    s16 unk_04;
    s16 unk_06;
} UnkStruct_ov70_0225D93C;

typedef union {
    struct {
        s16 unk_00;
        s16 unk_02;
    } val1;
    struct {
        UnkStruct_ov70_0225D220 unk_00;
        u32 unk_10;
    } val2;
    struct {
        UnkStruct_ov70_0225D220 unk_00;
        u32 unk_10;
        fx32 unk_14;
    } val3;
    struct {
        s32 unk_00;
        VecFx32 unk_04;
    } val4;
} UnkStruct_ov70_0225CC54_sub1;

struct UnkStruct_ov70_0225CC54_t {
    UnkStruct_ov63_0222BEC0 *unk_00;
    UnkStruct_ov66_02234798 *unk_04;
    u16 unk_08;
    u8 unk_0A;
    u8 unk_0B;
    UnkStruct_ov70_0225CC54_sub1 unk_0C;
    void (*unk_24)(struct UnkStruct_ov70_0225CC54_t *, UnkStruct_ov70_0225CA20 *);
};

struct UnkStruct_ov70_02260E8C_t {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    Field3dObject unk_04;
    u32 unk_7C[4];
    fx32 unk_8C[4];
    VecFx32 unk_9C;
    VecFx32 unk_A8;
};

typedef struct {
    UnkStruct_ov70_022610B8 *unk_00[3];
    UnkStruct_ov70_022610B8 *unk_0C[3];
    BOOL unk_18;
    UnkStruct_ov70_022629FC unk_1C[24];
    UnkStruct_ov70_022629FC unk_13C[24];
    UnkStruct_ov70_022610B8 *unk_25C[24];
    UnkStruct_ov70_022629FC unk_2BC[24];
    u8 unk_3DC;
    u8 unk_3DD;
    u8 unk_3DE;
    u8 unk_3DF;
    u32 unk_3E0;
} UnkStruct_ov70_02261E10_sub1;

struct UnkStruct_ov70_02269204_t {
    WiFiPlazaSystem *unk_00;
    UnkStruct_ov70_0225CA20 *unk_04;
    UnkStruct_ov70_02260AD4 *unk_08;
    UnkStruct_ov70_0225C894 *unk_0C;
    UnkStruct_ov70_02269800 unk_10[20];
    Field3dModel unk_10550[15];
    void *unk_10640[39];
    Field3DModelAnimation unk_106DC[16];
    NNSFndAllocator unk_1081C;
};

struct UnkStruct_0207E060_t {
    u16 unk_00[6];
    u16 unk_0C[6];
    u8 unk_18;
    u8 language;
    u8 unk_1A;
    u8 unk_1B;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
    u8 unk_1F;
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
};

BOOL ov45_0222AB28(const WiFiPlazaSystem *param0, u32 param1);

WiFiPlazaSystem *ov49_02259FE8(const UnkStruct_ov70_0225DEE8 *param0);


extern u32 ov49_02269EC4;

extern u32 ov49_02269EC6;

String *ov49_02264C04(UnkStruct_ov70_0225DEE8 *param0, u32 param1, u32 param2);

String *ov49_02264C04(UnkStruct_ov70_0225DEE8 *param0, u32 param1, u32 param2) {
    WiFiPlazaSystem *uVar1;
    s32 iVar2;
    String *pSVar3;
    u32 uVar4;
    u16 *puVar5;

    uVar1 = ov49_02259FE8(param0);
    iVar2 = ov45_0222AB28(uVar1, param1);
    if (iVar2 == 1) {
        puVar5 = (u16 *)&ov49_02269EC4;
        uVar4 = 0;
        do {
            if (param2 == *puVar5) {
                param2 = (u32) * (u16 *)(&ov49_02269EC6 + uVar4);
                break;
            }
            uVar4 = uVar4 + 1;
            puVar5 = puVar5 + 2;
        } while (uVar4 < 0x163);
    }
    pSVar3 = (String *)ov49_0225A30C(param0, 3, param2);
    return pSVar3;
}

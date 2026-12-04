#include "global.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "options.h"
#include "pm_string.h"
#include "save.h"
#include "sys_task.h"
#include "unk_0200A090.h"
#include "gf_gfx_planes.h"
#include "vram_transfer_manager.h"
#include "unk_0200B150.h"
#include "overlay_48_unk_struct_ov69_0225_d35_c.h"
#include "overlay_48_unk_struct_ov69_0225ddc8.h"
#include "overlay_48_unk_struct_ov69_0225ca7c.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"
#include "overlay_48_unk_struct_ov69_0225ce64.h"
#include "overlay_48_unk_struct_ov69_0225ef54.h"

struct G3DPipelineBuffers;

struct MessageLoader;

struct SpriteList;

struct GF_2DGfxResMan;

struct StringTemplate;

struct UnkStruct_ov66_0222DFF8_t;

struct WiFiHistory;

struct YesNoTouchMenu;

typedef struct WiFiHistory WiFiHistory;

typedef struct {
    const UnkStruct_ov66_02231560 *unk_00;
    SaveData *saveData;
    UnkStruct_ov66_02231428 unk_08;
    WiFiPlazaSystem *unk_0C;
} UnkStruct_ov66_02230F50;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

typedef struct Easy3DObject {
    NNSG3dRenderObj renderObj;
    VecFx32 position;
    VecFx32 scale;
    BOOL visible;
    u16 rotation[ROTATION_AXIS_COUNT];
    u8 padding_76[2];
} Easy3DObject;

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

typedef struct MessageLoader MessageLoader;

typedef struct StringTemplate StringTemplate;

typedef struct YesNoTouchMenu YesNoTouchMenu;

















void ov48_022593F4(UnkStruct_ov69_0225CE64 *param0, const UnkStruct_ov66_02230F50 *param1);

s32 ov48_022594F0(void *, Options *, enum HeapID);
s32 ov48_02259688(void *, enum HeapID);
s32 ov48_02259750(void *, enum HeapID);
extern GraphicsBanks ov48_0225B210;
void ov48_02259464(UnkStruct_ov69_0225D35C *arg0, void *arg1, enum HeapID arg2);
s32 ov48_02259650(void *);
s32 ov48_02259724(void *);
s32 ov48_02259788(void *);
void ov48_022594A8(UnkStruct_ov69_0225D35C *arg0);

struct UnkStruct_ov63_0222BE18_t;
struct UnkStruct_ov63_0222BEC0_t;
struct UnkStruct_ov63_0222D848_t;
struct UnkStruct_ov66_02234798_t;
struct UnkStruct_ov70_0225C894_t;
struct UnkStruct_ov70_0225CA20_t;
struct UnkStruct_ov70_0225CC54_t;
typedef struct UnkStruct_ov70_0225C894_t UnkStruct_ov70_0225C894;
typedef struct UnkStruct_ov70_0225CA20_t UnkStruct_ov70_0225CA20;
typedef struct UnkStruct_ov70_0225CC54_t UnkStruct_ov70_0225CC54;
typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;
typedef struct UnkStruct_ov63_0222BEC0_t UnkStruct_ov63_0222BEC0;
typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;
typedef struct UnkStruct_ov66_02234798_t UnkStruct_ov66_02234798;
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
struct UnkStruct_ov70_0225CA20_t {
    UnkStruct_ov63_0222BE18 *unk_00;
    SpriteList *unk_04;
    UnkStruct_ov70_0225CC54 *unk_08;
    u16 unk_0C;
    u16 unk_0E;
    UnkStruct_ov63_0222D848 *unk_10;
    const UnkStruct_ov70_0225C894 *unk_14;
    UnkStruct_ov70_0225D93C unk_18;
    UnkStruct_ov70_0225CC54 *unk_20;
    UnkStruct_ov70_0225CC54 *unk_24;
};
void ov48_022594D0(UnkStruct_ov70_0225CA20 *param0);
void ov48_022594DC(UnkStruct_ov69_0225D35C *param0);

void ov48_022593F4(UnkStruct_ov69_0225CE64 *param0, const UnkStruct_ov66_02230F50 *param1) {
    int v0;

    param0->unk_04.unk_00_1 = 0;
    param0->unk_04.unk_00_0 = 0;

    if (gGameLanguage == LANGUAGE_JAPANESE) {
        param0->unk_04.unk_00_1 = 1;
    } else {
        param0->unk_04.unk_00_1 = 0;
    }

    if (param0->unk_04.unk_00_1 == 1) {
        for (v0 = 0; v0 < 50; v0++) {
            if (param1->unk_00->unk_00[v0].unk_03_4 == 1) {
                if (param1->unk_00->unk_00[v0].unk_00 != 103) {
                    param0->unk_04.unk_00_0 = 1;
                }
            }
        }
    } else {
        param0->unk_04.unk_00_0 = 1;
    }
}

void ov48_02259464(UnkStruct_ov69_0225D35C *arg0, void *arg1, enum HeapID heapID) {
    arg0->unk_1A8 = NARC_New(NARC_a_1_9_2, heapID);
    GF_CreateVramTransferManager(0x40U, heapID);
    GfGfx_SetBanks(&ov48_0225B210);
    ov48_022594F0(arg0, arg1, heapID);
    ov48_02259688(arg0, heapID);
    ov48_02259750(arg0, heapID);
}

void ov48_022594A8(UnkStruct_ov69_0225D35C *arg0) {
    NARC_Delete(arg0->unk_1A8);
    GF_DestroyVramTransferManager();
    ov48_02259650(arg0);
    ov48_02259724(arg0);
    ov48_02259788(arg0);
}

void ov48_022594D0(UnkStruct_ov70_0225CA20 *param0) {
    SpriteList_RenderAndAnimateSprites(param0->unk_04);
}

void ov48_022594DC(UnkStruct_ov69_0225D35C *param0) {
    DoScheduledBgGpuUpdates(param0->unk_00);
    OamManager_ApplyAndResetBuffers();
    GF_RunVramTransferTasks();
}

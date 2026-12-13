#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "game_opening/ov77_021D54B0.h"
#include "game_opening/ov77_021D6670.h"
#include "game_opening/ov77_021D6C70.h"
#include "game_opening/struct_ov77_021D5564_decl.h"
#include "game_opening/struct_ov77_021D670C_decl.h"
#include "game_opening/struct_ov77_021D6734_decl.h"
#include "game_opening/struct_ov77_021D6CFC_decl.h"
#include "overlay009/camera_configuration.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "easy3d.h"
#include "g3d_pipeline.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "math_util.h"
#include "narc.h"
#include "overlay_manager.h"
#include "particle_system.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "unk_0202419C.h"
#include "vram_transfer.h"

FS_EXTERN_OVERLAY(game_opening);

typedef struct {
    NNSG3dRenderObj unk_00;
    NNSG3dResFileHeader *unk_54;
} UnkStruct_ov77_021D37C0_sub1_sub1;

typedef struct {
    void *unk_00;
    NNSG3dResTex *unk_04;
    Camera *camera;
    UnkStruct_ov77_021D37C0_sub1_sub1 unk_0C[6];
    int unk_21C;
} UnkStruct_ov77_021D37C0_sub1;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkStruct_ov77_021D5308_sub1;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u16 unk_04;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    BgConfig *unk_0C;
    SysTask *unk_10;
    UnkStruct_ov77_021D670C *unk_14;
    u8 *unk_18;
} UnkStruct_ov77_021D2F38;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    int unk_0C;
    BgConfig *unk_10;
    UnkStruct_ov77_021D5564 *unk_14;
    UnkStruct_ov77_021D6734 *unk_18;
    UnkStruct_ov77_021D6CFC *unk_1C;
    UnkStruct_ov77_021D37C0_sub1 unk_20;
    u16 *unk_240;
    u8 unk_244;
    u8 unk_245;
    u8 unk_246;
    u8 unk_247;
    u8 unk_248;
    s16 unk_24A;
    s16 unk_24C;
    s16 unk_24E;
    s16 unk_250;
    s16 unk_252;
    s16 unk_254;
    s16 unk_256;
    s16 unk_258;
    u8 unk_25A;
    u8 unk_25B;
    u8 unk_25C;
    u8 unk_25D;
    fx32 unk_260;
    fx32 unk_264;
} UnkStruct_ov77_021D37C0;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    fx32 unk_04;
    BgConfig *unk_08;
    UnkStruct_ov77_021D5308_sub1 unk_0C;
} UnkStruct_ov77_021D5308;

typedef struct {
    enum HeapID heapID;
    int unk_04;
    BOOL unk_08;
    BgConfig *unk_0C;
    G3DPipelineBuffers *unk_10;
    u32 unk_14;
    UnkStruct_ov77_021D2F38 unk_18;
    UnkStruct_ov77_021D37C0 unk_34;
    UnkStruct_ov77_021D5308 unk_298;
    u8 unk_2A8;
} UnkStruct_ov77_021D2E9C;

void EnqueueApplication(FSOverlayID param0, const ApplicationManagerTemplate *param1);
BOOL ov77_021D2E9C(UnkStruct_ov77_021D2E9C *param0);
BOOL ov77_021D33F0(UnkStruct_ov77_021D2E9C *param0);
BOOL ov77_021D5254(UnkStruct_ov77_021D2E9C *param0);

extern const ApplicationManagerTemplate gTitleScreenAppTemplate;

void ov63_021D8CC0(void)
{
    GX_SetVisibleWnd(GX_WNDMASK_W0);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_OBJ, 1);
    G2_SetWnd0Position(0, 32, 255, 159);
}

int ov63_021D8D10(ApplicationManager *appMan, int *param1);

int ov63_021D8D98(ApplicationManager *appMan, int *param1);

int ov63_021D8E68(ApplicationManager *appMan, int *param1);

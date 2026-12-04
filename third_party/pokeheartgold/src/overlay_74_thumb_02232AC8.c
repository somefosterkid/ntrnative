#include "global.h"

#include "constants/heap.h"

#include "struct_defs/resdat_narc_structs.h"

#include "bg_window.h"
#include "filesystem_files_def.h"
#include "gf_3d_loader.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"
#include "message_format.h"
#include "options.h"
#include "pm_string.h"
#include "save.h"
#include "sprite.h"
#include "touch_hitbox_controller.h"
#include "touchscreen.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "wild_encounter.h"
#include "font.h"
#include "render_window.h"
#include "overlay_74_gbamigrator.h"
#include "yes_no_prompt.h"

typedef struct YesNoButtonAnimData YesNoButtonAnimData;

typedef struct YesNoButtonSprite YesNoButtonSprite;

struct YesNoButtonAnimData {
    const fx32 *frameThresholds;
    u32 frameCount;
    fx32 frameProgress;
};

struct YesNoButtonSprite {
    BgConfig *bgConfig;
    enum GFBgLayer bgLayer;
    void *nscrBuffers[4];
    NNSG2dScreenData *screenData[4];
    YesNoButtonAnimData animData;
    u8 tilemapLeft;
    u8 tilemapTop;
    u8 animFrame;
};

extern u8 ov74_0223C960;

void ov74_02232AC8(GBAMigrator *migrator);

void ov74_02232B18(GBAMigrator *migrator);

void ov74_02232AC8(GBAMigrator *migrator) {
    GfGfxLoader_LoadScrnData(NARC_a_1_1_3, 0x18, migrator->bgConfig, GF_BG_LYR_MAIN_2, 0, 0x600, 1, HEAP_ID_76);
    BgTilemapRectChangePalette(migrator->bgConfig, 2, 0, 0, 0x20, 0x18, (&ov74_0223C960)[migrator->gbaVersion]);
    BgCommitTilemapBufferToVram(migrator->bgConfig, 2);
    return;
}

void ov74_02232B18(GBAMigrator *migrator) {
    LoadFontPal0(GF_PAL_LOCATION_MAIN_BG, GF_PAL_SLOT_14_OFFSET, HEAP_ID_76);
    LoadUserFrameGfx1(migrator->bgConfig, GF_BG_LYR_MAIN_0, 0x3f0, 0xe, 0, HEAP_ID_76);
    LoadUserFrameGfx2(migrator->bgConfig, GF_BG_LYR_MAIN_0, 0x3d2, 0xd, (u8)migrator->messageBoxFrame, HEAP_ID_76);
    memset(&migrator->unk_42C, 0, sizeof(migrator->unk_42C));
    migrator->unk_42C.unk_00 = &migrator->unk_498;
    migrator->unk_42C.unk_08 = 2;
    migrator->unk_42C.unk_0C = 1;
    migrator->unk_42C.unk_10 = 0x1b;
    migrator->unk_42C.unk_14 = 4;
    migrator->unk_42C.bgLayer = 0;
    migrator->unk_42C.unk_28 = 1;
    migrator->unk_42C.unk_20 = 1;
    migrator->unk_42C.unk_2C = 0x1020f;
    migrator->unk_42C.unk_30 = 0xf020f;
    migrator->unk_42C.unk_38 = 0;
    migrator->unk_42C.unk_3C = 0;
    return;
}

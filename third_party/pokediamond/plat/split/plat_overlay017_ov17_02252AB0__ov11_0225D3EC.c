#include "overlay017/ov17_02252AB0.h"

#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "palette.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct UnkStruct_ov17_02252B48_t {
    ManagedSprite *unk_00[5];
    SysTask *unk_14;
} UnkStruct_ov17_02252B48;

static void ov17_02252CB8(SysTask *param0, void *param1);
void ov17_02252AB0(SpriteSystem *param0, SpriteManager *param1, PaletteData *param2, u32 param3, u32 param4, u32 param5, u32 param6);
void ov17_02252B20(SpriteManager *param0, u32 param1, u32 param2, u32 param3, u32 param4);
void ov17_02252BCC(UnkStruct_ov17_02252B48 *param0);
void ov17_02252C9C(UnkStruct_ov17_02252B48 *param0);

extern const SpriteTemplate Unk_ov17_02254D9C;

void ov17_02252AB0(SpriteSystem *param0, SpriteManager *param1, PaletteData *param2, u32 param3, u32 param4, u32 param5, u32 param6)
{
    SpriteSystem_LoadPaletteBuffer(param2, PLTTBUF_SUB_OBJ, param0, param1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 44, FALSE, 1, NNS_G2D_VRAM_TYPE_2DSUB, param4);
    SpriteSystem_LoadCharResObj(param0, param1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 186, TRUE, NNS_G2D_VRAM_TYPE_2DSUB, param3);
    SpriteSystem_LoadCellResObj(param0, param1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 187, TRUE, param5);
    SpriteSystem_LoadAnimResObj(param0, param1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 188, TRUE, param6);
}

void ov17_02252B20(SpriteManager *param0, u32 param1, u32 param2, u32 param3, u32 param4);

UnkStruct_ov17_02252B48 *ov17_02252B48(SpriteSystem *param0, SpriteManager *param1, enum HeapID heapID, u32 param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 param8);

void ov17_02252BCC(UnkStruct_ov17_02252B48 *param0);

void ov17_02252BF0(UnkStruct_ov17_02252B48 *param0, int touchScreenRectLeft1, int touchScreenRectTop1, int touchScreenRectRight1, int touchScreenRectTop2, int touchScreenRectLeft2, int touchScreenRectBottom1, int touchScreenRectRight2, int touchScreenRectBottom2, fx32 param9);

void ov17_02252C78(UnkStruct_ov17_02252B48 *param0, int touchScreenRectLeft, int touchScreenRectRight, int touchScreenRectTop, int touchScreenRectBottom, fx32 param5);

void ov17_02252C9C(UnkStruct_ov17_02252B48 *param0);

void ov17_02252CB8(SysTask *param0, void *param1);

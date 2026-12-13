/* D/P layout of the game_opening (ov63) app state: Platinum's ov77_021D25B0.c types with D/P's members (Diamond ov63_021D8D10
 * allocates 0x2AC; the scene state unk_34 is 0x258, the end scene unk_28C 0x1C; see ov63_021D9498/95A8/96A0/9810, ov63_021DA158/DA30C). */
#ifndef DP_NOTWIN_OV63_GAME_OPENING_DP_H
#define DP_NOTWIN_OV63_GAME_OPENING_DP_H

#include <nitro.h>
#include <nnsys.h>

#include "game_opening/struct_ov77_021D670C_decl.h"
#include "game_opening/struct_ov77_021D6734_decl.h"
#include "applications/scratch_off_cards/sprite_manager.h"

#include "bg_window.h"
#include "camera.h"
#include "g3d_pipeline.h"
#include "heap.h"
#include "sys_task.h"

struct UnkStruct63_021DB450;

/* D/P sprite manager of the opening (unk_34.unk_10, 0x1B0 per ov63_021DA6E0): Platinum's scratch-off sprite manager plus 9 sprites
 * (ov63_021DA6E8 init, ov63_021DAA5C/DABCC create, ov63_021DAC24/DAC38/DACC0/DAD18 use) */
typedef struct {
    ScratchOffCardsAppSpriteManager unk_00;
    Sprite *unk_18C[9];
} UnkStruct_ov63_021DA6E8;

typedef struct {
    NNSG3dRenderObj unk_00;
    NNSG3dResFileHeader *unk_54;
} UnkStruct_ov77_021D37C0_sub1_sub1;

typedef struct {
    void *unk_00;
    NNSG3dResTex *unk_04;
    Camera *camera;
    UnkStruct_ov77_021D37C0_sub1_sub1 unk_0C[6];
} UnkStruct_ov77_021D37C0_sub1;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    int unk_08;
    BgConfig *unk_0C;
    ScratchOffCardsAppSpriteManager *unk_10;
    UnkStruct_ov77_021D6734 *unk_14;
    struct UnkStruct63_021DB450 *unk_18;
    void *unk_1C[4];
    NNSG2dPaletteData *unk_2C[4];
    UnkStruct_ov77_021D37C0_sub1 unk_3C;
} UnkStruct_ov77_021D37C0;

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
    fx32 unk_04;
    fx32 unk_08;
    BgConfig *unk_0C;
    void *unk_10;
    NNSG2dPaletteData *unk_14;
    UnkStruct_ov77_021D5308_sub1 unk_18;
} UnkStruct_ov77_021D5308;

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
    enum HeapID heapID;
    int unk_04;
    BOOL unk_08;
    BgConfig *unk_0C;
    G3DPipelineBuffers *unk_10;
    u32 unk_14;
    UnkStruct_ov77_021D2F38 unk_18;
    UnkStruct_ov77_021D37C0 unk_34;
    UnkStruct_ov77_021D5308 unk_28C;
    u8 unk_2A8;
} UnkStruct_ov77_021D2E9C;

#endif /* DP_NOTWIN_OV63_GAME_OPENING_DP_H */

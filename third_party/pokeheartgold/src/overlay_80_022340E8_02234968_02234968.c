#include "global.h"
#include "frontier_graphics.h"
#include "overlay_80_battle_arcade.h"
#include "constants/heap.h"
#include "filesystem_files_def.h"
#include "gf_gfx_planes.h"
#include "save.h"
#include "pokemon_types_def.h"
#include "overlay_45_unk_struct_ov66_02234798.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "bg_window.h"
#include "overlay_12_field_battle_dto.h"
#include "save_frontier.h"

struct BattleArcadeSave;

struct BattleFrontier;

struct BgConfig;

struct FieldBattleDTO;

struct FrontierParticleSystem;

struct G3DPipelineBuffers;

struct ManagedSprite;

struct PaletteData;

struct Party;

struct SaveData;

struct SpriteManager;

struct SpriteSystem;

struct SysTask;

struct SysTaskQueue;

struct UnkStruct_ov63_0222AE60_t;

struct UnkStruct_ov63_0222BB38_t;

struct UnkStruct_ov63_0222BCE8_t;

struct UnkStruct_ov63_0222BE18_t;

struct UnkStruct_ov63_0222BEC0_t;

struct UnkStruct_ov63_0222D1C0_t;

struct UnkStruct_ov42_022299C0;

struct UnkStruct_ov63_0222D848_t;

typedef struct BattleFrontier BattleFrontier;

typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;

typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;

typedef struct UnkStruct_ov63_0222AE60_t UnkStruct_ov63_0222AE60;

typedef struct UnkStruct_ov63_0222BB38_t UnkStruct_ov63_0222BB38;

typedef struct {
    const UnkStruct_ov63_0222BEC0 *unk_00;
    UnkStruct_ov63_0222BB38 *unk_04;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    u16 unk_10;
    u8 unk_12;
    u8 unk_13;
} UnkStruct_ov63_0222CE44;

typedef struct {
    UnkStruct_ov63_0222AE60 *unk_00;
    UnkStruct_ov63_0222CE44 *unk_04;
    u16 unk_08;
    u8 unk_0A;
    u8 unk_0B;
} UnkStruct_ov63_0222CD2C;

typedef struct {
    s16 unk_00;
    s16 unk_02;
} UnkStruct_ov63_0222D160;

typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;


typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;

typedef struct FrontierParticleSystem FrontierParticleSystem;

NARC *NARC_New(enum NarcId narcID, enum HeapID heapID);

void NARC_Delete(NARC *narc);

void ScheduleBgTilemapBufferTransfer(BgConfig *bgConfig, u8 bgLayer);

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

void Heap_Free(void *ptr);

u32 GfGfxLoader_LoadCharDataFromOpenNarc(NARC *narc, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 offset, u32 size, BOOL compressed, u32 heapID);

void GfGfxLoader_LoadScrnDataFromOpenNarc(NARC *narc, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 offset, u32 size, BOOL compressed, enum HeapID heapID);

void *GfGfxLoader_GetPlttDataFromOpenNarc(NARC *narc, u32 narcMemberIdx, NNSG2dPaletteData **outPaletteData, enum HeapID heapID);

void GfGfx_EngineATogglePlanes(u8 layerMask, u8 enable);

extern const struct {
    u16 tiles;
    u16 tilemap;
    u16 palette;
} ov80_0223BF5A[32];

void ov80_02234968(BattleArcade *arcade, FrontierGraphics *graphics);

void ov80_02234968(BattleArcade *arcade, FrontierGraphics *graphics) {
    if (arcade->activeEffect != 32) {
        NARC *narc = NARC_New((enum NarcId)183, HEAP_ID_101);

        GfGfxLoader_LoadCharDataFromOpenNarc(narc, ov80_0223BF5A[arcade->activeEffect].tiles, graphics->bgConfig, GF_BG_LYR_MAIN_2, 0, 0, 1, HEAP_ID_101);
        GfGfxLoader_LoadScrnDataFromOpenNarc(narc, ov80_0223BF5A[arcade->activeEffect].tilemap, graphics->bgConfig, GF_BG_LYR_MAIN_2, 0, 0, 1, HEAP_ID_101);

        NNSG2dPaletteData *plttData;
        void *pltt = GfGfxLoader_GetPlttDataFromOpenNarc(narc, ov80_0223BF5A[arcade->activeEffect].palette, &plttData, HEAP_ID_101);
        DC_FlushRange(plttData->pRawData, plttData->szByte);

        GX_BeginLoadBGExtPltt();
        GX_LoadBGExtPltt(plttData->pRawData, 0x4000, 0x2000);
        GX_EndLoadBGExtPltt();

        Heap_Free(pltt);

        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);
        ScheduleBgTilemapBufferTransfer(graphics->bgConfig, GF_BG_LYR_MAIN_2);
        NARC_Delete(narc);
    } else {
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 0);
    }
}

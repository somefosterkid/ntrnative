#include "global.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "filesystem.h"
#include "sys_task.h"
#include "unk_0200B150.h"
#include "overlay_41_unk_struct_ov22_02255cb8.h"

s32 ov41_02246B68(void *, void *);

s32 ov41_02246BEC(void *, void *);

s32 ov41_02246D54(void *, s32, s32, s32);

void ov41_022463B0(void *arg0, void *arg1);

struct PokemonSpriteManager;
struct Resource;
struct ResourceCollection;
struct SoftwareSpriteChars;
struct SoftwareSpriteManager;
struct SoftwareSpritePalette;
struct SpriteList;
struct SpriteResourceCollection;
void ov41_02246DA8(UnkStruct_ov22_02255CB8 *param0);
typedef struct Resource Resource;
typedef struct ResourceCollection ResourceCollection;
Resource *GF2dGfxRawResMan_AllocObj(ResourceCollection *collection, void *data, int id);
typedef struct SoftwareSpriteChars SoftwareSpriteChars;
typedef struct SoftwareSpritePalette SoftwareSpritePalette;
typedef struct SoftwareSpriteManager SoftwareSpriteManager;
typedef struct PokemonSpriteManager PokemonSpriteManager;
typedef struct SpriteList SpriteList;
typedef struct Sprite {
    VecFx32 position;
    VecFx32 affineTranslation;
    VecFx32 affineScale;
    u16 affineZRotation;
    u8 affineOverwriteMode;
    u8 flip;
    u8 overwriteFlags;
    u8 explicitPalette;
    u8 explicitPaletteOffset;
    BOOL explicitMosaic;
    GXOamMode explicitOamMode;
    u8 draw;
    u8 animate;
    fx32 animSpeed;
    SpriteList *list;

    u32 animData[29];
    NNSG2dImageProxy imageProxy;
    NNSG2dImagePaletteProxy paletteProxy;
    u32 type;
    u16 activeAnimID;
    u8 explicitPriority;
    u16 priority;
    enum NNS_G2D_VRAM_TYPE vramType;
    struct Sprite *prev;
    struct Sprite *next;
} Sprite;
struct SpriteList {
    Sprite *sprites;
    int capacity;
    Sprite **freeSprites;
    int freeSpriteHead;
    Sprite sentinelData;
    NNSG2dRendererInstance *renderer;
    void *rawAnimData;
    NNSG2dCellAnimBankData *defaultAnimBank;
    BOOL active;
};
typedef struct SpriteResourceCollection SpriteResourceCollection;
typedef struct G2dRenderer {
    NNSG2dRendererInstance renderer;
    NNSG2dRenderSurface mainScreen;
    NNSG2dRenderSurface subScreen;
} G2dRenderer;
typedef struct {
    SoftwareSpriteManager *unk_00;
    SoftwareSpriteChars **unk_04;
    int unk_08;
    int unk_0C;
    SoftwareSpritePalette **unk_10;
    int unk_14;
    int unk_18;
    BOOL unk_1C;
    PokemonSpriteManager *unk_20;
    NNSGfdTexKey unk_24;
    NNSGfdPlttKey unk_28;
    BOOL unk_2C;
    u8 *unk_30;
    ResourceCollection *unk_34;
    NNSG2dCharacterData **unk_38;
    int unk_3C;
    BgConfig *unk_40;
    SpriteList *unk_44;
    SpriteResourceCollection *unk_48[4];
    G2dRenderer unk_58;
    NARC *unk_5C;
    struct { u32 accessoryCounts[100]; u32 backdropCounts[18]; } unk_184;
    struct { struct UnkStruct_ov22_02259560_t *unk_00; int unk_04; } unk_35C;
    struct UnkStruct_ov22_02254DE0 *unk_364;
    struct { struct { int unk_00; struct UnkStruct_ov22_0225899C *unk_04; struct UnkStruct_ov22_02259484 *unk_08; struct { struct UnkStruct_ov22_02259560_t *unk_00; int unk_04; int unk_08; } unk_0C[4]; int unk_3C; int unk_40; } unk_00; struct { struct SoftwareSpriteManager *unk_00; struct SoftwareSpriteChars **unk_04; struct SoftwareSpritePalette **unk_08; u8 *unk_0C; struct BgConfig *unk_10; struct UnkStruct_ov22_02254DE0 *unk_14; struct { struct BgConfig *unk_00; u32 narcID; int unk_08; int unk_0C; int unk_10; int unk_14; int unk_18; int unk_1C; int unk_20; int unk_24; int unk_28; } unk_18; struct UnkStruct_ov22_02254DE0 *unk_44; } unk_44; } unk_368;
    struct { struct { struct UnkStruct_ov22_02259484 *unk_00; struct { void *unk_00; int unk_04; struct UnkStruct_ov22_02259560_t *unk_08; struct UnkStruct_ov22_02259560_t *unk_0C; } unk_04; struct { void *unk_00; int unk_04; struct UnkStruct_ov22_02259560_t *unk_08; struct UnkStruct_ov22_02259560_t *unk_0C; } unk_14; int unk_24; int unk_28; } unk_00; struct { struct SoftwareSpriteManager *unk_00; struct SoftwareSpriteChars **unk_04; struct SoftwareSpritePalette **unk_08; u8 *unk_0C; struct PokepicManager *unk_10; struct BgConfig *unk_14; struct UnkStruct_ov22_02254DE0 *unk_18; struct { struct BgConfig *unk_00; u32 narcID; int unk_08; int unk_0C; int unk_10; int unk_14; int unk_18; int unk_1C; int unk_20; int unk_24; int unk_28; } unk_1C; int unk_48; struct { struct Pokepic *unk_00; union { struct { u8 top; u8 bottom; u8 left; u8 right; } rect; struct { u8 sentinel; u8 x; u8 y; u8 r; } circle; } unk_04; struct { u8 unk_00; u8 unk_01; u8 unk_02; u8 unk_03; } unk_08; struct Pokemon *unk_0C; } unk_4C; } unk_2C; } unk_3F4;
    u8 pad_47C[28];
    struct { void *unk_00; void *unk_04; void *unk_08; void *unk_0C; void *unk_10; s16 unk_14; s16 unk_16; u8 unk_18; u8 padding[3]; } unk_498;
    u8 pad_4B4[180];
    struct { struct { struct BgConfig *unk_00; u32 narcID; int unk_08; int unk_0C; int unk_10; int unk_14; int unk_18; int unk_1C; int unk_20; int unk_24; int unk_28; } unk_00; struct Window *unk_2C; struct SpriteList *unk_30; struct SpriteResourceCollection **unk_34; struct { struct SpriteResource *unk_00[4]; struct Sprite *unk_10[20]; int unk_60; int unk_64; } unk_38; struct { struct SpriteResource *unk_00[4]; struct Sprite *unk_10[2]; struct Window *unk_18; int unk_1C; int unk_20; struct SysTask *unk_24; struct SysTask *unk_28; void *unk_2C; struct { BOOL unk_00; struct Sprite *unk_04[2]; struct { fx32 x; fx32 y; fx32 z; } unk_0C[2]; struct { fx32 unk_00; fx32 unk_04; fx32 unk_08; int unk_0C; int unk_10; } unk_24; struct { fx32 unk_00; fx32 unk_04; fx32 unk_08; int unk_0C; int unk_10; } unk_38; struct { fx32 unk_00; fx32 unk_04; fx32 unk_08; int unk_0C; int unk_10; } unk_4C; } unk_30; BOOL unk_90; } unk_A0; struct Window *unk_134; int unk_138; int unk_13C; u32 unk_140; struct String *unk_144; } unk_568;
    s32 unk_6B0;
    u8 pad_6B4[4];
    struct YesNoPrompt *unk_6B8;
    struct Window *unk_6BC;
    s32 unk_6C0;
    u8 pad_6C4[24];
    s32 unk_6DC;
    u8 pad_6E0[8];
    struct MessageFormat *unk_6E8;
    u32 unk_6EC;
} UnkStruct_ov22_0225A0E4;
void PokepicManager_HandleLoadImgAndOrPltt(PokemonSpriteManager *monSpriteMan);
void ov41_022463D4(UnkStruct_ov22_02255CB8 *param0);
NNSG2dCharacterData *ov41_022463DC(UnkStruct_ov22_0225A0E4 *param0, void *param1, int param2);
void ov41_022463FC(void);
void ov41_0224642C(void);
void ov41_02246494(UnkStruct_ov22_0225A0E4 *param0);

void ov41_022463B0(void *arg0, void *arg1) {
    ov41_02246D54(arg1, 0x76, 0x13, 0xE);
    ov41_02246B68(arg0, arg1);
    ov41_02246BEC(arg0, arg1);
}

void ov41_022463D4(UnkStruct_ov22_02255CB8 *param0) {
    ov41_02246DA8(param0);
}

NNSG2dCharacterData *ov41_022463DC(UnkStruct_ov22_0225A0E4 *param0, void *param1, int param2) {
    GF2dGfxRawResMan_AllocObj(param0->unk_34, param1, param2);
    NNS_G2dGetUnpackedCharacterData(param1, &param0->unk_38[param2]);

    return param0->unk_38[param2];
}

void ov41_022463FC(void) {
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    G2_SetBG0Priority(1);
    G2_SetBG1Priority(0);
}

void ov41_0224642C(void) {
    GX_SetVisibleWnd(GX_WNDMASK_W0);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 0);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_OBJ, 0);
    G2_SetWnd0Position(8 + 2, 16 + 2, (136 + 2) + (112 - (2 * 2)), (16 + 2) + (129 - (2 * 2)));
    G2_SetBG0Priority(0);
    G2_SetBG1Priority(1);
}

void ov41_02246494(UnkStruct_ov22_0225A0E4 *param0) {
    DoScheduledBgGpuUpdates(param0->unk_40);
    PokepicManager_HandleLoadImgAndOrPltt(param0->unk_20);
    OamManager_ApplyAndResetBuffers();
}

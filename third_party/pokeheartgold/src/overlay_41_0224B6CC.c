#include "global.h"
#include "overlay_41_unk_struct_ov22_02259560.h"
#include "overlay_41_unk_struct_ov22_02255cb8.h"
#include "overlay_41_sprite_resource_collection.h"
#include "g2d_renderer.h"
#include "overlay_41_unk_struct_ov22_02257964.h"
#include "overlay_41_unk_struct_ov22_0225b1bc.h"
#include "gf_3d_loader.h"
#include "filesystem_files_def.h"
#include "touchscreen.h"
#include "constants/heap.h"
#include "overlay_41_unk_struct_ov22_022597BC.h"

struct BgConfig;

struct NARC;

struct PhotoAccessory;

struct PhotoPokemon;

struct Pokemon;

struct Pokepic;

struct PokepicManager;

struct PokepicDrawParam;

struct GF_2DGfxRawResMan;

struct SoftwareSprite;

struct SoftwareSpriteChars;

struct SoftwareSpriteCharsTemplate;

struct SoftwareSpriteManager;

struct SoftwareSpritePalette;

struct SoftwareSpritePaletteTemplate;

struct SpriteList;

struct SpriteResourceCollection;


typedef struct PhotoAccessory PhotoAccessory;

typedef struct PhotoPokemon PhotoPokemon;


typedef struct BgConfig BgConfig;


typedef struct SoftwareSpriteChars SoftwareSpriteChars;

typedef struct SoftwareSpritePalette SoftwareSpritePalette;

typedef struct SoftwareSprite SoftwareSprite;

typedef struct SoftwareSpriteManager SoftwareSpriteManager;

typedef struct SoftwareSpriteManagerTemplate {
    int numSprites;
    int numChars;
    int numPalettes;
    enum HeapID heapID;
} SoftwareSpriteManagerTemplate;

typedef struct SoftwareSpriteCharsTemplate SoftwareSpriteCharsTemplate;

typedef struct SoftwareSpritePaletteTemplate SoftwareSpritePaletteTemplate;





typedef struct SpriteAnimFrame {
    s8 spriteFrame;
    u8 frameDelay;
    s8 xOffset;
    s8 yOffset;
} SpriteAnimFrame;

typedef struct Pokepic Pokepic;

typedef struct PokepicDrawParam PokepicDrawParam;

typedef void(PokemonSpriteCallback)(Pokepic *, PokepicDrawParam *);

struct PokepicDrawParam {
    s16 xCenter;
    s16 yCenter;
    int zCenter;
    s16 xOffset;
    s16 yOffset;
    int zOffset;
    s16 affineWidth;
    s16 affineHeight;
    u16 rotX;
    u16 rotY;
    u16 rotZ;
    u16 unk_1A;
    s16 xPivot;
    s16 yPivot;
    u8 xOffset2;
    u8 yOffset2;
    u8 width;
    u8 height;
    u8 fadeCur;
    u8 fadeEnd;
    u8 fadeDelayCounter;
    u8 fadeDelayLength;
    u32 fadeTargetColor;
    u32 diffuseR : 5;
    u32 diffuseG : 5;
    u32 diffuseB : 5;
    u32 ambientR : 5;
    u32 ambientG : 5;
    u32 ambientB : 5;
    u32 filler_2C_30 : 2;
    u32 hasVanished : 1;
    u32 visible : 1;
    u32 alpha : 5;
    u32 unk_30_07 : 1;
    u32 unk_30_08 : 1;
    u32 hflip : 1;
    u32 vflip : 1;
    u32 dontDraw : 1;
    u32 fadeActive : 1;
    u32 mosaic : 4;
    u32 filler_30_11 : 15;
};

typedef struct PokepicShadow {
    u16 plttSlot : 2;
    u16 shouldFollowX : 1;
    u16 shouldFollowY : 1;
    u16 isAffine : 1;
    u16 size : 2;
    u16 padding_00 : 9;
    s8 height;
    u8 padding_03;
    s16 x;
    s16 y;
    s16 xOffset;
    s16 yOffset;
} PokepicShadow;

struct Pokepic {
    u32 active : 1;
    u32 polygonId : 6;
    u32 needReloadChar : 1;
    u32 needReloadPltt : 1;
    u32 filler_00_09 : 23;
    PokepicTemplate template;
    PokepicTemplate templateBak;
    PokepicDrawParam drawParam;
    u8 animActive;
    u8 whichAnim;
    u8 animStepDelay;
    u8 whichAnimStep;
    u8 animLoopTimers[10];
    u8 filler_66[2];
    PokemonSpriteCallback *callback;
    PokepicShadow shadow;
    PokepicShadow shadowBak;
    SpriteAnimFrame animScript[10];
};

typedef struct PokemonSpriteManager PokepicManager;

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


void ov41_02246250(UnkStruct_ov22_0225A0E4_Head *param0, UnkStruct_ov22_02255CB8 *param1);

void ov41_022463D4(UnkStruct_ov22_02255CB8 *param0);

void ov41_02246518(UnkStruct_ov22_0225A0E4_Head *param0, const SoftwareSpriteManagerTemplate *param1, enum HeapID heapID);












typedef struct {
    const PhotoPokemon *photoMon;
    const PhotoAccessory *unk_04[20];
    int unk_54;
    BgConfig *unk_58;
    int unk_5C;
    int unk_60;
    int unk_64;
    enum HeapID heapID;
} UnkStruct_ov22_0225B4E4;

void ov41_0224B938(UnkStruct_ov22_0225A0E4_Head *param0, UnkStruct_ov22_02255CB8 *param1, const UnkStruct_ov22_0225B4E4 *param2, enum HeapID heapID);

void ov41_0224B6CC(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1);

void ov41_022465D8(UnkStruct_ov22_0225A0E4_Head *param0, int param1, int param2, u16 param3, const VecFx32 *param4);
void ov41_0224B720(UnkStruct_ov22_0225B1BC *param0);

void ov41_0224B6CC(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1) {
    UnkStruct_ov22_02255CB8 v0;
    SoftwareSpriteManagerTemplate v1;

    param0->unk_00.unk_5C = NARC_New(NARC_a_0_2_6, param1->heapID);

    v1.numSprites = (700 + 18);
    v1.numChars = (100 + 18);
    v1.numPalettes = (1 + 18);
    v1.heapID = param1->heapID;

    ov41_02246518(&param0->unk_00, &v1, param1->heapID);
    ov41_0224B938(&param0->unk_00, &v0, param1, param1->heapID);
    ov41_02246250(&param0->unk_00, &v0);
    ov41_022463D4(&v0);
}

void ov41_0224B720(UnkStruct_ov22_0225B1BC *param0) {
    ov41_022465D8(&param0->unk_00, param0->unk_23C + param0->unk_244, param0->unk_240 + param0->unk_248, param0->unk_24C, &param0->unk_250);
}

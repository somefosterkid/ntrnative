/* D/P end credits (overlay 84): the app state of the ending movie; Platinum's EndCreditsApp is the same app but a different layout */
#ifndef DP_NOTWIN_OV84_END_CREDITS_H
#define DP_NOTWIN_OV84_END_CREDITS_H

#include "bg_window.h"
#include "camera.h"
#include "sprite.h"
#include "sprite_util.h"
#include "sys_task_manager.h"
#include "nnsys/g3d.h"
#include "nnsys/fnd.h"

#include "ov84_021D82B8.h"
#include "ov84_021D821C.h"

/* the first model of a model set, as the asm reads it (no dict range / NULL checks) */
#define DP_G3D_FIRST_MDL(set) ((NNSG3dResMdl *)((u8 *)(set) + ((NNSG3dResDictMdlSetData *)((NNSG3dResDictEntryHeader *)((u8 *)&(set)->dict + (set)->dict.ofsEntry))->data)->offset))

/* the 3D background model of the bike scenes (app + 0x38) */
typedef struct DpEndCreditsModel {
    void *resource;
    void *animResource;
    NNSG3dRenderObj renderObj;
    NNSG3dResMdlSet *mdlSet;
    NNSG3dResMdl *mdl;
    NNSG3dResTex *tex;
    NNSG3dAnmObj *anmObj;
    NNSFndAllocator allocator;
    VecFx32 position;
    VecFx32 scale;
    u16 rotation[3];
    fx32 frame;
    fx32 numFrames;
} DpEndCreditsModel;

/* a vblank task cycling BG palette rows (ov84_021DA5F0) */
typedef struct DpEndCreditsPaletteCycle {
    int timer;
    int interval;
    int index;
    int count;
    int subScreen;
    const u8 *rows;
    const u16 *palette;
} DpEndCreditsPaletteCycle;

/* the first credits scene (scene table entry 0, allocated by ov84_021D8874): a scrolling BG behind the bike sprite */
typedef struct DpEndCreditsBikeScene {
    void *unk_00;
    BgConfig *bgConfig;
    Sprite *sprite;
    fx32 scrollY;
    fx32 scrollSpeed;
    int timer;
    int unk_18;
} DpEndCreditsBikeScene;

/* the second credits scene (scene table entry 1, allocated by ov84_021D8A8C) */
typedef struct DpEndCreditsSkyScene {
    void *unk_00;
    BgConfig *bgConfig;
    int timer;
    int unk_0C;
} DpEndCreditsSkyScene;

/* one entry of the flower scene's Pokemon table (8 bytes) */
typedef struct DpEndCreditsFlowerMon {
    u16 species;
    u8 gender;
    u8 form;
    u32 personality;
} DpEndCreditsFlowerMon;

/* the third credits scene (scene table entry 2, ov84_021D8C54) */
typedef struct DpEndCreditsFlowerScene {
    struct DpEndCreditsApp *app;
    BgConfig *bgConfig;
    UnkStruct_ov84_021D821C *unk_08;
    UnkStruct_ov84_021D821C *unk_0C;
    NNSG2dImageProxy imageProxy;
    NNSG2dImagePaletteProxy plttProxy;
    Sprite *unk_48[6];
    Sprite *unk_60[6];
    NNSG2dImageProxy unk_78[6];
    SysTask *unk_150[6];
    SysTask *task;
    const DpEndCreditsFlowerMon *unk_16C;
    int unk_170;
    u8 unk_174[0xDF4 - 0x174];
    int unk_DF4;
    int unk_DF8;
    u16 unk_DFC;
    u16 unk_DFE;
} DpEndCreditsFlowerScene;

/* one falling petal task of the flower scene (SysTask param of scene->unk_150[i]) */
typedef struct DpEndCreditsFlowerPetal {
    int state;
    struct DpEndCreditsFlowerScene *scene;
    int slot;
    int monIndex;
    Sprite *unk_10;
    Sprite *unk_14;
    VecFx32 pos;
    int unk_24;
    int unk_28;
    int unk_2C;
    int unk_30;
    int unk_34;
} DpEndCreditsFlowerPetal;

/* one flight path of the petal animation (ov84_021DAD84, 0x18 bytes each, 4 entries): start/end position, frame count, hold time */
typedef struct DpEndCreditsPetalPath {
    int startX;
    int startY;
    int endX;
    int endY;
    int frames;
    int wait;
} DpEndCreditsPetalPath;

extern const DpEndCreditsPetalPath ov84_021DAD84[4];

/* the vblank animation of the last credits scene (scene + 0x68, task ov84_021DA3D8 started by ov84_021DA3A0) */
typedef struct DpEndCreditsPetalAnim {
    u32 unk_00;
    u32 unk_04;
    int unk_08;
    int counter;
    int wait;
    VecFx32 pos;
    VecFx32 velocity;
    VecFx32 pos2;
    u8 unk_38[0x74 - 0x38];
    int unk_74;
    u8 unk_78[0x7C - 0x78];
    SysTask *task;
    struct DpEndCreditsPetalScene *scene;
} DpEndCreditsPetalAnim;

/* the last credits scene (scene table entry 5, ov84_021D9C1C): cycles a palette */
typedef struct DpEndCreditsPetalScene {
    struct DpEndCreditsApp *app;
    BgConfig *bgConfig;
    void *unk_08;
    void *unk_0C;
    Sprite *sprite;
    Sprite *unk_14;
    Sprite *unk_18;
    NNSG2dImageProxy imageProxy;
    NNSG2dImagePaletteProxy plttProxy;
    UnkStruct_ov84_021D821C *unk_54;
    void *plttBuffer;
    NNSG2dPaletteData *pltt;
    SysTask *unk_60;
    SysTask *unk_64;
    DpEndCreditsPetalAnim anim;
    int unk_EC;
    int unk_F0;
} DpEndCreditsPetalScene;

/* the fifth credits scene (scene table entry 4, allocated by ov84_021D955C) */
typedef struct DpEndCreditsCityScene {
    struct DpEndCreditsApp *app;
    BgConfig *bgConfig;
    void *unk_08;
    void *unk_0C;
    NNSG2dImageProxy imageProxy;
    NNSG2dImagePaletteProxy plttProxy;
    UnkStruct_ov84_021D821C *unk_48;
    Sprite *unk_4C;
    Sprite *unk_50;
    int unk_54;
    u8 unk_58[0x5C - 0x58];
    int unk_5C;
    u8 unk_60[0x64 - 0x60];
    int unk_64;
    int unk_68;
} DpEndCreditsCityScene;

/* the argument block the app is started with (OverlayManager field 0x18) */
typedef struct DpEndCreditsArgs {
    int unk_00;
    int canSkip;
    struct Pokedex *pokedex;
} DpEndCreditsArgs;

struct DpEndCreditsApp;

/* one row of the scene table (ov84_021DA6F4), 4 callbacks per scene */
typedef struct DpEndCreditsSceneFuncs {
    void *(*create)(struct DpEndCreditsApp *app, BgConfig *bgConfig);
    BOOL (*unk_04)(void *scene, int *state);
    BOOL (*unk_08)(void *scene, int *state);
    BOOL (*unk_0C)(void *scene, int *state);
} DpEndCreditsSceneFuncs;

/* ov84_021DA6C8: 0x2C bytes of scene data, then the scene table (the same bytes as ov84_021DA6F4) */
typedef struct DpEndCreditsSceneData {
    int unk[11];
    DpEndCreditsSceneFuncs funcs[7];
} DpEndCreditsSceneData;

extern const DpEndCreditsSceneData ov84_021DA6C8;
extern const DpEndCreditsSceneFuncs ov84_021DA6F4[];

typedef struct DpEndCreditsApp {
    struct ApplicationManager *appMan;
    BgConfig *bgConfig;
    struct EndCreditsStringsManager *stringsTop;
    struct EndCreditsStringsManager *stringsBottom;
    int unk_10;
    struct MessageLoader *msgLoader;
    DpEndCreditsArgs *args;
    int unk_1C;
    Camera *camera;
    VecFx32 cameraTarget;
    CameraAngle cameraAngle;
    DpEndCreditsModel model;
    SpriteList *spriteList;
    G2dRenderer renderer;
#ifdef __LP64__
    u8 unk_after_renderer[1]; /* the host's G2dRenderer is wider than the gap to 0x208 (offset checks are DS-only) */
#else
    u8 unk_after_renderer[0x208 - 0xE0 - sizeof(G2dRenderer)];
#endif
    NNSG2dImageProxy imageProxy[3]; /* 0x208 */
    NNSG2dImagePaletteProxy plttProxy[3]; /* 0x274 */
    Sprite *sprite; /* 0x2B0: the shared flower sprite (ov84_021D7F94 creates it, ov84_021D8000 deletes it) */
    UnkStruct_ov84_021D821C *anim; /* 0x2B4: its cell/animation bank (ov84_021D81DC) */
    DpEndCreditsFlowerMon flowerMons[0x1ED]; /* one per species the credits can show: the caught ones; the first three are overwritten with the Sinnoh starters */
    int numFlowerMons;
    u32 sceneIndex;
    int sceneState;
    void *scene;
    SysTask *vblankTask;
    UnkStruct_ov84_021D847C blend;
} DpEndCreditsApp;

void ov84_021D7968(DpEndCreditsApp *app);
void ov84_021D7A84(DpEndCreditsApp *app);
void ov84_021D7AA0(DpEndCreditsApp *app);
void ov84_021D7AB8(DpEndCreditsApp *app);
void ov84_021D7F94(DpEndCreditsApp *app);
void ov84_021D8000(DpEndCreditsApp *app);
void ov84_021D82B8(DpEndCreditsApp *app);

#endif /* DP_NOTWIN_OV84_END_CREDITS_H */

#include "global.h"

#include "demo/opening/gs_opening.naix"

#include "gf_3d_render.h"
#include "gf_gfx_loader.h"
#include "intro_movie_internal.h"
#include "obj_char_transfer.h"
#include "obj_pltt_transfer.h"
#include "screen_fade.h"
#include "sprite_transfer.h"
#include "system.h"
#include "unk_0200B150.h"
#include "unk_02026E30.h"

enum IntroScene3State {
    INTRO_SCENE3_LOAD_NEWBARK,
    INTRO_SCENE3_SHOW_NEWBARK,
    INTRO_SCENE3_LOAD_GOLDENROD,
    INTRO_SCENE3_SHOW_GOLDENROD,
    INTRO_SCENE3_LOAD_ECRUTEAK,
    INTRO_SCENE3_WAIT_ECRUTEAK,
    INTRO_SCENE3_END_3DRENDER,
    INTRO_SCENE3_APPEAR_RIVAL,
    INTRO_SCENE3_WAIT_APPEAR_RIVAL,
    INTRO_SCENE3_DRAMATIC_RIVAL_PANELS,
    INTRO_SCENE3_REMOVE_RIVAL_PANEL_BORDERS,
    INTRO_SCENE3_CINEMATIC_ASPECT_RIVAL,
    INTRO_SCENE3_APPEAR_ENTEI,
    INTRO_SCENE3_APPEAR_RAIKOU,
    INTRO_SCENE3_LOAD_ROCKETS,
    INTRO_SCENE3_NARROW_WINDOWS,
    INTRO_SCENE3_WAIT_NARROW,
    INTRO_SCENE3_SPRITES_VISIBLE,
    INTRO_SCENE3_WAIT_ENTEI_EXIT,
    INTRO_SCENE3_UNOWN_RAIKOU_EXIT,
    INTRO_SCENE3_LOAD_ROCKET_SCRNDATA,
    INTRO_SCENE3_UNOWN_SUICUNE_EXIT,
    INTRO_SCENE3_EXPAND_ROCKET_VIEWPORT,
    INTRO_SCENE3_WAIT_ADMINS,
};

static void IntroMovie_Scene3_VBlankCB(void *pVoid);
static void IntroMovie_Scene3_Init(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData);
static void IntroMovie_Scene3_Show2DGfx(IntroMovieScene3Data *sceneData, BgConfig *bgConfig);
static BOOL IntroMovie_Scene3_Main(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData, int totalFrames);
static void IntroMovie_Scene3_Exit(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData);
static void IntroMovie_Scene3_InitBGLayers(IntroMovieOverlayData *data);
static void IntroMovie_Scene3_LoadBGGraphics(BgConfig *bgConfig, IntroMovieScene3Data *sceneData);
static void IntroMovie_Scene3_LoadOBJGraphics(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData);
static void IntroMovie_Scene3_UnloadOBJGraphics(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData);
static void IntroMovie_Scene3_CreateSprites(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData);
static void IntroMovie_Scene3_Load3dGfxData(IntroMovieScene3Data *sceneData);
static void IntroMovie_Scene3_Animate3DMap(IntroMovieScene3Data *sceneData);
void IntroMovie_Scene3_3DVRamManInit(void);
static void IntroMovie_Scene3_SetMapLightingAndColorParams(u8 a0);

extern const u8 sIntroMovieScene3SpriteResCounts[4];

extern const int sMap3dResHeaderFileIds[3];

extern const int sMap3dObjFileIds[3][2];

extern const CameraParam sCameraParam;

extern const GXRgb sEdgeColors[8];

extern const VecFx32 sLightVectors[3][4];

extern const GXRgb sLightColors[3][4];

extern const GXRgb sDiffUse[3];

extern const GXRgb sAmbient[3];

extern const GXRgb sMaterialSpecular[3];

extern const GXRgb sMaterialEmission[3];

BOOL IntroMovie_Scene3(IntroMovieOverlayData *data, void *pVoid);

void IntroMovie_Scene3_VBlankCB(void *pVoid);

void IntroMovie_Scene3_Init(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData);

void IntroMovie_Scene3_Show2DGfx(IntroMovieScene3Data *sceneData, BgConfig *bgConfig);

BOOL IntroMovie_Scene3_Main(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData, int totalFrames);

void IntroMovie_Scene3_Exit(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData);

void IntroMovie_Scene3_InitBGLayers(IntroMovieOverlayData *data);

void IntroMovie_Scene3_LoadBGGraphics(BgConfig *bgConfig, IntroMovieScene3Data *sceneData);

void IntroMovie_Scene3_LoadOBJGraphics(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData);

void IntroMovie_Scene3_UnloadOBJGraphics(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData);

void IntroMovie_Scene3_CreateSprites(IntroMovieOverlayData *data, IntroMovieScene3Data *sceneData);

void IntroMovie_Scene3_Load3dGfxData(IntroMovieScene3Data *sceneData);

void IntroMovie_Scene3_Animate3DMap(IntroMovieScene3Data *sceneData);

void IntroMovie_Scene3_3DVRamManInit(void) {
    G2_SetBG0Priority(0);
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(TRUE);
    G3X_AlphaTest(FALSE, 0);
    G3X_AlphaBlend(TRUE);
    G3X_EdgeMarking(TRUE);
    G3X_SetEdgeColorTable(sEdgeColors);
    G3X_SetFog(FALSE, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
    G3X_SetClearColor(RGB_BLACK, 0, 0x7FFF, 0x3F, FALSE);
    G3_ViewPort(0, 0, 255, 191);
}

void IntroMovie_Scene3_SetMapLightingAndColorParams(u8 mapIdx);

enum HeapID _deadstrip_03(int idx);
enum HeapID _deadstrip_03(int idx);

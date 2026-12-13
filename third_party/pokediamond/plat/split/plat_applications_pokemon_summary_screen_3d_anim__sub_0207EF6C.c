#include "applications/pokemon_summary_screen/3d_anim.h"

#include <nitro.h>
#include <string.h>

#include "constants/pokemon.h"

#include "applications/pokemon_summary_screen/main.h"
#include "applications/pokemon_summary_screen/sprites.h"

#include "camera.h"
#include "gx_layers.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "spider_graph.h"
#include "unk_0202419C.h"

void DrawConditionRects(SpiderGraphRectangle *rect);
void UpdateConditionVec(VecFx16 *currVec, VecFx16 *deltaVec);
void UpdateConditionRectsOrFlash(PokemonSummaryScreen *summaryScreen);
void SetConditionVecFromStat(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 statValue);
void SetConditionVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec);

extern const SpiderGraphVtxBounds sConditionRectBounds[][MAX_SPIDER_GRAPH_RECT_VTX];

void PokemonSummaryScreen_Setup3DGfx(PokemonSummaryScreen *summaryScreen)
{
    NNS_G3dInit();

    G3X_Init();
    G3X_InitMtxStack();
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AlphaTest(0, 0);
    G3X_AlphaBlend(1);
    G3X_AntiAlias(1);
    G3X_EdgeMarking(0);
    G3X_SetFog(0, 0, 0, 0);
    G3X_SetClearColor(0, 0, 0x7FFF, 63, 0);
    G3_SwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);
    G3_ViewPort(0, 0, 255, 191);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);

    G2_SetBG0Priority(2);
}

void PokemonSummaryScreen_Update3DGfx(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_FreeCameraAndMonSprite(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_SetupCamera(PokemonSummaryScreen *summaryScreen);

void DrawConditionRects(SpiderGraphRectangle *rects);

void UpdateConditionVec(VecFx16 *currVec, VecFx16 *deltaVec);

void UpdateConditionRectsOrFlash(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_InitConditionRects(PokemonSummaryScreen *summaryScreen);

void SetConditionVecFromStat(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 statValue);

void SetConditionVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec);

void PokemonSummaryScreen_InitMaxAndDeltaConditionRects(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_LoadMonSprite(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_LoadMonAnimation(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_ChangeMonSprite(PokemonSummaryScreen *summaryScreen);

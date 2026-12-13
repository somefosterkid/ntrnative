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

void PokemonSummaryScreen_Setup3DGfx(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_Update3DGfx(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_FreeCameraAndMonSprite(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_SetupCamera(PokemonSummaryScreen *summaryScreen);

void DrawConditionRects(SpiderGraphRectangle *rects)
{
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 18, 20, 0);
    G3_Begin(GX_BEGIN_QUADS);

    for (u32 i = 0; i < MAX_SPIDER_GRAPH_RECT; i++) {
        G3_Color(GX_RGB(8, 31, 15));
        G3_Vtx(rects[i].topLeft.x, rects[i].topLeft.y, rects[i].topLeft.z);
        G3_Color(GX_RGB(8, 31, 15));
        G3_Vtx(rects[i].topRight.x, rects[i].topRight.y, rects[i].topRight.z);
        G3_Color(GX_RGB(8, 31, 15));
        G3_Vtx(rects[i].bottomRight.x, rects[i].bottomRight.y, rects[i].bottomRight.z);
        G3_Color(GX_RGB(8, 31, 15));
        G3_Vtx(rects[i].bottomLeft.x, rects[i].bottomLeft.y, rects[i].bottomLeft.z);
    }

    G3_End();
}

void UpdateConditionVec(VecFx16 *currVec, VecFx16 *deltaVec)
{
    currVec->x += deltaVec->x;
    currVec->y += deltaVec->y;
    currVec->z += deltaVec->z;
}

void UpdateConditionRectsOrFlash(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_InitConditionRects(PokemonSummaryScreen *summaryScreen);

void SetConditionVecFromStat(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 statValue);

void SetConditionVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec);

void PokemonSummaryScreen_InitMaxAndDeltaConditionRects(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_LoadMonSprite(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_LoadMonAnimation(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_ChangeMonSprite(PokemonSummaryScreen *summaryScreen);

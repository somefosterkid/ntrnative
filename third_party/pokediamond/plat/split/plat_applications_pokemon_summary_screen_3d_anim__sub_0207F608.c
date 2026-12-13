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

static void DrawConditionRects(SpiderGraphRectangle *rect);
static void UpdateConditionVec(VecFx16 *currVec, VecFx16 *deltaVec);
static void UpdateConditionRectsOrFlash(PokemonSummaryScreen *summaryScreen);
void SetConditionVecFromStat(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 statValue);
void SetConditionVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec);

extern const SpiderGraphVtxBounds sConditionRectBounds[][MAX_SPIDER_GRAPH_RECT_VTX];

void PokemonSummaryScreen_Setup3DGfx(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_Update3DGfx(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_FreeCameraAndMonSprite(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_SetupCamera(PokemonSummaryScreen *summaryScreen);

void DrawConditionRects(SpiderGraphRectangle *rects);

void UpdateConditionVec(VecFx16 *currVec, VecFx16 *deltaVec);

void UpdateConditionRectsOrFlash(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_InitConditionRects(PokemonSummaryScreen *summaryScreen);

void SetConditionVecFromStat(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 statValue);

void SetConditionVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec);

void PokemonSummaryScreen_InitMaxAndDeltaConditionRects(PokemonSummaryScreen *summaryScreen)
{
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q1][VTX_TOP_LEFT], &summaryScreen->graph.maxRects[RECT_Q1].topLeft, summaryScreen->monData.cool);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q1][VTX_TOP_RIGHT], &summaryScreen->graph.maxRects[RECT_Q1].topRight, summaryScreen->monData.beauty);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q1][VTX_BOTTOM_LEFT], &summaryScreen->graph.maxRects[RECT_Q1].bottomRight, summaryScreen->monData.cute);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q1][VTX_BOTTOM_RIGHT], &summaryScreen->graph.maxRects[RECT_Q1].bottomLeft, 0);

    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q2][VTX_TOP_LEFT], &summaryScreen->graph.maxRects[RECT_Q2].topLeft, summaryScreen->monData.tough);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q2][VTX_TOP_RIGHT], &summaryScreen->graph.maxRects[RECT_Q2].topRight, summaryScreen->monData.cool);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q2][VTX_BOTTOM_LEFT], &summaryScreen->graph.maxRects[RECT_Q2].bottomRight, 0);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q2][VTX_BOTTOM_RIGHT], &summaryScreen->graph.maxRects[RECT_Q2].bottomLeft, summaryScreen->monData.smart);

    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q3][VTX_TOP_LEFT], &summaryScreen->graph.maxRects[RECT_Q3].topLeft, summaryScreen->monData.tough);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q3][VTX_TOP_RIGHT], &summaryScreen->graph.maxRects[RECT_Q3].topRight, 0);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q3][VTX_BOTTOM_LEFT], &summaryScreen->graph.maxRects[RECT_Q3].bottomRight, summaryScreen->monData.cute);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q3][VTX_BOTTOM_RIGHT], &summaryScreen->graph.maxRects[RECT_Q3].bottomLeft, summaryScreen->monData.smart);

    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q4][VTX_TOP_LEFT], &summaryScreen->graph.maxRects[RECT_Q4].topLeft, 0);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q4][VTX_TOP_RIGHT], &summaryScreen->graph.maxRects[RECT_Q4].topRight, summaryScreen->monData.beauty);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q4][VTX_BOTTOM_LEFT], &summaryScreen->graph.maxRects[RECT_Q4].bottomRight, summaryScreen->monData.cute);
    SetConditionVecFromStat(&sConditionRectBounds[RECT_Q4][VTX_BOTTOM_RIGHT], &summaryScreen->graph.maxRects[RECT_Q4].bottomLeft, summaryScreen->monData.smart);

    for (u32 i = 0; i < MAX_SPIDER_GRAPH_RECT; i++) {
        SetConditionVecDifference(&summaryScreen->graph.currRects[i].topLeft, &summaryScreen->graph.maxRects[i].topLeft, &summaryScreen->graph.deltaRects[i].topLeft);
        SetConditionVecDifference(&summaryScreen->graph.currRects[i].topRight, &summaryScreen->graph.maxRects[i].topRight, &summaryScreen->graph.deltaRects[i].topRight);
        SetConditionVecDifference(&summaryScreen->graph.currRects[i].bottomLeft, &summaryScreen->graph.maxRects[i].bottomLeft, &summaryScreen->graph.deltaRects[i].bottomLeft);
        SetConditionVecDifference(&summaryScreen->graph.currRects[i].bottomRight, &summaryScreen->graph.maxRects[i].bottomRight, &summaryScreen->graph.deltaRects[i].bottomRight);
    }

    summaryScreen->graph.state = SPIDER_GRAPH_STATE_INITIAL;
}

void PokemonSummaryScreen_LoadMonSprite(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_LoadMonAnimation(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_ChangeMonSprite(PokemonSummaryScreen *summaryScreen);

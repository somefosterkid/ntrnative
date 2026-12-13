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

void DrawConditionRects(SpiderGraphRectangle *rects);

void UpdateConditionVec(VecFx16 *currVec, VecFx16 *deltaVec);

void UpdateConditionRectsOrFlash(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_InitConditionRects(PokemonSummaryScreen *summaryScreen);

void SetConditionVecFromStat(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 statValue)
{
    if (statValue == MAX_CONTEST_STAT) {
        *outVec = bounds->max;
    } else if (statValue == 0) {
        *outVec = bounds->min;
    } else {
        outVec->x = bounds->min.x + bounds->valueLength.x * statValue;
        outVec->y = bounds->min.y + bounds->valueLength.y * statValue;
        outVec->z = bounds->min.z + bounds->valueLength.z * statValue;
    }
}

void SetConditionVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec)
{
    outVec->x = FX_F32_TO_FX16(FX_FX16_TO_F32(endVec->x - startVec->x) / 4);
    outVec->y = FX_F32_TO_FX16(FX_FX16_TO_F32(endVec->y - startVec->y) / 4);
    outVec->z = FX_F32_TO_FX16(FX_FX16_TO_F32(endVec->z - startVec->z) / 4);
}

void PokemonSummaryScreen_InitMaxAndDeltaConditionRects(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_LoadMonSprite(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_LoadMonAnimation(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_ChangeMonSprite(PokemonSummaryScreen *summaryScreen);

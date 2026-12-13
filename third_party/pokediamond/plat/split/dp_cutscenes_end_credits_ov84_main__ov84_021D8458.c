#include "../notwin/ov84_end_credits.h"
#include "../notwin/ov84_021D82B8.h"
#include "../notwin/ov84_021D87B0.h"

#include "nitro/gx/g2.h"

void TradeSequence_GetReceivingSpecies(UnkStruct_ov84_021D847C *arg0, struct DpEndCreditsApp *arg1);
void ov84_021D87B0(UnkStruct_ov84_021D87B0 *arg0, s32 arg1);

void ov84_021D8458(DpEndCreditsApp *app)
{
    TradeSequence_GetReceivingSpecies(&app->blend, app);
}

BOOL TradeSequence_GetReceivingForm(UnkStruct_ov84_021D847C *fade);

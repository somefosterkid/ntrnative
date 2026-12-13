/* CalcMillimeterSize: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "pokedex_heightweight.h"

#include "../notwin/ov05_021F39A0.h"

extern const NormalApproxIntervalParams sUniformToNormalIntervals[16];
u8 GetApproxIntervalIdx(u16 sizeFactor);
static inline u64 CalcMultFromSizeFactor(u16 sizeFactor) { u8 approxPieceIdx = GetApproxIntervalIdx(sizeFactor); u64 base = sUniformToNormalIntervals[approxPieceIdx].base; u64 div = sUniformToNormalIntervals[approxPieceIdx].divisor; u64 start = sUniformToNormalIntervals[approxPieceIdx].intervalStart; return base + (sizeFactor - start) / div; }

u32 CalcMillimeterSize(u16 species, u16 sizeFactor)
{
    HeightWeightData *heightWeightData = Pokedex_HeightWeightData(HEAP_ID_FIELD1);
    Pokedex_HeightWeightData_Free(heightWeightData);
    Pokedex_HeightWeightData_Load(heightWeightData, FALSE, HEAP_ID_FIELD1);

    u32 height = Pokedex_HeightWeightData_Height(heightWeightData, species);
    Pokedex_HeightWeightData_Release(heightWeightData);

    u64 sizeMult = CalcMultFromSizeFactor(sizeFactor);

    return height * sizeMult / 10;
}

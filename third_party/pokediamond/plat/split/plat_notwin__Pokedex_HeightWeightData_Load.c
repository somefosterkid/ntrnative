/* Pokedex_HeightWeightData_Load: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (Platinum Pokedex_HeightWeightData_Load without the NARC handle (D/P loaders open the NARC per member)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "global/assert.h"
#include "inlines.h"
#include "pokedex_heightweight.h"

#include "pokedex_heightweight.h"
int *sub_02087C18(enum HeapID heapID);
int *sub_02087C2C(enum HeapID heapID);
void sub_02087C40(short **trainerPos, short **pokemonPos, enum HeapID heapID);
void sub_02087C70(short **trainerPos, short **pokemonPos, enum HeapID heapID);
void sub_02087CA0(short **trainerScale, short **pokemonScale, enum HeapID heapID);
void Pokedex_Comparison_Scale_F_Array(short **trainerScale, short **pokemonScale, enum HeapID heapID);

void Pokedex_HeightWeightData_Load(HeightWeightData *HWData, int trainerIsGirl, enum HeapID heapID)
{
    GF_ASSERT(HWData);
    GF_ASSERT(HWData->height == NULL);
    GF_ASSERT(HWData->weight == NULL);

    HWData->height = sub_02087C18(heapID);
    HWData->weight = sub_02087C2C(heapID);

    if (trainerIsGirl == 0) {
        sub_02087C40(&HWData->trainerPos, &HWData->pokemonPos, heapID);
        sub_02087CA0(&HWData->trainerScale, &HWData->pokemonScale, heapID);
    } else {
        sub_02087C70(&HWData->trainerPos, &HWData->pokemonPos, heapID);
        Pokedex_Comparison_Scale_F_Array(&HWData->trainerScale, &HWData->pokemonScale, heapID);
    }
}

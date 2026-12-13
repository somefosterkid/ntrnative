#include "pokedex_heightweight.h"

#include <nitro.h>
#include <string.h>

#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "pokedex_data_index.h"

int *Pokedex_Height_Array(NARC *pokedexDataNARC, enum HeapID heapID);
int *Pokedex_Weight_Array(NARC *pokedexDataNARC, enum HeapID heapID);
void Pokedex_Comparison_Pos_M_Array(NARC *pokedexDataNARC, short **trainerPos, short **pokemonPos, enum HeapID heapID);
void Pokedex_Comparison_Pos_F_Array(NARC *pokedexDataNARC, short **trainerPos, short **pokemonPos, enum HeapID heapID);
void Pokedex_Comparison_Scale_M_Array(NARC *pokedexDataNARC, short **trainerScale, short **pokemonScale, enum HeapID heapID);
void Pokedex_Comparison_Scale_F_Array(NARC *pokedexDataNARC, short **trainerScale, short **pokemonScale, enum HeapID heapID);

HeightWeightData *Pokedex_HeightWeightData(enum HeapID heapID);

void Pokedex_HeightWeightData_Free(HeightWeightData *HWData);

void Pokedex_HeightWeightData_Load(HeightWeightData *HWData, int trainerIsGirl, enum HeapID heapID);

void Pokedex_HeightWeightData_Release(HeightWeightData *HWData)
{
    GF_ASSERT(HWData->height);
    GF_ASSERT(HWData->weight);

    Heap_Free(HWData->height);
    Heap_Free(HWData->weight);

    Heap_Free(HWData->trainerPos);
    Heap_Free(HWData->pokemonPos);
    Heap_Free(HWData->trainerScale);
    Heap_Free(HWData->pokemonScale);

    HWData->height = NULL;
    HWData->weight = NULL;
    HWData->trainerPos = NULL;
    HWData->pokemonPos = NULL;
    HWData->trainerScale = NULL;
    HWData->pokemonScale = NULL;
}

int Pokedex_HeightWeightData_Height(const HeightWeightData *HWData, int species)
{
    GF_ASSERT(HWData);
    GF_ASSERT(HWData->height);
    return HWData->height[species];
}

int Pokedex_HeightWeightData_Weight(const HeightWeightData *HWData, int species)
{
    GF_ASSERT(HWData);
    GF_ASSERT(HWData->weight);
    return HWData->weight[species];
}

short Pokedex_HeightWeightData_TrainerPos(const HeightWeightData *HWData, int species)
{
    GF_ASSERT(HWData);
    GF_ASSERT(HWData->trainerPos);
    return HWData->trainerPos[species];
}

short Pokedex_HeightWeightData_PokemonPos(const HeightWeightData *HWData, int species)
{
    GF_ASSERT(HWData);
    GF_ASSERT(HWData->pokemonPos);
    return HWData->pokemonPos[species];
}

short Pokedex_HeightWeightData_TrainerScale(const HeightWeightData *HWData, int species)
{
    GF_ASSERT(HWData);
    GF_ASSERT(HWData->trainerScale);
    return HWData->trainerScale[species];
}

short Pokedex_HeightWeightData_PokemonScale(const HeightWeightData *HWData, int species)
{
    GF_ASSERT(HWData);
    GF_ASSERT(HWData->pokemonScale);
    return HWData->pokemonScale[species];
}

int *Pokedex_Height_Array(NARC *pokedexDataNARC, enum HeapID heapID);

int *Pokedex_Weight_Array(NARC *pokedexDataNARC, enum HeapID heapID);

void Pokedex_Comparison_Pos_M_Array(NARC *pokedexDataNARC, short **trainerPos, short **pokemonPos, enum HeapID heapID);

void Pokedex_Comparison_Pos_F_Array(NARC *pokedexDataNARC, short **trainerPos, short **pokemonPos, enum HeapID heapID);

void Pokedex_Comparison_Scale_M_Array(NARC *pokedexDataNARC, short **trainerScale, short **pokemonScale, enum HeapID heapID);

void Pokedex_Comparison_Scale_F_Array(NARC *pokedexDataNARC, short **trainerScale, short **pokemonScale, enum HeapID heapID);

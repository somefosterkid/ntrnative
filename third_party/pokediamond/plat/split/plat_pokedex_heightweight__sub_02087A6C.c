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

HeightWeightData *Pokedex_HeightWeightData(enum HeapID heapID)
{
    HeightWeightData *HWData = Heap_Alloc(heapID, sizeof(HeightWeightData));
    memset(HWData, 0, sizeof(HeightWeightData));

    return HWData;
}

void Pokedex_HeightWeightData_Free(HeightWeightData *HWData)
{
    GF_ASSERT(HWData);

    Heap_Free(HWData);
    HWData = NULL;
}

void Pokedex_HeightWeightData_Load(HeightWeightData *HWData, int trainerIsGirl, enum HeapID heapID);

void Pokedex_HeightWeightData_Release(HeightWeightData *HWData);

int Pokedex_HeightWeightData_Height(const HeightWeightData *HWData, int species);

int Pokedex_HeightWeightData_Weight(const HeightWeightData *HWData, int species);

short Pokedex_HeightWeightData_TrainerPos(const HeightWeightData *HWData, int species);

short Pokedex_HeightWeightData_PokemonPos(const HeightWeightData *HWData, int species);

short Pokedex_HeightWeightData_TrainerScale(const HeightWeightData *HWData, int species);

short Pokedex_HeightWeightData_PokemonScale(const HeightWeightData *HWData, int species);

int *Pokedex_Height_Array(NARC *pokedexDataNARC, enum HeapID heapID);

int *Pokedex_Weight_Array(NARC *pokedexDataNARC, enum HeapID heapID);

void Pokedex_Comparison_Pos_M_Array(NARC *pokedexDataNARC, short **trainerPos, short **pokemonPos, enum HeapID heapID);

void Pokedex_Comparison_Pos_F_Array(NARC *pokedexDataNARC, short **trainerPos, short **pokemonPos, enum HeapID heapID);

void Pokedex_Comparison_Scale_M_Array(NARC *pokedexDataNARC, short **trainerScale, short **pokemonScale, enum HeapID heapID);

void Pokedex_Comparison_Scale_F_Array(NARC *pokedexDataNARC, short **trainerScale, short **pokemonScale, enum HeapID heapID);

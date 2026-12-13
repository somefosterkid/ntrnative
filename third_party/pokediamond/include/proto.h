#ifndef POKEDIAMOND_PROTO_H
#define POKEDIAMOND_PROTO_H

// For homeless function declarations

#include "player_data.h" // for struct definitions
#include "pokemon.h"     // for struct definitions
#include "string16.h"    // for struct definitions

struct PokemonAnimManager;
struct UnkStruct_02006D98_2;

int TrainerClass_GetGenderOrTrainerCount(int x);
int sub_02014C3C(u8);
void PokemonAnimManager_InitAnim(struct PokemonAnimManager *, struct UnkStruct_02006D98_2 *, struct UnkStruct_02069038 *, u8);
u32 IsNighttime(void); // is day or night
void UpdateBoxMonStatusAndTrainerInfo(struct BoxPokemon *, PlayerProfile *, int, u32, u32);

#endif // POKEDIAMOND_PROTO_H

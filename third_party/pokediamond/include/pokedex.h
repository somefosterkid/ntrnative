#ifndef POKEDIAMOND_POKEDEX_H
#define POKEDIAMOND_POKEDEX_H

#include "global.h"

#include "pokemon.h"
#include "save.h"

#include "../layer/pokedex.h"
typedef struct Pokedex Pokedex;

u32 Save_Pokedex_sizeof(void);
struct Pokedex *Save_Pokedex_New(enum HeapID heapID);
void Save_Pokedex_Copy(const struct Pokedex *src, struct Pokedex *dest);
s32 Pokedex_CountSeenShellosOrGastrodon_Internal(struct Pokedex *pokedex, u32 species);
BOOL Pokedex_HasSeenShellosOrGastrodonForm(struct Pokedex *pokedex, u32 species, u8 state);
void Pokedex_SetSeenShellosOrGastrodonForm(struct Pokedex *pokedex, u32 species, u32 state);
s32 Pokedex_CountSeenBurmyOrWormadam_Internal(struct Pokedex *pokedex, u32 species);
BOOL Pokedex_HasSeenBurmyOrWormadamForm(struct Pokedex *pokedex, u32 species, u8 state);
void Pokedex_SetSeenBurmyOrWormadamForm(struct Pokedex *pokedex, u32 species, s32 state);
void Pokedex_SetSeenDeoxysFormAt(struct Pokedex *pokedex, u8 r4, u8 r6);
s32 Pokedex_CountSeenDeoxysForms_Internal(struct Pokedex *pokedex);
BOOL Pokedex_HasSeenDeoxysForm(struct Pokedex *pokedex, u32 state);
void Pokedex_TrySetSeenDeoxysForm(struct Pokedex *pokedex, u16 species, struct Pokemon *pokemon);
void Pokedex_InitSeenDeoxysFormsArray(struct Pokedex *pokedex);
void Pokedex_SetMonSeenForm(struct Pokedex *pokedex, u16 species, struct Pokemon *pokemon);
void Pokedex_SetMeisterFlagBySpeciesAndLanguage(struct Pokedex *pokedex, u32 species, u32 language);
s32 sub_020242C8(struct Pokedex *pokedex, u16 species, s32 r4);
BOOL Pokedex_SpeciesIsNotMythical(u16 species);
BOOL Pokedex_SpeciesIsNotSinnohMythical(u16 species);
void Save_Pokedex_Init(struct Pokedex *pokedex);
u16 Pokedex_CountNationalDexOwned(struct Pokedex *pokedex);
u16 Pokedex_CountNationalDexSeen(struct Pokedex *pokedex);
u16 Pokedex_CountSeenMons(struct Pokedex *pokedex);
u16 Pokedex_CountSinnohDexOwned(struct Pokedex *pokedex);
u16 Pokedex_CountSinnohDexSeen(struct Pokedex *pokedex);
BOOL Pokedex_NationalDexIsComplete(struct Pokedex *pokedex);
BOOL Pokedex_SinnohDexIsComplete(struct Pokedex *pokedex);
u16 Pokedex_CountNationalDexOwned_OmitMythicals(struct Pokedex *pokedex);
u16 Pokedex_CountSinnohDexSeen_OmitMythicals(struct Pokedex *pokedex);
BOOL Pokedex_CheckMonCaughtFlag(struct Pokedex *pokedex, u16 species);
BOOL Pokedex_CheckMonSeenFlag(struct Pokedex *pokedex, u16 species);
u32 Pokedex_GetSeenSpindaPersonality(struct Pokedex *pokedex, u32 a1);
s32 Pokedex_DisplayedGender(struct Pokedex *pokedex, u16 species, s32 r6);
s32 Pokedex_GetSeenUnownI(struct Pokedex *pokedex, s32 a1);
s32 Pokedex_CountSeenUnown(struct Pokedex *pokedex);
BOOL Pokedex_GetSeenShellosForm(struct Pokedex *pokedex, s32 a1);
s32 Pokedex_CountSeenShellos(struct Pokedex *pokedex);
BOOL Pokedex_GetSeenGastrodonForm(struct Pokedex *pokedex, s32 a1);
s32 Pokedex_CountSeenGastrodon(struct Pokedex *pokedex);
s32 Pokedex_GetSeenBurmyForm(struct Pokedex *pokedex, s32 a1);
s32 Pokedex_CountSeenBurmy(struct Pokedex *pokedex);
s32 Pokedex_GetSeenWormadamForm(struct Pokedex *pokedex, s32 a1);
s32 Pokedex_CountSeenWormadam(struct Pokedex *pokedex);
s32 Pokedex_GetSeenDeoxysForm(struct Pokedex *pokedex, s32 a1);
s32 Pokedex_CountSeenDeoxys(struct Pokedex *pokedex);
void Pokedex_SetMonSeenFlag(struct Pokedex *pokedex, struct Pokemon *pokemon);
void Pokedex_SetMonCaughtFlag(struct Pokedex *pokedex, struct Pokemon *pokemon);
void Pokedex_SetNatDexFlag(struct Pokedex *pokedex);
BOOL Pokedex_GetNatDexFlag(struct Pokedex *pokedex);
BOOL Pokedex_GetGenderEntriesFlag(struct Pokedex *pokedex);
void Pokedex_SetGenderEntriesFlag(struct Pokedex *pokedex);
s32 Pokedex_GetMeisterFlagBySpeciesAndLanguage(struct Pokedex *pokedex, u32 species, u32 language);
void Pokedex_SetForeignEntriesFlag(struct Pokedex *pokedex);
BOOL Pokedex_GetForeignEntriesFlag(struct Pokedex *pokedex);
BOOL Pokedex_GetSinnohDexFlag(struct Pokedex *pokedex);
void Pokedex_SetSinnohDexFlag(struct Pokedex *pokedex);
struct Pokedex *Save_Pokedex_Get(struct SaveData *save);
s32 Pokedex_GetSeenMonForm(struct Pokedex *pokedex, s32 a1, u32 a2);

#endif // POKEDIAMOND_POKEDEX_H

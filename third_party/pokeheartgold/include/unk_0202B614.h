#ifndef POKEHEARTGOLD_UNK_0202B614_H
#define POKEHEARTGOLD_UNK_0202B614_H

#include "global.h"
#include "sys_task.h"
#include "pokemon_types_def.h"
struct PhotoPokemon;
struct DressUpPhoto;
struct String;

void sub_0202B784(u32 *flags, u8 count, u8 accessoryID);
u8 sub_0202B7C8(const u32 *flags, u8 accessoryID);

void sub_0202BC88(u32 *param_1, void *param_2, void *param_3);

void sub_0202BD60(struct DressUpPhoto *photo, s8 arg1);

void sub_0202BDC8(struct DressUpPhoto *photo, const struct String *name, int gender);

u32 * sub_0202BE14(u32 *param_1);

void sub_0202BE60(const struct DressUpPhoto *photo, struct String *name);

u8 sub_0202BE80(const struct DressUpPhoto *photo);

s8 sub_0202BEDC(const struct PhotoPokemon *photoMon);
u8 sub_0202BEE4(const struct PhotoPokemon *photoMon);
u8 sub_0202BEEC(const struct PhotoPokemon *photoMon);

void sub_0202BEF4(const struct PhotoPokemon *photoMon, Pokemon *mon);

s8 sub_0202BF08(void *arg0);

#endif // POKEHEARTGOLD_UNK_0202B614_H

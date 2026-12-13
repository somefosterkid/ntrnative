#ifndef POKEDIAMOND_UNK_0206B688_H
#define POKEDIAMOND_UNK_0206B688_H

#include "pokemon.h"

u32 BoxPokemon_IconSpriteIndex(struct BoxPokemon *boxmon);
u32 sub_0206B6C8(struct Pokemon *pokemon);
u32 PokeIconSpriteIndex(u32 species, u32 is_egg, u32 form);
u16 BoxMon_GetAlternateForm(struct BoxPokemon *boxmon);
u32 PokeIconPaletteIndex(u32 species, u32 form, u32 is_egg);
u32 sub_0206B83C(struct BoxPokemon *boxmon);
u32 sub_0206B87C(struct Pokemon *pokemon);
u32 PokeIconPalettesFileIndex(void);
u32 sub_0206B88C(void);
u32 sub_0206B890(void);
u32 PokeIcon64KCellsFileIndex(void);
u32 sub_0206B898(void);
u32 sub_0206B89C(void);
u32 PokeIcon64KAnimationFileIndex(void);

#endif // POKEDIAMOND_UNK_0206B688_H

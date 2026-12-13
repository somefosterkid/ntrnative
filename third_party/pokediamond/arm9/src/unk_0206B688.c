#include "unk_0206B688.h"

#include "global.h"

#include "pokemon.h"

u16 BoxMon_GetAlternateForm(struct BoxPokemon *boxmon);
u32 PokeIconSpriteIndex(u32 species, u32 is_egg, u32 form);

u32 BoxPokemon_IconSpriteIndex(struct BoxPokemon *boxmon) {
    BOOL decry = AcquireBoxMonLock(boxmon);
    u32 species = GetBoxMonData(boxmon, MON_DATA_SPECIES, NULL);
    u32 is_egg = GetBoxMonData(boxmon, MON_DATA_IS_EGG, NULL);
    u32 form = BoxMon_GetAlternateForm(boxmon);
    u32 ret = PokeIconSpriteIndex(species, is_egg, form);
    ReleaseBoxMonLock(boxmon, decry);
    return ret;
}

u32 sub_0206B6C8(struct Pokemon *pokemon) {
    return BoxPokemon_IconSpriteIndex(Pokemon_GetBoxPokemon(pokemon));
}

u32 PokeIconSpriteIndex(u32 species, u32 is_egg, u32 form) {
    if (is_egg == TRUE) {
        if (species == SPECIES_MANAPHY) {
            return 502;
        } else {
            return 501;
        }
    }
    if (form != 0) {
        if (species == SPECIES_DEOXYS) {
            return 502 + form;
        }
        if (species == SPECIES_UNOWN) {
            return 506 + form;
        }
        if (species == SPECIES_BURMY) {
            return 533 + form;
        }
        if (species == SPECIES_WORMADAM) {
            return 535 + form;
        }
        if (species == SPECIES_SHELLOS) {
            return 537 + form;
        }
        if (species == SPECIES_GASTRODON) {
            return 538 + form;
        }
    }
    return (species <= SPECIES_ARCEUS ? species : 0) + 7;
}

u16 BoxMon_GetAlternateForm(struct BoxPokemon *boxmon) {
    u32 species = GetBoxMonData(boxmon, MON_DATA_SPECIES_OR_EGG, NULL);
    switch (species) {
    case SPECIES_UNOWN:
        return GetBoxMonUnownLetter(boxmon);
    case SPECIES_DEOXYS:
    case SPECIES_BURMY:
    case SPECIES_WORMADAM:
    case SPECIES_SHELLOS:
    case SPECIES_GASTRODON:
        return (u16)GetBoxMonData(boxmon, MON_DATA_FORM, NULL);
    default:
        return 0;
    }
}

const u8 UNK_020F8074[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

u32 PokeIconPaletteIndex(u32 species, u32 form, u32 is_egg) {
    if (is_egg == TRUE) {
        if (species == SPECIES_MANAPHY) {
            species = 495;
        } else {
            species = 494;
        }
    } else if (species > SPECIES_ARCEUS) {
        species = 0;
    } else if (form != 0) {
        if (species == SPECIES_DEOXYS) {
            species = 495 + form;
        } else if (species == SPECIES_UNOWN) {
            species = 498 + form;
        } else if (species == SPECIES_BURMY) {
            species = 526 + form;
        } else if (species == SPECIES_WORMADAM) {
            species = 528 + form;
        } else if (species == SPECIES_SHELLOS) {
            species = 530 + form;
        } else if (species == SPECIES_GASTRODON) {
            species = 531 + form;
        }
    }
    return UNK_020F8074[species];
}

u32 sub_0206B83C(struct BoxPokemon *boxmon) {
    BOOL decry = AcquireBoxMonLock(boxmon);
    u32 form = BoxMon_GetAlternateForm(boxmon);
    u32 species = GetBoxMonData(boxmon, MON_DATA_SPECIES, NULL);
    u32 is_egg = GetBoxMonData(boxmon, MON_DATA_IS_EGG, NULL);
    ReleaseBoxMonLock(boxmon, decry);
    return PokeIconPaletteIndex(species, form, is_egg);
}

u32 sub_0206B87C(struct Pokemon *pokemon) {
    return sub_0206B83C(Pokemon_GetBoxPokemon(pokemon));
}

u32 PokeIconPalettesFileIndex(void) {
    return 0;
}

u32 sub_0206B88C(void) {
    return 2;
}

u32 sub_0206B890(void) {
    return 4;
}

u32 PokeIcon64KCellsFileIndex(void) {
    return 6;
}

u32 sub_0206B898(void) {
    return 1;
}

u32 sub_0206B89C(void) {
    return 3;
}

u32 PokeIcon64KAnimationFileIndex(void) {
    return 5;
}

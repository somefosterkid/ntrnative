#ifndef LAYER_NAMING_SCREEN_TYPE_H
#define LAYER_NAMING_SCREEN_TYPE_H

// dp13: ONE NamingScreenType for D/P and the Platinum headers. Values = D/P (its asm). Name per value: Platinum first (R1),
// pret D/P names kept as aliases. Platinum-only values are NOT here: transferred code that names one fails to compile -> map it
// to the D/P value its asm uses; never add them back.
// Platinum-only, excluded: NAMING_SCREEN_TYPE_UNK4=4 NAMING_SCREEN_TYPE_PAL_PAD=7

enum NamingScreenType {
    NAMING_SCREEN_TYPE_PLAYER = 0,
    NAMINGSCREEN_PLAYER = NAMING_SCREEN_TYPE_PLAYER,
    NAMING_SCREEN_TYPE_POKEMON = 1,
    NAMINGSCREEN_POKEMON = NAMING_SCREEN_TYPE_POKEMON,
    NAMING_SCREEN_TYPE_BOX = 2,
    NAMINGSCREEN_BOX = NAMING_SCREEN_TYPE_BOX,
    NAMING_SCREEN_TYPE_RIVAL = 3,
    NAMINGSCREEN_RIVAL = NAMING_SCREEN_TYPE_RIVAL,
    NAMING_SCREEN_TYPE_4 = 4, // dp67: value D/P asm uses (enumfix probe); Platinum calls it NAMING_SCREEN_TYPE_UNK4 (still excluded: mapped by the probe)
    NAMING_SCREEN_TYPE_GROUP = 5,
    NAMINGSCREEN_GROUP = NAMING_SCREEN_TYPE_GROUP,
    NAMING_SCREEN_TYPE_SHAYMIN_TABLET = 6,
    NAMINGSCREEN_SHAYMIN_ROCK = NAMING_SCREEN_TYPE_SHAYMIN_TABLET,
};

#endif // LAYER_NAMING_SCREEN_TYPE_H

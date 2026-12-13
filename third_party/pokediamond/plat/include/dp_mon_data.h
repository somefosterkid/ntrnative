#ifndef POKEPLATINUM_DP_MON_DATA_H
#define POKEPLATINUM_DP_MON_DATA_H

/* D/P GetMonData/SetMonData ids for Platinum pieces built into the D/P ROM.
 * Platinum has one more id below MON_DATA_NICKNAME (D/P 116, Pt 117), so every id from
 * MON_DATA_NICKNAME up is one higher than in D/P; Pt-only ids (MET/EGG_LOCATION_PTHGSS, UNUSED_*) are left alone.
 * Values copied from include/constants/pokemon.h (the D/P numbering). Include after constants/pokemon.h. */

#undef MON_DATA_NICKNAME
#define MON_DATA_NICKNAME                        116
#undef MON_DATA_NICKNAME_STRING
#define MON_DATA_NICKNAME_STRING                 118
#undef MON_DATA_NICKNAME_STRING_AND_FLAG
#define MON_DATA_NICKNAME_STRING_AND_FLAG        119
#undef MON_DATA_MET_GAME
#define MON_DATA_MET_GAME                        121
#undef MON_DATA_SUPER_COOL_RIBBON
#define MON_DATA_SUPER_COOL_RIBBON               122
#undef MON_DATA_SUPER_COOL_RIBBON_GREAT
#define MON_DATA_SUPER_COOL_RIBBON_GREAT         123
#undef MON_DATA_SUPER_COOL_RIBBON_ULTRA
#define MON_DATA_SUPER_COOL_RIBBON_ULTRA         124
#undef MON_DATA_SUPER_COOL_RIBBON_MASTER
#define MON_DATA_SUPER_COOL_RIBBON_MASTER        125
#undef MON_DATA_SUPER_BEAUTY_RIBBON
#define MON_DATA_SUPER_BEAUTY_RIBBON             126
#undef MON_DATA_SUPER_BEAUTY_RIBBON_GREAT
#define MON_DATA_SUPER_BEAUTY_RIBBON_GREAT       127
#undef MON_DATA_SUPER_BEAUTY_RIBBON_ULTRA
#define MON_DATA_SUPER_BEAUTY_RIBBON_ULTRA       128
#undef MON_DATA_SUPER_BEAUTY_RIBBON_MASTER
#define MON_DATA_SUPER_BEAUTY_RIBBON_MASTER      129
#undef MON_DATA_SUPER_CUTE_RIBBON
#define MON_DATA_SUPER_CUTE_RIBBON               130
#undef MON_DATA_SUPER_CUTE_RIBBON_GREAT
#define MON_DATA_SUPER_CUTE_RIBBON_GREAT         131
#undef MON_DATA_SUPER_CUTE_RIBBON_ULTRA
#define MON_DATA_SUPER_CUTE_RIBBON_ULTRA         132
#undef MON_DATA_SUPER_CUTE_RIBBON_MASTER
#define MON_DATA_SUPER_CUTE_RIBBON_MASTER        133
#undef MON_DATA_SUPER_SMART_RIBBON
#define MON_DATA_SUPER_SMART_RIBBON              134
#undef MON_DATA_SUPER_SMART_RIBBON_GREAT
#define MON_DATA_SUPER_SMART_RIBBON_GREAT        135
#undef MON_DATA_SUPER_SMART_RIBBON_ULTRA
#define MON_DATA_SUPER_SMART_RIBBON_ULTRA        136
#undef MON_DATA_SUPER_SMART_RIBBON_MASTER
#define MON_DATA_SUPER_SMART_RIBBON_MASTER       137
#undef MON_DATA_SUPER_TOUGH_RIBBON
#define MON_DATA_SUPER_TOUGH_RIBBON              138
#undef MON_DATA_SUPER_TOUGH_RIBBON_GREAT
#define MON_DATA_SUPER_TOUGH_RIBBON_GREAT        139
#undef MON_DATA_SUPER_TOUGH_RIBBON_ULTRA
#define MON_DATA_SUPER_TOUGH_RIBBON_ULTRA        140
#undef MON_DATA_SUPER_TOUGH_RIBBON_MASTER
#define MON_DATA_SUPER_TOUGH_RIBBON_MASTER       141
#undef MON_DATA_OT_NAME
#define MON_DATA_OT_NAME                         143
#undef MON_DATA_OT_NAME_STRING
#define MON_DATA_OT_NAME_STRING                  144
#undef MON_DATA_EGG_YEAR
#define MON_DATA_EGG_YEAR                        145
#undef MON_DATA_EGG_MONTH
#define MON_DATA_EGG_MONTH                       146
#undef MON_DATA_EGG_DAY
#define MON_DATA_EGG_DAY                         147
#undef MON_DATA_MET_YEAR
#define MON_DATA_MET_YEAR                        148
#undef MON_DATA_MET_MONTH
#define MON_DATA_MET_MONTH                       149
#undef MON_DATA_MET_DAY
#define MON_DATA_MET_DAY                         150
#undef MON_DATA_EGG_LOCATION
#define MON_DATA_EGG_LOCATION                    151
#undef MON_DATA_MET_LOCATION
#define MON_DATA_MET_LOCATION                    152
#undef MON_DATA_POKERUS
#define MON_DATA_POKERUS                         153
#undef MON_DATA_POKEBALL
#define MON_DATA_POKEBALL                        154
#undef MON_DATA_MET_LEVEL
#define MON_DATA_MET_LEVEL                       155
#undef MON_DATA_OT_GENDER
#define MON_DATA_OT_GENDER                       156
#undef MON_DATA_MET_TERRAIN
#define MON_DATA_MET_TERRAIN                     157
#undef MON_DATA_STATUS
#define MON_DATA_STATUS                          159
#undef MON_DATA_LEVEL
#define MON_DATA_LEVEL                           160
#undef MON_DATA_BALL_CAPSULE_ID
#define MON_DATA_BALL_CAPSULE_ID                 161
#undef MON_DATA_HP
#define MON_DATA_HP                              162
#undef MON_DATA_MAX_HP
#define MON_DATA_MAX_HP                          163
#undef MON_DATA_ATK
#define MON_DATA_ATK                             164
#undef MON_DATA_DEF
#define MON_DATA_DEF                             165
#undef MON_DATA_SPEED
#define MON_DATA_SPEED                           166
#undef MON_DATA_SP_ATK
#define MON_DATA_SP_ATK                          167
#undef MON_DATA_SP_DEF
#define MON_DATA_SP_DEF                          168
#undef MON_DATA_MAIL
#define MON_DATA_MAIL                            169
#undef MON_DATA_BALL_CAPSULE
#define MON_DATA_BALL_CAPSULE                    170
#undef MON_DATA_SPECIES_EXISTS
#define MON_DATA_SPECIES_EXISTS                  171
#undef MON_DATA_SANITY_IS_EGG
#define MON_DATA_SANITY_IS_EGG                   172
#undef MON_DATA_SPECIES_OR_EGG
#define MON_DATA_SPECIES_OR_EGG                  173
#undef MON_DATA_COMBINED_IVS
#define MON_DATA_COMBINED_IVS                    174
#undef MON_DATA_TYPE_1
#define MON_DATA_TYPE_1                          176
#undef MON_DATA_TYPE_2
#define MON_DATA_TYPE_2                          177
#undef MON_DATA_SPECIES_NAME
#define MON_DATA_SPECIES_NAME                    178

#endif // POKEPLATINUM_DP_MON_DATA_H

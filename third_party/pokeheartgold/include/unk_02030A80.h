#ifndef POKEHEARTGOLD_UNK_02030A80_H
#define POKEHEARTGOLD_UNK_02030A80_H

#include "global.h"
#include "mail_message.h"

typedef struct UnkStruct_02030A80_sub1 {
    u16 unk_00;
    u16 unk_02;
} UnkStruct_02030A80_sub1;

typedef struct UnkStruct_02030A80_t {
    u16 unk_00[8];
    u32 id;
    u8 gender;
    u8 month;
    u8 appearance;
    u8 country;
    u8 region;
    u8 version;
    u8 language;
    u8 isEgg : 1;
    u8 form : 7;
    u16 species;
    u8 unk_1E;
    u8 unk_1F;
    union {
        MailMessage unk_20_val1;
        u16 unk_20_val2[40];
    };
    u8 unk_70[12];
    UnkStruct_02030A80_sub1 unk_7C;
} UnkStruct_02030A80;

#endif

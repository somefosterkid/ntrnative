#ifndef POKEHEARTGOLD_FASHION_CASE_TYPES_H
#define POKEHEARTGOLD_FASHION_CASE_TYPES_H

#include "mail_message_types.h"

typedef struct SaveFashionDataSub {
    u8 filler_00[0x40];
    MailMessage mailMessage;
    u8 filler_48[0x2C];
} SaveFashionDataSub; // size=0x74

typedef struct SaveFashionDataSub3FC {
    u8 filler_00[0x98];
} SaveFashionDataSub3FC; // size=0x98

typedef struct FashionCase {
    u32 nonUniqueAccessoryFlags[8];
    u32 uniqueAccessoryFlags[2];
    u32 backdropFlags[6];
} FashionCase;

typedef struct SaveFashionData {      // todo: rename to SaveFashionData
    SaveFashionDataSub unk_000[11];   // 000
    SaveFashionDataSub3FC unk_3FC[5]; // 3FC
    FashionCase fashionCase;          // 7F4
} SaveFashionData;                    // size=0x834

#endif // POKEHEARTGOLD_FASHION_CASE_TYPES_H

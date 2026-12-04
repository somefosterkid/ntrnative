#ifndef POKEHEARTGOLD_FASHION_CASE_TYPES_H
#define POKEHEARTGOLD_FASHION_CASE_TYPES_H

#include "dress_up_photo.h"
#include "mail_message_types.h"

typedef struct FashionCase {
    u32 nonUniqueAccessoryFlags[8];
    u32 uniqueAccessoryFlags[2];
    u32 backdropFlags[6];
} FashionCase;

typedef struct SaveFashionData {
    DressUpPhoto savedPhotos[11];     // 000
    UnkStruct_02029C88 unk_4FC[5];    // 4FC
    FashionCase fashionCase;          // 7F4
} SaveFashionData;                    // size=0x834

#endif // POKEHEARTGOLD_FASHION_CASE_TYPES_H

#ifndef POKEHEARTGOLD_OVERLAY_102_UNK_STRUCT_OV20_021D3980_H
#define POKEHEARTGOLD_OVERLAY_102_UNK_STRUCT_OV20_021D3980_H

#include "global.h"

struct EasyChatApp;
struct EasyChatWordList;
struct Sprite;
struct Ov102App_021E937C;

// sizeof(UnkStruct_ov20_021D3980) == 0x10; also the head of Ov102App_021EB1E0 (the sprite at +0xC)
typedef struct UnkStruct_ov20_021D3980_t {
    struct Ov102App_021E937C *unk_00;
    const struct EasyChatApp *unk_04;
    const struct EasyChatWordList *unk_08;
    struct Sprite *unk_0C;
} UnkStruct_ov20_021D3980;

#endif // POKEHEARTGOLD_OVERLAY_102_UNK_STRUCT_OV20_021D3980_H

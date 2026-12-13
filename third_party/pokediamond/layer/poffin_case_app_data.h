#ifndef LAYER_POFFIN_CASE_APP_DATA_H
#define LAYER_POFFIN_CASE_APP_DATA_H

#include <nitro/types.h>

typedef struct PoffinCaseAppItem {
    u8 caseIndex;
    u8 level;
    u8 type;
    u8 smoothness;
    union {
        struct {
            u8 spiciness : 1;
            u8 dryness : 1;
            u8 sweetness : 1;
            u8 bitterness : 1;
            u8 sourness : 1;
            u8 isListed : 1;
            u8 deleted : 1;
            u8 alwaysTrue : 1;
        };
        u8 flavors;
    };
    u8 index;
    u8 next;
    u8 prev;
} PoffinCaseAppItem;

/* D/P layout, proven from sub_02087D00 (Heap_Alloc 0xCF<<2 = 0x33C = 0x1C + 100 * 8; stores at +8 +C +10 +14 +18; items from +1C)
   and the ov65 users. */
struct PoffinCaseAppData {
    /* 0x00 */ u8 poffinCount;
    /* 0x01 */ u8 selectedPoffin;
    /* 0x02 */ u8 poffinRemoved;
    /* 0x03 */ u8 flavorFilter;
    /* 0x04 */ u16 listPos;
    /* 0x06 */ u16 cursorPos;
    /* 0x08 */ struct PoffinCase *poffinCase;
    /* 0x0C */ struct TrainerInfo *trainerInfo;
    /* 0x10 */ struct Party *party;
    /* 0x14 */ struct Bag *bag;
    /* 0x18 */ struct Options *options;
    /* 0x1C */ PoffinCaseAppItem poffins[100];
};

#endif // LAYER_POFFIN_CASE_APP_DATA_H

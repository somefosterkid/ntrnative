#ifndef POKEHEARTGOLD_OVERLAY_45_UNK_STRUCT_OV66_02230C90_H
#define POKEHEARTGOLD_OVERLAY_45_UNK_STRUCT_OV66_02230C90_H

#include "global.h"

#include "overlay_45_unk_struct_ov66_0222e294.h"

struct ApplicationManager;
struct SaveData;

// Wi-Fi Plaza minigame launch argument (the 0x3A heap id and the plaza system pointer at +0x3C are read by the
// overlay 45 launcher stubs).
typedef struct UnkStruct_ov66_02230C90_t {
    struct ApplicationManager *appMan;
    void *unk_04[13];
    u8 unk_38;
    u8 unk_39;
    u16 heapID;
    WiFiPlazaSystem *unk_3C;
    struct SaveData *saveData;
    s64 *unk_44;
} UnkStruct_ov66_02230C90_t;

typedef UnkStruct_ov66_02230C90_t UnkStruct_ov66_02230C90;

#endif // POKEHEARTGOLD_OVERLAY_45_UNK_STRUCT_OV66_02230C90_H

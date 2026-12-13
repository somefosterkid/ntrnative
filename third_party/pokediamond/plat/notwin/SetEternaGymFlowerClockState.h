/* the Eterna Gym flower clock menu context (0x110 bytes, Heap_Alloc'd by SetEternaGymFlowerClockState); one shared header for every ov06 function that uses it */
#ifndef DP_NOTWIN_SETETERNAGYMFLOWERCLOCKSTATE_H
#define DP_NOTWIN_SETETERNAGYMFLOWERCLOCKSTATE_H

#include "field/field_system.h"

#include "bg_window.h"
#include "list_menu.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"

#define ETERNA_GYM_FLOWER_CLOCK_NUM_STRINGS 12
#define ETERNA_GYM_FLOWER_CLOCK_NUM_ENTRIES 16

typedef struct EternaGymFlowerClockEntry {
    String *text;
    s32 value;
} EternaGymFlowerClockEntry;

typedef struct EternaGymFlowerClock {
    /* 0x00 */ FieldSystem *fieldSystem;
    /* 0x04 */ Window listWindow;
    /* 0x14 */ Window msgWindow;
    /* 0x24 */ String *strings[ETERNA_GYM_FLOWER_CLOCK_NUM_STRINGS];
    /* 0x54 */ MessageLoader *msgLoader;
    /* 0x58 */ StringTemplate *template;
    /* 0x5C */ u8 unk_5C;
    /* 0x5D */ s8 unk_5D;
    /* 0x5E */ u8 numEntries;
    /* 0x5F */ u8 unk_5F[9];
    /* 0x68 */ ListMenuTemplate listTemplate;
    /* 0x88 */ ListMenu *listMenu;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ EternaGymFlowerClockEntry entries[ETERNA_GYM_FLOWER_CLOCK_NUM_ENTRIES];
} EternaGymFlowerClock;

#endif /* DP_NOTWIN_SETETERNAGYMFLOWERCLOCKSTATE_H */

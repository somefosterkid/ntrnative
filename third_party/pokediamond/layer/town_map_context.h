#ifndef LAYER_TOWN_MAP_CONTEXT_H
#define LAYER_TOWN_MAP_CONTEXT_H

#include <nitro/types.h>

/* cl5: ONE definition of the field-side Town Map context (D/P allocs it at 0x140 in field_move.c / scrcmd.c and fills it in
 * TownMapContext_Init = TownMapContext_Init, unk_0205F7A0); the 0x140-byte struct is Platinum's TownMapContext, byte for byte.
 * The app's own data is struct TownMapAppData (layer/town_map_app_data.h, 0xE4 in D/P). */
#define TOWN_MAP_HISTORY_LENGTH_LAYER 5
#define NUM_FLY_LOCATIONS_LAYER       20

typedef struct TownMapLocationHistoryEntry {
    int x;
    int z;
    u16 faceDirection;
    u16 isSet;
} TownMapLocationHistoryEntry;

typedef struct TownMapLocationDescCheckResults {
    u8 areaDescHasCheck : 2;
    u8 areaDescCheckResult : 2;
    u8 landmarkDescHasCheck : 2;
    u8 landmarkCheckResult : 2;
} TownMapLocationDescCheckResults;

typedef struct TownMapContext {
    /* 0x000 */ int playerX;
    /* 0x004 */ int playerZ;
    /* 0x008 */ u8 padding_08[4];
    /* 0x00C */ int trainerGender;
    /* 0x010 */ BOOL flyLocationSelected;
    /* 0x014 */ int flyLocationX;
    /* 0x018 */ int flyLocationZ;
    /* 0x01C */ int flyLocationMapHeader; /* enum MapHeaderID in Platinum's header */
    /* 0x020 */ TownMapLocationHistoryEntry locationHistory[TOWN_MAP_HISTORY_LENGTH_LAYER];
    /* 0x05C */ TownMapLocationDescCheckResults descCheckResults[200];
    /* 0x124 */ u8 unlockedFlyLocations[NUM_FLY_LOCATIONS_LAYER + 1];
    /* 0x139 */ u8 townMapMode;
    /* 0x13A */ u8 numDescChecks;
    /* 0x13B */ u8 padding_13B;
    /* 0x13C */ u16 unlockedHiddenLocations;
} TownMapContext;

#endif // LAYER_TOWN_MAP_CONTEXT_H

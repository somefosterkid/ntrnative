#include "main_menu/ov97_02235D18.h"

#include <nitro.h>

#include "constants/versions.h"

#include "main_menu/gba_save.h"

typedef struct GBANameLengths {
    u8 playerNameLength;
    u8 trainerNameLength;
    u8 pokemonNameLength1;
    u8 pokemonNameLength2;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    u8 unk_10;
} GBANameLengths;

typedef struct GBAPkmnGameHeader_sub2 {
    u32 unk_00_0 : 1;
    u32 unk_00_1 : 1;
    u32 unk_00_2 : 30;
} GBAPkmnGameHeader_sub2;

typedef struct GBAPocketSizes {
    u8 itemsPocketSize;
    u8 keyItemsPocketSize;
    u8 pokeballsPocketSize;
    u8 tmhmPocketSize;
    u8 berriesPocketSize;
    u8 itemsPCSize;
} GBAPocketSizes;

/*
 * Holds information about GBA Pokemon games (specifically Emerald and FR/LG)
 * ROM and save structures, stored in bytes 0x100-0x1FB of the ROM.
 *
 * The offsets are relative to the save block that holds the information,
 * as indicated after the member declaration for convenience.
 *
 * Member names mostly taken from pokeemerald.
 */
typedef struct GBAPkmnGameHeader {
    u32 version;
    u32 language;
    u8 gameName[32];
    const void *monFrontPics;
    const void *monBackPics;
    const void *monNormalPalettes;
    const void *monShinyPalettes;
    u8 *const *monIcons;
    const u8 *monIconPaletteIds;
    const void *monIconPalettes;
    const u8 **speciesNames;
    const u8 **moveNames;
    const void *decorations;
    u32 flagsOffset; // Save block 1
    u32 varsOffset; // Save block 1
    u32 pokedexOffset; // Save block 2
    u32 seen1Offset; // Save block 1
    u32 seen2Offset; // Save block 1
    u32 pokedexVar;
    u32 pokedexFlag;
    u32 mysteryEventFlag;
    u32 pokedexCount;
    GBANameLengths nameLengths;
    u32 saveBlock2Size;
    u32 saveBlock1Size;
    u32 partyCountOffset; // Save block 1
    u32 partyOffset; // Save block 1
    u32 warpFlagsOffset; // Save block 2
    u32 trainerIDOffset; // Save block 2
    u32 playerNameOffset; // Save block 2
    u32 playerGenderOffset; // Save block 2
    u32 frontierStatusOffset; // Save block 2
    u32 frontierStatusOffset2; // Save block 2
    u32 externalEventFlagsOffset; // Save block 1
    u32 externalEventDataOffset; // Save block 1
    GBAPkmnGameHeader_sub2 unk_B8;
    const void *speciesInfo;
    const u8 **abilityNames;
    const u8 **abilityDescriptions;
    const void *items;
    const void *moves;
    const void *ballGraphics;
    const void *ballPalettes;
    u32 gcnLinkFlagsOffset; // Save block 2
    u32 gameClearFlag;
    u32 ribbonFlag;
    GBAPocketSizes pocketSizes;
    u32 pcItemsOffset; // Save block 1
    u32 giftRibbonsOffset; // Save block 1
    u32 enigmaBerryOffset; // Save block 1
    u32 enigmaBerrySize;
    // The equivalent struct on the GBA games has eight extra bytes, which are never set to interesting values (and never read by Platinum):
    // const u8 *moveDescriptions; // always NULL
    // u32 unk_100; // 0x00000000 in Emerald, 0xFFFFFFFF in FR/LG
} GBAPkmnGameHeader;

typedef struct {
    u32 agbGameCodeReversed;
    u8 gameSet;
    u8 gameType;
    u16 language;
} GBAPokemonCartInfo;

typedef struct {
    u8 unk_00[4084];
    u16 unk_FF4; // GBASectorID
    u16 unk_FF6;
    u32 unk_FF8;
    u32 unk_FFC;
} UnkStruct_ov97_02235F4C;

int ov97_02235DC8(const GBAPokemonCartInfo *cartInfo, int param1);
u16 ov97_02235FFC(void *param0, int *param1, u32 *param2);
u32 ov97_02236244(struct CTRDGTaskInfo_tag *param0);
extern GBAPkmnGameHeader sGBAPokemonGameHeader;
extern const GBAPokemonCartInfo sGBAPokemonCartInfo[30];
extern u8 Unk_ov97_0223EC04[0xa0 - 4];
extern const GBAPokemonCartInfo *sLoadedGBACartInfo;
extern int Unk_ov97_0223F438;
extern u32 Unk_ov97_0223F448;
extern GBASaveSlot *sGBASaveSlot;
extern int Unk_ov97_0223F43C; // GBASectorID
extern int Unk_ov97_0223F444;

BOOL ov97_02235D18();

int ov97_02235D2C(GBASaveSlot *saveSlot);

void ResetLoadedGBACartInfo(void);

int GBACart_GetAGBGameType();

int GBACart_GetLanguage();

int ov97_02235DC8(const GBAPokemonCartInfo *cartInfo, int param1);

u16 ov97_02235E7C(u32 *param0, u16 param1);

void ov97_02235EAC(int param0, void *param1);

u16 GetGBASectorSize(int gbaSectorID);

void *GetGBASaveSectorById(int gbaSectorID);

u16 ov97_02235F4C(int param0, void *param1, u32 *param2);

u16 ov97_02235FFC(void *param0, int *param1, u32 *param2)
{
    u16 v0, v1;
    u32 v2, v3;

    v0 = ov97_02235F4C(0, param0, &v2);
    v1 = ov97_02235F4C(1, param0, &v3);

    if ((v0 == 0x1) && (v1 == 0x1)) {
        if (((v2 == 0xffffffff) && (v3 == 0x0)) || ((v2 == 0x0) && (v3 == 0xffffffff))) {
            if ((v2 + 1) < (v3 + 1)) {
                *param2 = v3;
                *param1 = 1;
            } else {
                *param2 = v2;
                *param1 = 0;
            }
        } else {
            if (v2 < v3) {
                *param2 = v3;
                *param1 = 1;
            } else {
                *param2 = v2;
                *param1 = 0;
            }
        }

        return 0x1;
    }

    if ((v0 == 0x1) && (v1 != 0x1)) {
        *param2 = v2;

        if (v1 == 0xff) {
            *param1 = 0;
            return 0xff;
        } else {
            *param1 = 0;
            return 0x1;
        }
    }

    if ((v1 == 0x1) && (v0 != 0x1)) {
        *param2 = v3;

        if (v0 == 0xff) {
            *param1 = 1;
            return 0xff;
        } else {
            *param1 = 1;
            return 0x1;
        }
    }

    if ((v0 == 0x0) && (v1 == 0x0)) {
        *param2 = 0;
        *param1 = 0;

        return 0x0;
    }

    *param2 = 0;
    *param1 = 0;

    return 0x2;
}

extern int Unk_ov97_0223F438;
extern u32 Unk_ov97_0223F448;

int ov97_022360D8();

extern int Unk_ov97_0223EC00;
extern int Unk_ov97_0223F44C;

void ov97_022361B0(int gbaSectorID);

u32 ov97_02236244(struct CTRDGTaskInfo_tag *param0);

BOOL ov97_02236280();

int ov97_022362C8();

int ov97_02236308(void);

GBAPokemonStorage *GetGBAPokemonStorage(void);

GBASaveBlock2 *GetGBASaveBlock2(void);

extern const GBAPokemonCartInfo sGBAPokemonCartInfo[30];

extern u8 Unk_ov97_0223EC04[156];

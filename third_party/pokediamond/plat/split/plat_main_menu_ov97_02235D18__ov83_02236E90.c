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

void ResetLoadedGBACartInfo(void)
{
    sLoadedGBACartInfo = NULL;
}

int GBACart_GetAGBGameType()
{
    return sLoadedGBACartInfo->gameType;
}

int GBACart_GetLanguage()
{
    return sLoadedGBACartInfo->language;
}

int ov97_02235DC8(const GBAPokemonCartInfo *cartInfo, int param1)
{
    u32 agbGameCode;

    sLoadedGBACartInfo = NULL;

    if (!CTRDG_IsAgbCartridge()) {
        return 1;
    }

    agbGameCode = CTRDG_GetAgbGameCode();
    {
        int i;

        for (i = 0; i < param1; i++) {
            if (cartInfo[i].agbGameCodeReversed == agbGameCode) {
                sLoadedGBACartInfo = cartInfo + i;
                break;
            }
        }

        if (sLoadedGBACartInfo == NULL) {
            return 2;
        }
    }

    CTRDG_Enable(TRUE);

    {
        u32 v2[0xc0 / 4];
        u8 *v3 = (u8 *)&(v2[0]);

        CTRDG_CpuCopy32((void *)0x8000000, (void *)&(v2[0]), 0xc0);

        {
            int v4;

            for (v4 = 0; v4 < sizeof(Unk_ov97_0223EC04); v4++) {
                if (Unk_ov97_0223EC04[v4] != v3[4 + v4]) {
                    return 4;
                }
            }
        }

        {
            int v5;
            u8 v6 = 0;

            for (v5 = 0xa0; v5 <= 0xbc; v5++) {
                v6 += v3[v5];
            }

            v6 = (u8)(-(v6 + 0x19));

            if (v3[0xbd] != v6) {
                return 4;
            }
        }
    }

    return 0;
}

u16 ov97_02235E7C(u32 *param0, u16 param1)
{
    u16 v0;
    u32 v1 = 0;

    for (v0 = 0; v0 < (param1 / 4); v0++) {
        v1 += *param0;
        param0++;
    }

    return (u16)(((v1 >> 16) & 0xffff) + (v1 & 0xffff));
}

void ov97_02235EAC(int param0, void *param1)
{
    CTRDG_ReadAgbFlash((u16)param0, 0, param1, 0x1000);
}

u16 GetGBASectorSize(int gbaSectorID);

void *GetGBASaveSectorById(int gbaSectorID);

u16 ov97_02235F4C(int param0, void *param1, u32 *param2);

u16 ov97_02235FFC(void *param0, int *param1, u32 *param2);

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

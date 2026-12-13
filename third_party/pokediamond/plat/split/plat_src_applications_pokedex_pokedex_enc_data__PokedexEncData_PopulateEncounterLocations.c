#include <nitro.h>

#include "applications/pokedex/pokedex_enc_data.h"

#include "graphics.h"
#include "heap.h"

// D/P zukan_enc narc (Platinum: ZUKAN_ENC_PLATINUM) and its member layout: 4 + 495 * category
#ifdef DIAMOND
#define NARC_ZUKAN_ENC 0x8b
#else
#define NARC_ZUKAN_ENC 0x8c
#endif

#define ZUKAN_ENC_CATEGORY_STRIDE 495

void PokedexEncData_PopulateEncounterLocations(EncounterLocations *encounterLocations, int species, int encounterCategory, enum HeapID heapID)
{
    int fileIndex;
    u32 fileSize;

    switch (encounterCategory) {
    case PEFC_DUNGEONMORNING:
        fileIndex = 4;
        break;
    case PEFC_DUNGEONDAY:
        fileIndex = 4 + ZUKAN_ENC_CATEGORY_STRIDE;
        break;
    case PEFC_DUNGEONNIGHT:
        fileIndex = 4 + ZUKAN_ENC_CATEGORY_STRIDE * 2;
        break;
    case PEFC_DUNGEONSPECIAL:
        fileIndex = 4 + ZUKAN_ENC_CATEGORY_STRIDE * 3;
        break;
    case PEFC_DUNGEONSPECIALNATDEX:
        fileIndex = 4 + ZUKAN_ENC_CATEGORY_STRIDE * 4;
        break;
    case PEFC_FIELDMORNING:
        fileIndex = 4 + ZUKAN_ENC_CATEGORY_STRIDE * 5;
        break;
    case PEFC_FIELDDAY:
        fileIndex = 4 + ZUKAN_ENC_CATEGORY_STRIDE * 6;
        break;
    case PEFC_FIELDNIGHT:
        fileIndex = 4 + ZUKAN_ENC_CATEGORY_STRIDE * 7;
        break;
    case PEFC_FIELDSPECIAL:
        fileIndex = 4 + ZUKAN_ENC_CATEGORY_STRIDE * 8;
        break;
    case PEFC_FIELDSPECIALNATDEX:
        fileIndex = 4 + ZUKAN_ENC_CATEGORY_STRIDE * 9;
        break;
    }

    encounterLocations->locations = LoadMemberFromNARC_OutFileSize(NARC_ZUKAN_ENC, fileIndex + species, FALSE, heapID, FALSE, &fileSize);
    encounterLocations->numLocations = fileSize / sizeof(int);
}

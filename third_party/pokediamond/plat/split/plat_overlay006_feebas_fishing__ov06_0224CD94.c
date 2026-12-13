#include "overlay006/feebas_fishing.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"

#include "heap.h"
#include "inlines.h"
#include "map_matrix.h"
#include "narc.h"
#include "player_move.h"
#include "record_mixed_rng.h"

// Calculates if the player is facing a Feebas tile, but exits early 50% of the time
// to simulate Feebas having a 50% encounter rate.
BOOL PlayerAvatar_IsFacingFeebasTile(FieldSystem *fieldSystem);

void LoadFeebasLevelRange(u8 *maxLevel, u8 *minLevel)
{
    (*maxLevel) = 20;
    (*minLevel) = 10;
}

// I guess they didn't want to hardcode this...for some reason...
void LoadFeebasFromNARC(int *species)
{
    int *narcData = NARC_AllocAtEndAndReadWholeMemberByIndexPair(NARC_INDEX_ARC__ENCDATA_EX, 0, HEAP_ID_FIELD1);
    (*species) = (*narcData);

    Heap_Free(narcData);
}

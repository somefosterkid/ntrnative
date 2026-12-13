/* TVSegment_IsEligible_GTSMaster: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "constants/heap.h"
#include "field/field_system.h"
#include "generated/items.h"
#include "struct_defs/tv.h"

BOOL TVSegment_IsEligible_GTSMaster(FieldSystem *fieldSystem, TVEpisode *episode)
{
    return Bag_CanRemoveItem(SaveData_GetBag(fieldSystem->saveData), ITEM_EXPLORER_KIT, 1, HEAP_ID_FIELD3);
}

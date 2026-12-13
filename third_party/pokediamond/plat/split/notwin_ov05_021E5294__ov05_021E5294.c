#include <nitro.h>
#include <nnsys.h>

#include "overlay005/field_effect_manager.h"

#include "heap.h"

u32 ov05_021E4C30(const FieldEffectManager *fieldEffMan);

void ov05_021E5294(FieldEffectManager *fieldEffMan, NNSFndAllocator *allocator)
{
    HeapExp_FndInitAllocator(allocator, ov05_021E4C30(fieldEffMan), 32);
}

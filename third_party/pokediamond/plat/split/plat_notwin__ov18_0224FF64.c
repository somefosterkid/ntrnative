/* ov18_0224FF64: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+prune), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "overlay005/map_prop.h"
#include "struct_decls/map_object.h"

#include "../notwin/ov18_0224FF64.h"

void ov18_0224FF64(UnkStruct_ov18_0224FF64_1 *arg0, UnkStruct_ov18_0224FF64 *arg1)
{
  if (arg1->unk_10 != 0)
  {
    MapObject_SetLocalID((MapObject *) MapPropManager_GetLoadedPropSafely(arg0->unk_A0, arg1->unk_00), 0U);
  }
}

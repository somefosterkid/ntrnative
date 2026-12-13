/* sub_0205C8E0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d_object.h"

s32 MapObject_GetXCoord(Easy3DObject *);
BOOL MapObject_GetZCoord(const Easy3DObject *obj);

s32 sub_0205C8E0(Easy3DObject *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 temp_r0;
  temp_r0 = MapObject_GetZCoord(arg0);
  if (temp_r0 == arg3)
  {
    temp_r0 = MapObject_GetXCoord(arg0);
    if ((arg2 < temp_r0) && (arg2 >= ((s32) (temp_r0 - arg1))))
    {
      return temp_r0 - arg2;
    }
  }
  temp_r0 = 1;
  return -temp_r0;
}

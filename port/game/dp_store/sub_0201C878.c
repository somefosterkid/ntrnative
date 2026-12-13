/* sub_0201C878: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hv1), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/fx/fx.h"

BOOL sub_0201C878(VecFx32 point, VecFx32 trianglePoint0, VecFx32 trianglePoint1, VecFx32 trianglePoint2)
{
    fx32 w0, w1, w2, area;
    w0 = (fx32)(((fx64)(trianglePoint0.z) * (trianglePoint1.x - point.x) + 0x800LL) >> 12) + ((fx32)(((fx64)(trianglePoint1.z) * (point.x - trianglePoint0.x) + 0x800LL) >> 12) + (fx32)(((fx64)(point.z) * (trianglePoint0.x - trianglePoint1.x) + 0x800LL) >> 12));
    w1 = (fx32)(((fx64)(trianglePoint1.z) * (trianglePoint2.x - point.x) + 0x800LL) >> 12) + ((fx32)(((fx64)(trianglePoint2.z) * (point.x - trianglePoint1.x) + 0x800LL) >> 12) + (fx32)(((fx64)(point.z) * (trianglePoint1.x - trianglePoint2.x) + 0x800LL) >> 12));
    w2 = (fx32)(((fx64)(trianglePoint2.z) * (trianglePoint0.x - point.x) + 0x800LL) >> 12) + ((fx32)(((fx64)(trianglePoint0.z) * (point.x - trianglePoint2.x) + 0x800LL) >> 12) + (fx32)(((fx64)(point.z) * (trianglePoint2.x - trianglePoint0.x) + 0x800LL) >> 12));
    area = (fx32)(((fx64)(trianglePoint1.z) * (trianglePoint2.x - trianglePoint0.x) + 0x800LL) >> 12) + ((fx32)(((fx64)(trianglePoint2.z) * (trianglePoint0.x - trianglePoint1.x) + 0x800LL) >> 12) + (fx32)(((fx64)(trianglePoint0.z) * (trianglePoint1.x - trianglePoint2.x) + 0x800LL) >> 12));

    return area >= 0 && w0 >= 0 && w1 >= 0 && w2 >= 0;
}

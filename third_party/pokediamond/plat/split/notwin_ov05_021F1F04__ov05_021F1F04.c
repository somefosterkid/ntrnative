#include <nitro.h>

#include "overlay005/ov5_021ECE40.h"
#include "overlay005/struct_ov5_021ED0A4.h"

#include "map_object.h"

extern const int ov05_021F8B90[];
extern const int ov05_021F8B88[];
void ov05_021F2160(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov05_021F1F04(UnkStruct_ov5_021ED0A4 *param0, const MapObjectManager *param1, int param2, int param3, int param4, int param5, const int *param6)
{
    param0->unk_104 = param1;

    ov5_021EDDAC(param0, param2);
    ov5_021EE320(param0, param2, 10);
    ov5_021ED224(param0, 8, 4, 8, 4, param4, param5);
    ov05_021F2160(param0, param2);
    ov5_021ED4E4(param0, param6, ov05_021F8B90, ov05_021F8B88);
}

#include "global.h"
#include "overlay_40_unk_struct_0208_c06_c.h"

void ov40_0222BF80(UnkStruct_0208C06C *, u32);

void ov40_02230944(UnkStruct_0208C06C *);

void ov40_02241C10(u32 param_1, s32 param_2, UnkStruct_0208C06C *param_3);

void ov40_02241C10(u32 param_1, s32 param_2, UnkStruct_0208C06C *param_3) {
    if (param_2 == 0) {
        switch (param_1) {
        case 0:
            ov40_02230944(param_3);
            ov40_0222BF80(param_3, 9);
            return;
        case 1:
            ov40_02230944(param_3);
            ov40_0222BF80(param_3, 10);
            return;
        case 2:
            ov40_02230944(param_3);
            ov40_0222BF80(param_3, 0xc);
            return;
        case 3:
            ov40_02230944(param_3);
            ov40_0222BF80(param_3, 0xb);
        }
    }
    return;
}

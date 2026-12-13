/* ov63_021D9F38: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "camera.h"
#include "nitro/fx/fx.h"

#include "../notwin/ov63_021D9F38.h"

extern VecFx32 ov63_021DBAD8;
extern VecFx32 ov63_021DBB20;
extern VecFx32 ov63_021DBB14;
extern VecFx32 ov63_021DBAF0;
extern CameraAngle ov63_021DBB80;
extern const CameraAngle ov63_021DBAC8;

void ov63_021D9F38(UnkStruct_ov63_021D9F38 *arg0, s32 arg1)
{
    VecFx32 v0 = { 0, 0, 0 };

    if (arg1 <= 0x4AB) {
        if (Camera_GetFOV(arg0->unk_44) - 0x20 > 0x5C1) {
            Camera_AdjustFOV(-0x20, arg0->unk_44);
        } else {
            Camera_SetFOV(0x5C1, arg0->unk_44);
        }

        v0.z -= 0x2000;
        Camera_Move(&v0, arg0->unk_44);

        if (arg1 == 0x4AB) {
            VecFx32 v1 = ov63_021DBAD8;
            VecFx32 v2;
            CameraAngle v3;

            Camera_InitWithTarget(&v1, 0x29AEC1, &ov63_021DBB80, 0x5C1, 0, 0, arg0->unk_44);
            v2 = ov63_021DBB20;
            Camera_Move(&v2, arg0->unk_44);
            v3 = ov63_021DBAC8;
            Camera_AdjustAngleAroundSelf(&v3, arg0->unk_44);
        }
    } else if (arg1 <= 0x57D) {
        v0.x += 0x1000;
        Camera_Move(&v0, arg0->unk_44);

        if (arg1 == 0x57D) {
            VecFx32 v4 = ov63_021DBB14;
            VecFx32 v5;

            Camera_InitWithTarget(&v4, 0x29AEC1, &ov63_021DBB80, 0x5C1, 0, 0, arg0->unk_44);
            Camera_SetFOV(0x5C1, arg0->unk_44);
            v5 = ov63_021DBAF0;
            Camera_Move(&v5, arg0->unk_44);
        }
    } else {
        if (arg1 >= 0x618) {
            if (Camera_GetFOV(arg0->unk_44) + 0x20 < 0x4000) {
                Camera_AdjustFOV(0x20, arg0->unk_44);
            }
        }

        v0.z += 0x4000;
        Camera_Move(&v0, arg0->unk_44);
    }
}

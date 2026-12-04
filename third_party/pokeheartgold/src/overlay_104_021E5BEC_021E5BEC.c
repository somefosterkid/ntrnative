#include "global.h"
#include "camera.h"
#include "gf_3d_render.h"
#include "overlay_104_ov104_app.h"

struct Camera;

struct CameraAngle;

void Camera_SetStaticPtr(Camera *camera);

void Camera_SetPerspectiveClippingPlane(fx32 near, fx32 far, Camera *camera);

void Camera_Init_FromTargetDistanceAndAngle(VecFx32 *target, fx32 distance, const CameraAngle *angle, u16 perspectiveAngle, u8 perspectiveType, BOOL setReference, Camera *camera);

void Camera_OffsetLookAtPosAndTarget(const VecFx32 *delta, Camera *camera);

extern const u8 ov104_021E5FD0[];

extern const u8 ov104_021E5FDC[];

extern const u8 ov104_021E5FDE[];

extern const u8 ov104_021E5F88[];

extern const u8 ov104_021E5F24[];

extern const u8 ov104_021E5F26[];

void ov104_021E5BEC(ov104_App *data);

void ov104_021E5BEC(ov104_App *data) {
    VecFx32 zero = { 0, 0, 0 };
    u32 idx;
    u32 off14, off3c;

    data->target = zero;
    idx = data->pad_d[0];
    off14 = idx * 0x14;
    off3c = data->flagA * 0x3C;
    Camera_Init_FromTargetDistanceAndAngle(&data->target,
        *(const fx32 *)(ov104_021E5FD0 + off3c + off14),
        (const CameraAngle *)(ov104_021E5FD0 + off3c + off14 + 4),
        *(const u16 *)(ov104_021E5FDE + off3c + off14),
        ov104_021E5FDC[off3c + off14],
        1,
        data->camera);
    Camera_OffsetLookAtPosAndTarget((const VecFx32 *)(ov104_021E5F88 + data->flagA * 0x24 + idx * 0xC), data->camera);
    Camera_SetPerspectiveClippingPlane(
        (fx32)(*(const u16 *)(ov104_021E5F24 + data->flagA * 0xC + idx * 4) << 12),
        (fx32)(*(const u16 *)(ov104_021E5F26 + data->flagA * 0xC + idx * 4) << 12),
        data->camera);
    Camera_SetStaticPtr(data->camera);
}

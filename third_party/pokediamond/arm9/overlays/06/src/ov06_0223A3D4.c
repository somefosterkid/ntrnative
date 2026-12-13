#include "global.h"

#include "fx.h"

/* Platinum easy3d_object.h (Easy3DAnim is not in the D/P layer yet; the callee is the shared Platinum piece) */
typedef struct Easy3DAnim Easy3DAnim;
void Easy3DAnim_UpdateLooped(Easy3DAnim *anim, fx32 frameDelta);

void ov06_0223A3D4(Easy3DAnim *anim, fx32 frameDelta);

void ov06_0223A3D4(Easy3DAnim *anim, fx32 frameDelta) {
    Easy3DAnim_UpdateLooped(anim, frameDelta);
}

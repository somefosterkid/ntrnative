/* Trade3DScene_DestroyCamera: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "camera.h"

void Trade3DScene_DestroyCamera(Camera **arg0) {
    Camera_Delete(*arg0);
}

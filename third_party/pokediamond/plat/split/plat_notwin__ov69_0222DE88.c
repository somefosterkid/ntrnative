/* HallOfFame_DeleteCamera: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "camera.h"

#include "../notwin/ov69_0222DDFC.h"

void HallOfFame_DeleteCamera(UnkStruct_ov69_0222DE88 *arg0) {
    Camera_Delete(arg0->unk_1B1C);
}

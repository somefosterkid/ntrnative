/* ov05_021DBDEC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "camera.h"

#include "../notwin/ov05_021DBD84.h"

s32 Camera_UnsetStaticPtr(void);

void ov05_021DBDEC(UnkStruct_ov05_021DBDEC *arg0) {
    Camera_UnsetStaticPtr();
    Camera_DeleteHistory(arg0->unk_20);
    Camera_Delete(arg0->unk_20);
}

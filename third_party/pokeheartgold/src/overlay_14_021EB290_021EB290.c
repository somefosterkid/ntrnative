#include "global.h"
#include "msgdata.h"
#include "overlay_14_box_funcs.h"

enum {
    BOX2SEQ_SUBPROC_MAIN = 10,
};

#if defined(SDK_PORT) || defined(NONMATCHING)
const Box2SubProc ov14_021F7D50[3] = {
    { ov14_021E89B8, ov14_021E8A7C, 0x0F },
    { ov14_021E8ACC, ov14_021E8B1C, 0x11 },
    { ov14_021E8B3C, ov14_021E8B80, 0x10 },
};
#endif

int ov14_021EB290(UnkStruct_ov14_boxapp *app) {
    ov14_021F7D50[app->unk_1E[0]].call(app);
    return BOX2SEQ_SUBPROC_MAIN;
}

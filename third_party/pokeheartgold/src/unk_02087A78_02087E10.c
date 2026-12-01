#include "global.h"
struct UnkStruct_0208C06C;
#include "overlay_manager.h"
#include "save_vars_flags.h"
#include "sys_flags.h"
#include "overlay_40_unk_struct_0208_c06_c.h"

extern const OverlayManagerTemplate *const _02110594[];

const OverlayManagerTemplate *sub_02087E10(int dir);

BOOL sub_02087E1C(struct UnkStruct_0208C06C *arg0);

const OverlayManagerTemplate *sub_02087E10(int dir) {
    return _02110594[dir];
}

BOOL sub_02087E1C(UnkStruct_0208C06C *arg0) {
    return Save_VarsFlags_FlypointFlagAction(Save_VarsFlags_Get(arg0->saveData), 2U, 0x1BU);
}

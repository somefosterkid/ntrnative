#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem.h"
#include "obj_char_transfer.h"
#include "options.h"
#include "palette.h"
#include "pm_string.h"
#include "sprite.h"
#include "sprite_system.h"
#include "touchscreen.h"
#include "unk_0203A3B0.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "unk_struct_02089688.h"
#include "touch_hitbox_controller.h"

struct OverlayManager;
struct TextOBJ;
struct TouchHitboxController;
struct UnkStruct_02012744_t;
extern WMLinkLevel DWC_GetLinkLevel(void);
typedef BOOL (*OverlayFunc)(OverlayManager *appMan, int *state);
void *OverlayManager_GetData(OverlayManager *appMan);
BOOL sub_02085BEC(UnkStruct_02089688 *param0);

int sub_0208524C(OverlayManager *appMan, int *param1);

int sub_0208524C(OverlayManager *appMan, int *param1) {
    BOOL v0;
    UnkStruct_02089688 *v1 = OverlayManager_GetData(appMan);
    v0 = sub_02085BEC(v1);

    if (v1->unk_3B8.unk_30 != 0) {
        sub_0203A930(WM_LINK_LEVEL_3 - DWC_GetLinkLevel());
    }

    return v0 ? 1 : 0;
}

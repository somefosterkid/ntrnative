#include "overlay117/ov117_02266498.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "overlay114/ov114_0225C700.h"
#include "overlay114/struct_ov114_0225D678_decl.h"
#include "overlay114/struct_ov114_0225E854_decl.h"
#include "overlay117/struct_ov117_022605C0.h"

#include "overlay_manager.h"
#include "screen_fade.h"

typedef struct {
    UnkStruct_ov117_022605C0 *unk_00;
    UnkStruct_ov114_0225D678 *unk_04;
    UnkStruct_ov114_0225E854 *unk_08;
} UnkStruct_ov117_02266498;

int ov117_02266498(ApplicationManager *appMan, int *param1);

int ov117_022664BC(ApplicationManager *appMan, int *param1);

int ov117_022665E8(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov117_02266498 *v0 = ApplicationManager_Data(appMan);
    ApplicationManager_FreeData(appMan);

    return 1;
}

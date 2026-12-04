#include "global.h"
#include "sprite.h"

#include "bg_window.h"
#include "filesystem.h"
#include "obj_char_transfer.h"
#include "obj_pltt_transfer.h"
#include "touchscreen.h"
#include "touch_hitbox_controller.h"
#include "overlay_41_unk_struct_ov22_02259d2c.h"
#include "overlay_41_unk_struct_ov22_0225_a0_e4.h"

struct FontOAM;

struct PokemonSpriteManager;

struct ResourceCollection;

struct SoftwareSpriteChars;

struct SoftwareSpriteManager;

struct SoftwareSpritePalette;

struct TouchScreenActions;

struct UnkStruct_02012744_t;


typedef struct PokemonSpriteManager PokemonSpriteManager;

typedef struct ResourceCollection ResourceCollection;

typedef struct SoftwareSpriteChars SoftwareSpriteChars;

typedef struct SoftwareSpritePalette SoftwareSpritePalette;

typedef struct SoftwareSpriteManager SoftwareSpriteManager;

void ov41_0224A1A8(UnkStruct_ov22_02259C58 *param0);

void ov41_0224A1C0(UnkStruct_ov22_0225A154 *param0);

void ov41_02246388(UnkStruct_ov22_0225A0E4 *param0, int param1);

void ov41_0224639C(UnkStruct_ov22_0225A0E4 *param0, int param1);

void sub_020135AC(struct UnkStruct_02012744_t *param0);

void ov41_0224A3E4(UnkStruct_ov22_02259D2C *param0, UnkStruct_ov22_0225A0E4 *param1);

void ov41_0224A3E4(UnkStruct_ov22_02259D2C *param0, UnkStruct_ov22_0225A0E4 *param1) {
    int v0;

    for (v0 = 0; v0 < 5; v0++) {
        ov41_02246388(param1, v0);
        ov41_0224639C(param1, v0);
        ObjCharTransfer_ResetTransferTasksByResID(v0);
    }

    ObjPlttTransfer_FreeTaskByID(0);
    ObjPlttTransfer_FreeTaskByID(1);

    for (v0 = 0; v0 < 4; v0++) {
        ov41_0224A1A8(&param0->unk_00[v0]);
    }

    sub_02021B5C(&param0->unk_40.unk_14);
    ov41_0224A1C0(&param0->unk_40);
    sub_020135AC(param0->unk_64);
    TouchHitboxController_Destroy(param0->unk_68);

    param0->unk_68 = 0L;
}

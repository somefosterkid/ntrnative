#include "global.h"

#include "constants/heap.h"

#include "pokeathlon/pokeathlon.h"

#include "bg_window.h"
#include "player_data.h"
#include "pm_string.h"
#include "sprite.h"
#include "unk_02013534.h"
#include "overlay_96_scene.h"

void ov96_021F8DF4(Ov96Scene *scene, Ov96TextWindow *textWindow, String *param_3, u32 param_4, s32 param_5, s32 param_6, Sprite *param_7, Ov96PlateText *param_8);
void ov96_021F8BC0(Ov96Scene *scene, s32 param_2, Ov96NamePlate *param_3);

void ov96_021F8BC0(Ov96Scene *scene, s32 param_2, Ov96NamePlate *param_3) {
    PlayerProfile *profile;
    String *string;

    profile = PokeathlonCourse_GetPlayerProfileFromData(scene->course, param_2);
    string = PlayerProfile_GetPlayerName_NewString(profile, scene->heapID);
    ov96_021F8DF4(scene, &scene->windows[0], string, 0, -0x38, -0x10, param_3->sprites[0], &param_3->name);
    String_Delete(string);
    return;
}

void ov96_021F8C04(Ov96Scene *param_1, String *param_2, Ov96NamePlate *param_3);

void ov96_021F8C04(Ov96Scene *param_1, String *param_2, Ov96NamePlate *param_3) {
    ov96_021F8DF4(param_1, &param_1->windows[1], param_2, 0, -0x38, 0, param_3->sprites[0], &param_3->label);
    return;
}
void ov96_021F8C88(s32 param_1, s32 param_2, Ov96NamePlate *param_3);

void ov96_021F8C2C(Ov96NamePlate *param_1);

void ov96_021F8C2C(Ov96NamePlate *param_1) {
    ov96_021F8C88(param_1->x, param_1->y, param_1);
    Sprite_SetPaletteOverride(param_1->sprites[0], param_1->player + 2);
    Sprite_SetAnimCtrlSeq(param_1->sprites[1], param_1->pose + 5);
    return;
}

void ov96_021F8C54(s32 param_1, BOOL param_2, Ov96NamePlate *param_3);

void ov96_021F8C54(s32 param_1, BOOL param_2, Ov96NamePlate *param_3) {
    Sprite_SetDrawFlag(param_3->sprites[0], param_2);
    Sprite_SetDrawFlag(param_3->sprites[1], param_2);
    if (param_1 != 0) {
        Sprite_SetDrawFlag(param_3->sprites[2], param_2);
    }
    TextOBJ_SetSpritesDrawFlag(param_3->name.textObj, param_2);
    TextOBJ_SetSpritesDrawFlag(param_3->label.textObj, param_2);
    return;
}

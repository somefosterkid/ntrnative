#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "player_data.h"
#include "pm_string.h"
#include "sprite.h"
#include "unk_02013534.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_panel.h"

void ov96_021F9134(Ov96Panel *, Ov96TextWindow *, String *, u32, s32, s32, Sprite *, Ov96PlateText *);
void ov96_021F8F94(Ov96Panel *panel, PokeathlonCourseData *arg1, s32 arg2);

void ov96_021F8F94(Ov96Panel *panel, PokeathlonCourseData *arg1, s32 arg2) {
    VecFx32 pos;
    s32 i;
#if defined(SDK_PORT) || defined(NONMATCHING)
    Sprite *sprite;
    String *name;
    struct Ov96Obj *obj;
#else
    struct Ov96Obj **sp30;
    Ov96PlateText *sp2C;
    Sprite *sprite;
    String *name;
    struct Ov96Obj **p;
    u8 *row;
    struct Ov96Obj *obj;
#endif
    s32 j;

    i = 0;
    do {
        sprite = ov96_021EB408(panel->spriteMgr, 0, 2, 0x68, 3);
        pos.z = 0;
        pos.x = (i * 64) << 12;
        pos.y = (arg2 + 0x10) << 12;
        Sprite_SetMatrix(sprite, &pos);
        Sprite_SetAnimActiveFlag(sprite, 1);
        Sprite_SetAnimCtrlSeq(sprite, 0);
        Sprite_SetPalIndexRespectVramOffset(sprite, i);
        Sprite_SetDrawPriority(sprite, 2);
        for (j = 0; j < 3; j++) {
            sprite = ov96_021EB408(panel->spriteMgr, 0, 2, 0x68, 4);
            pos.z = 0;
            pos.x = (i * 64 + 8 + j * 16) << 12;
            pos.y = (arg2 + 0x18) << 12;
            Sprite_SetMatrix(sprite, &pos);
            Sprite_SetAnimActiveFlag(sprite, 1);
            Sprite_SetAnimCtrlSeq(sprite, 1);
            Sprite_SetDrawPriority(sprite, 1);
        }
        i++;
    } while (i < 4);
#if defined(SDK_PORT) || defined(NONMATCHING)
    i = 0;
    do {
        obj = ov96_021EB4F4(panel->spriteMgr, 0x68, 3);
        panel->rows[i].objs[0] = obj;
        ov96_021EB52C(obj, 1, 1);
        for (j = 0; j < 3; j++) {
            obj = ov96_021EB4F4(panel->spriteMgr, 0x68, 4);
            panel->rows[i].objs[j + 1] = obj;
            ov96_021EB52C(obj, 1, 1);
        }
        name = PlayerProfile_GetPlayerName_NewString(PokeathlonCourse_GetPlayerProfileFromData(arg1, i), panel->heapID);
        ov96_021F9134(panel, &panel->window, name, 2, 0, -0x10, ov96_021EB5B8(panel->rows[i].objs[0]), &panel->rows[i].name);
        String_Delete(name);
        TextOBJ_SetSpritesDrawFlag(panel->rows[i].name.textObj, 1);
        panel->rows[i].y = arg2 + 0x10;
        i++;
    } while (i < 4);
#else
    i = 0;
    sp30 = (struct Ov96Obj **)((u8 *)panel + 0x24);
    row = (u8 *)panel;
    sp2C = (Ov96PlateText *)((u8 *)panel + 0x34);
    do {
        obj = ov96_021EB4F4(panel->spriteMgr, 0x68, 3);
        *sp30 = obj;
        ov96_021EB52C(obj, 1, 1);
        p = sp30;
        for (j = 0; j < 3; j++) {
            obj = ov96_021EB4F4(panel->spriteMgr, 0x68, 4);
            p[1] = obj;
            ov96_021EB52C(obj, 1, 1);
            p++;
        }
        name = PlayerProfile_GetPlayerName_NewString(PokeathlonCourse_GetPlayerProfileFromData(arg1, i), panel->heapID);
        ov96_021F9134(panel, &panel->window, name, 2, 0, -0x10, ov96_021EB5B8(*(struct Ov96Obj **)(row + 0x24)), sp2C);
        String_Delete(name);
        TextOBJ_SetSpritesDrawFlag(*(TextOBJ **)(row + 0x34), 1);
        *(s32 *)(row + 0x48) = arg2 + 0x10;
        row += 0x28;
        sp30 = (struct Ov96Obj **)((u8 *)sp30 + 0x28);
        sp2C = (Ov96PlateText *)((u8 *)sp2C + 0x28);
        i++;
    } while (i < 4);
#endif
}

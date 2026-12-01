#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "bg_window.h"
#include "player_data.h"
#include "pm_string.h"
#include "sprite.h"
#include "text.h"
#include "overlay_96_ov96_hud.h"
#include "overlay_96_ov96_sprite_mgr.h"

void ov96_021F459C(Ov96Hud *arg0, s32 seq);

void ov96_021F424C(Ov96Hud *arg0);

void ov96_021F4364(Ov96Hud *arg0, s32 seq);

void ov96_021F424C(Ov96Hud *arg0) {
    s32 i;
    s32 index;
    String *string;
    String *v2;
    u8 v1;
    u8 v3;
    u8 v5;
    u8 v6;

    v3 = 0;
    do {
        FillWindowPixelBuffer(&arg0->windows[v3], 0U);
        v3 += 1;
    } while ((u32)v3 < 5U);
    v1 = (u8)ov96_021E5F24(arg0->data);
    index = (s32)v1;
    string = PlayerProfile_GetPlayerName_NewString(PokeathlonCourse_GetPlayerProfileFromData(arg0->data, index), arg0->heapId);
    AddTextPrinterParameterizedWithColor(&arg0->windows[0], FONT_SYSTEM, string, 0U, 0U, 0xFFU, 0xF0E00U, NULL);
    String_Delete(string);
    Sprite_SetAnimCtrlSeq(ov96_021EB5B8(arg0->sub.playerObjs[0]), index + 0xE);
    i = 0;
    arg0->order[v1] = 0;
    v6 = 1;
    do {
        if (i != index) {
            v2 = PlayerProfile_GetPlayerName_NewString(PokeathlonCourse_GetPlayerProfileFromData(arg0->data, i), arg0->heapId);
            AddTextPrinterParameterizedWithColor(&arg0->windows[v6], FONT_SYSTEM, v2, 0U, 0U, 0xFFU, 0xF0E00U, NULL);
            String_Delete(v2);
            Sprite_SetAnimCtrlSeq(ov96_021EB5B8(arg0->sub.playerObjs[v6]), i + 0xE);
            arg0->order[i] = v6;
            v6 += 1;
        }
        i = (s32)(u8)(i + 1);
    } while ((u32)i < 4U);
    ov96_021F459C(arg0, 1);
    v5 = 0;
    do {
        CopyWindowToVram(&arg0->windows[v5]);
        v5 += 1;
    } while ((u32)v5 < 5U);
}

void ov96_021F4364(Ov96Hud *arg0, s32 seq) {
    if (arg0->curSeq != seq) {
        arg0->curSeq = seq;
        ov96_021F459C(arg0, seq);
        Sprite_SetAnimCtrlSeq(ov96_021EB5B8(arg0->sub.seqObj), seq);
        CopyWindowToVram(&arg0->windows[4]);
    }
}

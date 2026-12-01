#include "global.h"
#include "overlay_96_ov96_sprite_mgr.h"

#include "sprite.h"
#include "overlay_96_ov96_hud.h"
#include "overlay_96_ov96_mon_icon_work.h"





extern u8 ov96_0221BFF4[];

void ov96_021F3F80(Ov96SpriteMgr *arg0, Ov96Hud *arg1);

void ov96_021F3F80(Ov96SpriteMgr *arg0, Ov96Hud *arg1) {
    u8 sp14[4];
    u8 sp10[4];
    VecFx32 sp18 = { 0, 0, 0 };
    Sprite *sprite;
    Ov96HudSub *temp_r4;
    Sprite *temp_r0;
    u8 i;
    sp14[0] = ov96_0221BFF4[4];
    sp14[1] = ov96_0221BFF4[5];
    sp14[2] = ov96_0221BFF4[6];
    sp14[3] = ov96_0221BFF4[7];
    sp10[0] = ov96_0221BFF4[0];
    sp10[1] = ov96_0221BFF4[1];
    sp10[2] = ov96_0221BFF4[2];
    sp10[3] = ov96_0221BFF4[3];
    temp_r4 = &arg1->sub;
    ov96_021EB408(arg0, 0, 2, 0x69, 8);
    ov96_021EB408(arg0, 0, 2, 0x69, 9);
    ov96_021EB408(arg0, 1, 2, 0x69, 0xA);
    i = 0;
    do {
        ov96_021EB408(arg0, 0, 2, 0x69, 0xB);
        i += 1;
    } while (((u32)i) < 2U);
    i = 0;
    do {
        ov96_021EB408(arg0, 1, 2, 0x69, 0xC);
        i += 1;
    } while (((u32)i) < 4U);
    i = 0;
    do {
        ov96_021EB408(arg0, 1, 2, 0x69, 0xD);
        i += 1;
    } while (((u32)i) < 4U);
    temp_r4->unk_B4 = ov96_021EB4F4(arg0, 0x69, 8);
    temp_r0 = ov96_021EB5B8(temp_r4->unk_B4);
    Sprite_SetDrawPriority(temp_r0, 4U);
    Sprite_SetAnimCtrlSeq(temp_r0, 0);
    sp18.x = 0x80000;
    sp18.y = 0x220000;
    Sprite_SetMatrix(temp_r0, &sp18);
    ov96_021EB52C(temp_r4->unk_B4, 1, 1);
    temp_r4->seqObj = ov96_021EB4F4(arg0, 0x69, 9);
    temp_r0 = ov96_021EB5B8(temp_r4->seqObj);
    Sprite_SetDrawPriority(temp_r0, 3U);
    Sprite_SetAnimCtrlSeq(temp_r0, 1);
    sp18.x = 0x98000;
    sp18.y = 0x220000;
    Sprite_SetMatrix(temp_r0, &sp18);
    ov96_021EB52C(temp_r4->seqObj, 1, 1);
    temp_r4->unk_C4 = ov96_021EB4F4(arg0, 0x69, 0xA);
    temp_r0 = ov96_021EB5B8(temp_r4->unk_C4);
    Sprite_SetDrawPriority(temp_r0, 5U);
    Sprite_SetAnimCtrlSeq(temp_r0, 0xD);
    sp18.x = 0;
    sp18.y = 0x200000;
    Sprite_SetMatrix(temp_r0, &sp18);
    ov96_021EB52C(temp_r4->unk_C4, 1, 0);
    i = 0;
    do {
        temp_r4->unk_BC[i] = ov96_021EB4F4(arg0, 0x69, 0xB);
        sprite = ov96_021EB5B8(temp_r4->unk_BC[i]);
        Sprite_SetDrawPriority(sprite, 6U);
        Sprite_SetAnimCtrlSeq(sprite, i + 0xB);
        sp18.x = ((0xA0 * i) + 0x30) << 0xC;
        sp18.y = 0x218000;
        Sprite_SetMatrix(sprite, &sp18);
        ov96_021EB52C(temp_r4->unk_BC[i], 1, 1);
        i += 1;
    } while (((u32)i) < 2U);
    i = 0;
    do {
        temp_r4->playerObjs[i] = ov96_021EB4F4(arg0, 0x69, 0xC);
        sprite = ov96_021EB5B8(temp_r4->playerObjs[i]);
        Sprite_SetDrawPriority(sprite, 8U);
        Sprite_SetAnimCtrlSeq(sprite, 0xE);
        sp18.x = sp14[i] << 0xC;
        sp18.y = (sp10[i] << 0xC) + 0x200000;
        Sprite_SetMatrix(sprite, &sp18);
        ov96_021EB52C(temp_r4->playerObjs[i], 1, 1);
        i += 1;
    } while (((u32)i) < 4U);
    i = 0;
    do {
        temp_r4->rankObjs[i] = ov96_021EB4F4(arg0, 0x69, 0xD);
        sprite = ov96_021EB5B8(temp_r4->rankObjs[i]);
        Sprite_SetDrawPriority(sprite, 7U);
        Sprite_SetAnimCtrlSeq(sprite, 0x12);
        sp18.x = sp14[i] << 0xC;
        sp18.y = (sp10[i] << 0xC) + 0x200000;
        Sprite_SetMatrix(sprite, &sp18);
        ov96_021EB52C(temp_r4->rankObjs[i], 1, 0);
        i += 1;
    } while (((u32)i) < 4U);
}

#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "sprite.h"
#include "overlay_96_scene.h"
#include "overlay_96_text_list.h"

void ov96_021EEA94(Sprite *, u32, u32, enum HeapID);

void _s32_div_f(s32, u32);

u16 ov96_021E8424(u32 param_1);

void ov96_021EEB84(Sprite *, PokeathlonCourseData *, s32, u32);

s32 ov96_021EEDCC(s32 arg0);

void ov96_021F8BC0(Ov96Scene *, s32, Ov96NamePlate *);

void ov96_021F8C04(Ov96Scene *, String *, Ov96NamePlate *);

void ov96_021F8C2C(Ov96NamePlate *);

void ov96_021F8C54(s32, u32, Ov96NamePlate *);

Ov96NamePlate *ov96_021F8830(Ov96Scene *scene, s32 param_2, s32 param_3, Ov96TextEntry *param_4);

Ov96NamePlate *ov96_021F8830(Ov96Scene *scene, s32 param_2, s32 param_3, Ov96TextEntry *param_4) {
    PokeathlonParticipantData *pPVar1;
    s32 iVar2;
    s32 sVar3;
    s32 remainder;
    s32 flag;
    Ov96NamePlate *psVar4;

    psVar4 = &scene->plates[scene->nextPlate];
    if (psVar4->active != 0) {
        GF_AssertFail();
    }
    pPVar1 = PokeathlonCourse_GetParticipantData(scene->course, param_4->unk_00);
    iVar2 = *(s32 *)pPVar1->field_00;
    if (iVar2 > 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    psVar4->x = param_2;
    psVar4->y = param_3;
    psVar4->player = param_4->unk_00;
    psVar4->pose = *(u8 *)((u8 *)param_4 + 9);
    ov96_021F8C04(scene, param_4->text, psVar4);
    ov96_021F8BC0(scene, param_4->unk_00, psVar4);
    scene->showThird = (u32)(psVar4->pose == 0);
    if (psVar4->player >= 4) {
        GF_AssertFail();
    }
    if (flag != 0) {
        sVar3 = ov96_021EEDCC(ov96_021E8424(*(u32 *)pPVar1->field_00 & 0xff));
        ov96_021EEA94(psVar4->sprites[3], sVar3, 0xb, scene->heapID);
    } else {
        ov96_021EEB84(psVar4->sprites[3], scene->course, (u8)psVar4->player, 27);
    }
    ov96_021F8C2C(psVar4);
    ov96_021F8C54(scene->showThird, 1, psVar4);
    psVar4->active = 1;
    remainder = (s32)(scene->nextPlate + 1) % (s32)(5);
    scene->nextPlate = remainder;
    return psVar4;
}

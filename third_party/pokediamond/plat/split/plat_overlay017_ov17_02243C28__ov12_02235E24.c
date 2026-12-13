#include "overlay017/ov17_02243C28.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/move_animation.h"

#include "battle/battle_anim_battler_context.h"
#include "battle_anim/battle_anim_system.h"
#include "overlay017/ov17_0223F7E4.h"
#include "overlay017/ov17_022413D8.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/struct_ov17_02243C28.h"
#include "overlay017/struct_ov17_02243C80.h"
#include "overlay017/struct_ov17_02243D34.h"
#include "overlay017/struct_ov17_02243DCC.h"
#include "overlay017/struct_ov17_02243F10.h"
#include "overlay017/struct_ov17_02244240.h"
#include "overlay017/struct_ov17_022443F8.h"
#include "overlay017/struct_ov17_022444BC.h"
#include "overlay017/struct_ov17_02244970.h"
#include "overlay017/struct_ov17_022449B8.h"
#include "overlay017/struct_ov17_02244BB0.h"
#include "overlay017/struct_ov17_02244C08.h"
#include "overlay017/struct_ov17_02245690.h"
#include "overlay017/struct_ov17_02245C60.h"
#include "overlay017/struct_ov17_02245E14.h"
#include "overlay017/struct_ov17_02246F24.h"
#include "overlay017/struct_ov17_02246F24_sub1.h"
#include "overlay017/struct_ov17_022472F8.h"
#include "overlay017/struct_ov17_0224F30C.h"
#include "overlay017/struct_ov17_0224F3D8.h"
#include "overlay017/struct_ov17_022539E4.h"

#include "heap.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_02094EDC.h"

int ov17_02243C68(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02243C80(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02243C94(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);
int ov17_02243CDC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02243CF4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02243D34(SysTask *param0, void *param1);
int ov17_02243EF8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02243F10(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02243F68(SysTask *param0, void *param1);
int ov17_022440C8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_022440E0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224413C(SysTask *param0, void *param1);
int ov17_02244228(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244240(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022442AC(SysTask *param0, void *param1);
int ov17_022443E0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_022443F8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022444BC(SysTask *param0, void *param1);
int ov17_02244958(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244970(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02244BB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int contestantID);
void ov17_022449B8(SysTask *param0, void *param1);
int ov17_02244BD4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244BEC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
int ov17_02244BF0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244C08(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02244C68(SysTask *param0, void *param1);
int ov17_02243C98(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02243CB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
int ov17_02245DA4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245DBC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
int ov17_02244D20(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244D38(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02244D98(SysTask *param0, void *param1);
int ov17_02244FBC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244FD4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02245034(SysTask *param0, void *param1);
int ov17_02245124(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0224513C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224519C(SysTask *param0, void *param1);
int ov17_02245510(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245528(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02245588(SysTask *param0, void *param1);
int ov17_02245678(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245690(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022456E8(SysTask *param0, void *param1);
int ov17_02245B48(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245B60(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02245BC8(SysTask *param0, void *param1);
int ov17_02245E00(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245E14(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02245E8C(SysTask *param0, void *param1);
int ov17_02245C4C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245C60(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02245CA4(SysTask *param0, void *param1);
int ov17_0224595C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245974(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022459D4(SysTask *param0, void *param1);
int ov17_02243DB4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02243DCC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02243E2C(SysTask *param0, void *param1);

extern const UnkStruct_ov17_022539E4 Unk_ov17_022539E4[22];

void ov17_02243C28(UnkStruct_ov17_02246F24 *param0);

int ov17_02243C68(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02243C80(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02243C94(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);

int ov17_02243C98(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02243CB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_02243CDC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    int v1 = ov17_0224F1F8(&v0->unk_BF8, 0xff, param2, NULL, 0);
    return v1;
}

void ov17_02243CF4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    UnkStruct_ov17_02243D34 *v1 = Heap_Alloc(HEAP_ID_21, sizeof(UnkStruct_ov17_02243D34));
    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_02243D34));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;

    SysTask_Start(ov17_02243D34, v1, 30000);
}

void ov17_02243D34(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02243D34 *v0 = param1;

    switch (v0->unk_0F) {
    case 0:
        ov17_022431A0(v0->unk_00, 0, 0, 70, 0, &v0->unk_0E);
        v0->unk_0F++;
        break;
    case 1:
        v0->unk_0C++;

        if (v0->unk_0C > 30) {
            v0->unk_0C = 0;
            v0->unk_0F++;
        }
        break;
    case 2:
        if (v0->unk_0E == 1) {
            v0->unk_0F++;
        }
        break;
    default:
        ov17_0224F26C(&v0->unk_00->unk_BF8, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_02243DB4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    int v1 = ov17_0224F1F8(&v0->unk_BF8, 0xff, param2, param3, sizeof(UnkStruct_ov17_02246F24_sub1));
    return v1;
}

void ov17_02243DCC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    UnkStruct_ov17_02246F24_sub1 *v1 = param3;
    UnkStruct_ov17_02243DCC *v2 = Heap_Alloc(HEAP_ID_21, sizeof(UnkStruct_ov17_02243DCC));
    MI_CpuClear8(v2, sizeof(UnkStruct_ov17_02243DCC));

    v2->unk_00 = v0;
    v2->unk_04 = *param2;
    v2->actingMessagesID = v1->unk_C6.actingMessagesID;
    v2->unk_12 = v1->unk_C6.unk_00;

    SysTask_Start(ov17_02243E2C, v2, 30000);
}

void ov17_02243E2C(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02243DCC *v0 = param1;

    switch (v0->unk_0C) {
    case 0:
        if (v0->actingMessagesID != ACTING_COMPETITION_MESSAGE_NONE) {
            ov17_02242E5C(v0->unk_00, v0->actingMessagesID, &v0->unk_12, NULL);
        }

        Sound_PlayEffect(SEQ_SE_DP_CON_032_sseq);
        v0->unk_0C++;
        break;
    case 1:
        if (v0->actingMessagesID == ACTING_COMPETITION_MESSAGE_NONE || (ov17_02242ECC(v0->unk_00) == 0)) {
            v0->unk_0C++;
        }
        break;
    case 2:
        v0->unk_0E++;

        if (v0->unk_0E > 30) {
            v0->unk_0E = 0;
            v0->unk_0C++;
        }
        break;
    case 3:
        ov17_022431A0(v0->unk_00, 0, 0, 70, 0, &v0->unk_10);
        v0->unk_0C++;
        break;
    case 4:
        if (v0->unk_10 == 1) {
            v0->unk_0C++;
        }
        break;
    default:
        ov17_0224F26C(&v0->unk_00->unk_BF8, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_02243EF8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    int v1 = ov17_0224F1F8(&v0->unk_BF8, 0xff, param2, param3, sizeof(UnkStruct_ov17_02246F24_sub1));
    return v1;
}

void ov17_02243F10(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    UnkStruct_ov17_02246F24_sub1 *v2 = param3;
    UnkStruct_ov17_02243F10 *v1 = Heap_Alloc(HEAP_ID_21, sizeof(UnkStruct_ov17_02243F10));

    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_02243F10));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;
    v1->contestantID = v2->contestantID;

    ov17_022426E8(v0, 0, &v1->unk_16);
    SysTask_Start(ov17_02243F68, v1, 30000);
    ov17_02242DA8(v0);
}

void ov17_02243F68(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02243F10 *v0 = param1;
    int contestantID = v0->contestantID;
    int v2 = Pokemon_SpriteYOffset(v0->unk_00->unk_0C.unk_00->contestMons[contestantID], 0);

    switch (v0->unk_14) {
    case 0:
        v0->unk_18++;

        if (v0->unk_18 > 10) {
            v0->unk_18 = 0;
            v0->unk_14++;
        }
        break;
    case 1: {
        int v3, v4;

        v3 = v0->contestantID;
        v4 = Pokemon_SpriteYOffset(v0->unk_00->unk_0C.unk_00->contestMons[v3], 0);

        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v3], MON_SPRITE_HIDE_2, 0);
        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v3], MON_SPRITE_HIDE, 0);
        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v3], MON_SPRITE_X_CENTER, (256 - 40) + 40);
        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v3], MON_SPRITE_Y_CENTER, ((104 + 8) + 60) + v4);

        v0->unk_0C = ((256 - 40) + 40) << 8;
        v0->unk_10 = ((104 + 8) + 60) << 8;
    }
        v0->unk_14++;
        break;

    case 2:
        if (v0->contestantID == v0->unk_00->unk_00->unk_00.playerContestantID) {
            Sound_PlayEffect(SEQ_SE_DP_CON_031_sseq);
        }

        v0->unk_14++;

    case 3:
        v0->unk_0C -= (((((256 - 40) + 40) - (256 - 40)) << 8) / 7);
        v0->unk_10 -= (((((104 + 8) + 60) - (104 + 8)) << 8) / 7);

        if (((v0->unk_0C >> 8) <= (256 - 40)) || ((v0->unk_10 >> 8) <= (104 + 8))) {
            v0->unk_0C = (256 - 40) << 8;
            v0->unk_10 = (104 + 8) << 8;
            v0->unk_14++;
        }

        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v0->contestantID], MON_SPRITE_X_CENTER, v0->unk_0C >> 8);
        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v0->contestantID], MON_SPRITE_Y_CENTER, (v0->unk_10 >> 8) + v2);
        break;
    default:
        if (v0->unk_16 == 1) {
            ov17_0224F26C(&v0->unk_00->unk_BF8, &v0->unk_04, NULL, 0);
            Heap_Free(v0);
            SysTask_Done(param0);
            return;
        }
        break;
    }
}

int ov17_022440C8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    int v1 = ov17_0224F1F8(&v0->unk_BF8, 0xff, param2, param3, sizeof(UnkStruct_ov17_02246F24_sub1));
    return v1;
}

void ov17_022440E0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    UnkStruct_ov17_02243F10 *v1;
    UnkStruct_ov17_02246F24_sub1 *v2;
    int v3;

    v2 = param3;
    v1 = Heap_Alloc(HEAP_ID_21, sizeof(UnkStruct_ov17_02243F10));

    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_02243F10));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;
    v1->contestantID = v2->contestantID;

    int contestantID = v1->contestantID;
    v3 = Pokemon_SpriteYOffset(v0->unk_0C.unk_00->contestMons[contestantID], 0);

    v1->unk_0C = (256 - 40) << 8;
    v1->unk_10 = (104 + 8) << 8;

    SysTask_Start(ov17_0224413C, v1, 30000);
}

void ov17_0224413C(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02243F10 *v0 = param1;
    int contestantID = v0->contestantID;
    int v2 = Pokemon_SpriteYOffset(v0->unk_00->unk_0C.unk_00->contestMons[contestantID], 0);

    switch (v0->unk_14) {
    case 0:
        v0->unk_0C += (((((256 - 40) + 40) - (256 - 40)) << 8) / 7);
        v0->unk_10 += (((((104 + 8) + 60) - (104 + 8)) << 8) / 7);

        if (((v0->unk_0C >> 8) >= ((256 - 40) + 40)) || ((v0->unk_10 >> 8) >= ((104 + 8) + 60))) {
            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[contestantID], MON_SPRITE_HIDE_2, 1);
            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[contestantID], MON_SPRITE_HIDE, 1);
            v0->unk_14++;
        }

        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v0->contestantID], MON_SPRITE_X_CENTER, v0->unk_0C >> 8);
        PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v0->contestantID], MON_SPRITE_Y_CENTER, (v0->unk_10 >> 8) + v2);
        break;
    case 1:
        if (v0->unk_00->unk_1616[v0->contestantID] == 1) {
            ov17_02241524(&v0->unk_00->unk_0C, v0->contestantID);
            v0->unk_00->unk_1616[v0->contestantID] = 0;
        }

        v0->unk_14++;
        break;
    default:
        ov17_0224F26C(&v0->unk_00->unk_BF8, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_02244228(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    int v1 = ov17_0224F1F8(&v0->unk_BF8, 0xff, param2, param3, sizeof(UnkStruct_ov17_02246F24_sub1));
    return v1;
}

void ov17_02244240(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    UnkStruct_ov17_02244240 *v1;
    UnkStruct_ov17_02246F24_sub1 *v2 = param3;

    v1 = Heap_Alloc(HEAP_ID_21, sizeof(UnkStruct_ov17_02244240));
    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_02244240));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;
    v1->contestantID = v2->contestantID;
    v1->unk_0E = v2->unk_02;
    v1->actingMessagesID = v2->unk_C6.actingMessagesID;
    v1->unk_14 = v2->unk_C6.unk_00;
    v1->unk_10 = v2->unk_03;

    SysTask_Start(ov17_022442AC, v1, 30000);
}

void ov17_022442AC(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02244240 *v0 = param1;
    int v1;

    switch (v0->unk_0C) {
    case 0: {
        int v2;

        v2 = ov17_02243174(v0->unk_00->unk_220.unk_12[v0->contestantID]);

        if (v2 > 0) {
            ov17_022431A0(v0->unk_00, 0, 0, v2, 0, &v0->unk_12);
        } else {
            v0->unk_0C = 2;
            break;
        }
    }
        v0->unk_0C++;
        break;
    case 1:
        if (v0->unk_12 == 1) {
            v0->unk_0C++;
        }
        break;
    case 2:
        v0->unk_0C++;
        break;
    case 3:
        if (v0->actingMessagesID != ACTING_COMPETITION_MESSAGE_NONE) {
            ov17_02242E5C(v0->unk_00, v0->actingMessagesID, &v0->unk_14, NULL);
            v0->unk_0C++;
        } else {
            v0->unk_0C = 5;
        }
        break;
    case 4:
        if (ov17_02242ECC(v0->unk_00) == 0) {
            v0->unk_0C++;
        }
        break;
    case 5:
        v0->unk_0C++;
        break;
    case 6:
        ov17_02241A8C(&v0->unk_00->unk_0C, v0->unk_0E, v0->unk_10);
        ov17_02241B3C(v0->unk_00, v0->unk_0E, v0->unk_10, &v0->unk_0F);
        v0->unk_0C++;
        break;
    case 7:
        if (v0->unk_0F == 1) {
            v0->unk_0C++;
        }
        break;
    case 8:
        v0->unk_11++;

        if (v0->unk_11 > 5) {
            ov17_02241B1C(&v0->unk_00->unk_0C);
            v0->unk_0C++;
        }
        break;

    default:
        ov17_0224F26C(&v0->unk_00->unk_BF8, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

int ov17_022443E0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    int v1 = ov17_0224F1F8(&v0->unk_BF8, 0xff, param2, param3, sizeof(UnkStruct_ov17_02246F24_sub1));
    return v1;
}

void ov17_022443F8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    UnkStruct_ov17_022443F8 *v1;
    UnkStruct_ov17_02246F24_sub1 *v2 = param3;

    v1 = Heap_Alloc(HEAP_ID_21, sizeof(UnkStruct_ov17_022443F8));
    MI_CpuClear8(v1, sizeof(UnkStruct_ov17_022443F8));

    v1->unk_00 = v0;
    v1->unk_04 = *param2;
    v1->contestantID = v2->contestantID;
    v1->moveID = v2->unk_10.unk_00[v2->contestantID].moveID;
    v1->actingMessagesID = v2->unk_C6.actingMessagesID;
    v1->unk_F2 = v2->unk_C6.unk_00;
    v1->actingMessagesID2 = v2->unk_C6.actingMessagesID2;
    v1->unk_FA = v2->unk_C6.unk_06;
    v1->unk_14 = *v2;

    SysTask_Start(ov17_022444BC, v1, 5);
}

void ov17_022444BC(SysTask *param0, void *param1);

int ov17_02244958(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244970(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022449B8(SysTask *param0, void *param1);

void ov17_02244BB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int contestantID);

int ov17_02244BD4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244BEC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_02244BF0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244C08(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02244C68(SysTask *param0, void *param1);

int ov17_02244D20(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244D38(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02244D98(SysTask *param0, void *param1);

int ov17_02244FBC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244FD4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02245034(SysTask *param0, void *param1);

int ov17_02245124(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224513C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224519C(SysTask *param0, void *param1);

int ov17_02245510(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245528(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02245588(SysTask *param0, void *param1);

int ov17_02245678(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245690(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022456E8(SysTask *param0, void *param1);

int ov17_0224595C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245974(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022459D4(SysTask *param0, void *param1);

int ov17_02245B48(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245B60(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02245BC8(SysTask *param0, void *param1);

int ov17_02245C4C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245C60(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02245CA4(SysTask *param0, void *param1);

int ov17_02245DA4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245DBC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_02245E00(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245E14(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02245E8C(SysTask *param0, void *param1);

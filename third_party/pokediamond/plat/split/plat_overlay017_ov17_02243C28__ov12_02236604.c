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

static int ov17_02243C68(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02243C80(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02243C94(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);
static int ov17_02243CDC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02243CF4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02243D34(SysTask *param0, void *param1);
static int ov17_02243EF8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02243F10(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02243F68(SysTask *param0, void *param1);
static int ov17_022440C8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_022440E0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224413C(SysTask *param0, void *param1);
static int ov17_02244228(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02244240(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_022442AC(SysTask *param0, void *param1);
static int ov17_022443E0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_022443F8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022444BC(SysTask *param0, void *param1);
static int ov17_02244958(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02244970(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02244BB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int contestantID);
static void ov17_022449B8(SysTask *param0, void *param1);
static int ov17_02244BD4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02244BEC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static int ov17_02244BF0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02244C08(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02244C68(SysTask *param0, void *param1);
static int ov17_02243C98(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02243CB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static int ov17_02245DA4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02245DBC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static int ov17_02244D20(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02244D38(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02244D98(SysTask *param0, void *param1);
static int ov17_02244FBC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02244FD4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02245034(SysTask *param0, void *param1);
static int ov17_02245124(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_0224513C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_0224519C(SysTask *param0, void *param1);
static int ov17_02245510(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02245528(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02245588(SysTask *param0, void *param1);
static int ov17_02245678(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02245690(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_022456E8(SysTask *param0, void *param1);
static int ov17_02245B48(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02245B60(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02245BC8(SysTask *param0, void *param1);
static int ov17_02245E00(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02245E14(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02245E8C(SysTask *param0, void *param1);
static int ov17_02245C4C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02245C60(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02245CA4(SysTask *param0, void *param1);
static int ov17_0224595C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02245974(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_022459D4(SysTask *param0, void *param1);
static int ov17_02243DB4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
static void ov17_02243DCC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
static void ov17_02243E2C(SysTask *param0, void *param1);

extern const UnkStruct_ov17_022539E4 Unk_ov17_022539E4[22];

void ov17_02243C28(UnkStruct_ov17_02246F24 *param0);

int ov17_02243C68(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02243C80(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02243C94(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);

int ov17_02243C98(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02243CB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_02243CDC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02243CF4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02243D34(SysTask *param0, void *param1);

int ov17_02243DB4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02243DCC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02243E2C(SysTask *param0, void *param1);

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

void ov17_022444BC(SysTask *param0, void *param1)
{
    UnkStruct_ov17_022443F8 *v0 = param1;
    int v1;
    UnkStruct_ov17_022444BC *v2 = &v0->unk_14.unk_10.unk_00[v0->contestantID];

    switch (v0->state) {
    case 0:
        if (v0->actingMessagesID != ACTING_COMPETITION_MESSAGE_NONE) {
            ov12_02234FB0(v0->unk_00, v0->actingMessagesID, &v0->unk_F2, NULL);
            v0->state++;
        } else {
            v0->state = 2;
        }
        break;
    case 1:
        if (ov12_02235020(v0->unk_00) == 0) {
            v0->state++;
        }
        break;
    case 2:
        v0->state++;
        break;
    case 3:
        if (v2->unk_12 != 0) {
            ov12_02234FF0(v0->unk_00, v2->unk_12, v2->unk_13, &v2->unk_0C, NULL);
            v0->state++;
        } else {
            v0->state = 5;
        }
        break;
    case 4:
        if (ov12_02235020(v0->unk_00) == 0) {
            v0->state++;
        }
        break;
    case 5:
        v0->state++;
        break;
    case 6:
        if (v0->actingMessagesID2 != ACTING_COMPETITION_MESSAGE_NONE) {
            ov12_02234FB0(v0->unk_00, v0->actingMessagesID2, &v0->unk_F2, NULL);
            v0->state++;
        } else {
            v0->state = 8;
        }
        break;
    case 7:
        if (ov12_02235020(v0->unk_00) == 0) {
            v0->state++;
        }
        break;
    case 8:
        v0->state++;
        break;
    case 9:
        ov12_02235B1C(v0->unk_00->unk_00, v0->contestantID, v0->moveID, &v0->unk_104);
        v0->state++;
    case 10: {
        MoveAnimation moveAnim;
        BattleAnimBattlerContext battlerContext;
        int v5;
        int isShiny, monForm;
        int v10, v11, v12, v13;
        u32 personality, v15;

        int v16 = v0->contestantID + 1;
        if (v16 >= 4) {
            v16 = 0;
        }

        MI_CpuClear8(&moveAnim, sizeof(MoveAnimation));
        MI_CpuClear8(&battlerContext, sizeof(BattleAnimBattlerContext));

        int species = Pokemon_GetValue(v0->unk_00->unk_0C.unk_00->contestMons[v0->contestantID], MON_DATA_SPECIES, NULL);
        int gender = Pokemon_GetValue(v0->unk_00->unk_0C.unk_00->contestMons[v0->contestantID], MON_DATA_GENDER, NULL);
        isShiny = MonIsShiny(v0->unk_00->unk_0C.unk_00->contestMons[v0->contestantID]);
        monForm = Pokemon_GetValue(v0->unk_00->unk_0C.unk_00->contestMons[v0->contestantID], MON_DATA_FORM, NULL);
        personality = Pokemon_GetValue(v0->unk_00->unk_0C.unk_00->contestMons[v0->contestantID], MON_DATA_PERSONALITY, NULL);

        v10 = Pokemon_GetValue(v0->unk_00->unk_0C.unk_00->contestMons[v16], MON_DATA_SPECIES, NULL);
        v11 = Pokemon_GetValue(v0->unk_00->unk_0C.unk_00->contestMons[v16], MON_DATA_GENDER, NULL);
        v12 = MonIsShiny(v0->unk_00->unk_0C.unk_00->contestMons[v16]);
        v13 = Pokemon_GetValue(v0->unk_00->unk_0C.unk_00->contestMons[v16], MON_DATA_FORM, NULL);
        v15 = Pokemon_GetValue(v0->unk_00->unk_0C.unk_00->contestMons[v16], MON_DATA_PERSONALITY, NULL);

        moveAnim.command = 0;
        moveAnim.unk_01 = 0;
        moveAnim.move = v0->unk_104.actingAnimationMoveID;
        moveAnim.damage = 1;
        moveAnim.power = 10;
        moveAnim.effectChance = v0->unk_104.unk_07;
        moveAnim.friendship = v0->unk_104.friendship;
        moveAnim.fieldConditions = 0;
        moveAnim.attacker = 0;
        moveAnim.defender = 1;
        moveAnim.terrain = 9;

        for (v5 = 0; v5 < 4; v5++) {
            moveAnim.species[v5] = species;
        }

        moveAnim.species[1] = v10;

        battlerContext.bgConfig = v0->unk_00->unk_0C.unk_24;
        battlerContext.paletteData = v0->unk_00->unk_0C.unk_50;
        battlerContext.pokemonSpriteData[0] = &v0->unk_00->unk_0C.pokemonSpriteDataArray[v0->contestantID];
        battlerContext.pokemonSpriteData[1] = &v0->unk_00->unk_0C.pokemonSpriteData;

        for (v5 = 0; v5 < 4; v5++) {
            battlerContext.battlerTypes[v5] = 0xff;
            battlerContext.battlerSpecies[v5] = species;
            battlerContext.battlerGenders[v5] = gender;
            battlerContext.battlerShinyFlags[v5] = isShiny;
            battlerContext.battlerForms[v5] = monForm;
            battlerContext.battlerPersonalities[v5] = personality;
            battlerContext.battlerMoveEffects[v5] = 0;
        }

        battlerContext.battlerMoveEffects[0] = v0->unk_104.unk_00;
        battlerContext.battlerTypes[0] = 0;
        battlerContext.battlerTypes[1] = 1;
        battlerContext.battlerSpecies[1] = v10;
        battlerContext.battlerGenders[1] = v11;
        battlerContext.battlerShinyFlags[1] = v12;
        battlerContext.battlerForms[1] = v13;
        battlerContext.battlerPersonalities[1] = v15;
        battlerContext.pokemonSprites[0] = v0->unk_00->unk_0C.unk_08[v0->contestantID];

        v1 = (v0->contestantID == 0) ? 1 : 0;

        battlerContext.pokemonSprites[1] = v0->unk_00->unk_0C.unk_08[v1];
        battlerContext.battleType = 0;
        battlerContext.moveArcID = 8;
        battlerContext.battleBgRef.narcID = 45;
        battlerContext.battleBgRef.tilesNarcMemberIdx = 1;
        battlerContext.battleBgRef.paletteNarcMemberIdx = 29;
        battlerContext.battleBgRef.tilemapNarcMemberIdx = 2;
        battlerContext.battleBgRef.paletteDestStart = 0;
        battlerContext.battleBgRef.paletteSrcSize = 3;
        battlerContext.spriteSystem = v0->unk_00->unk_0C.unk_18;
        battlerContext.chatotCry = v0->unk_00->unk_00->chatotCry[v0->contestantID];

        BattleAnimSystem_StartMove(v0->unk_00->unk_0C.unk_20, &moveAnim, v0->unk_104.actingAnimationMoveID, &battlerContext);
    }

        {
            int v17 = sub_02068E14(v0->unk_00->unk_0C.unk_00->contestMons[v0->contestantID], 0);

            if (v0->unk_104.unk_00 != ((0x40 ^ 0xffffffff) & (0x80 ^ 0xffffffff) & (0x40000 ^ 0xffffffff) & (0x20000000 ^ 0xffffffff))) {
                PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v0->contestantID], MON_SPRITE_HIDE, 0);
            }

            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v0->contestantID], MON_SPRITE_HIDE_2, 0);
            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v0->contestantID], MON_SPRITE_X_CENTER, 256 - 40);
            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v0->contestantID], MON_SPRITE_Y_CENTER, (104 + 8) + v17);

            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v1], MON_SPRITE_HIDE_2, 1);
            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v1], MON_SPRITE_X_CENTER, 80);
            PokemonSprite_SetAttribute(v0->unk_00->unk_0C.unk_08[v1], MON_SPRITE_Y_CENTER, 50 - 8);
        }

        v0->state++;
        break;
    case 11:
        BattleAnimSystem_ExecuteScript(v0->unk_00->unk_0C.unk_20);

        if (BattleAnimSystem_IsMoveActive(v0->unk_00->unk_0C.unk_20) == 0) {
            BattleAnimSystem_FreeScriptData(v0->unk_00->unk_0C.unk_20);

            if (v0->unk_104.unk_06 > 0) {
                v0->unk_104.unk_06--;
                v0->unk_104.unk_07++;

                if (v0->unk_104.unk_00 == (0x40 | 0x80 | 0x40000 | 0x20000000)) {
                    v0->unk_104.unk_00 = ((0x40 ^ 0xffffffff) & (0x80 ^ 0xffffffff) & (0x40000 ^ 0xffffffff) & (0x20000000 ^ 0xffffffff));
                }

                v0->state = 10;
            } else {
                v0->state++;
            }
        }
        break;
    case 12:
        switch (v0->unk_104.actingAnimationMoveID) {
        case MOVE_TRANSFORM:
        case MOVE_SUBSTITUTE:
            v0->unk_00->unk_1616[v0->contestantID] = 1;
            break;
        }

        v0->state++;
        break;
    case 13:
        ov12_0223483C(v0->unk_00, 1, &v0->unk_10);
        v0->state++;
        break;
    case 14:
        if (v0->unk_10 == 1) {
            v0->state++;
        }
        break;
    default:
        ov12_02240FB0(&v0->unk_00->unk_BF8, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }
}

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

#include "names/plat_overlay022_ov22_02255D44__ov17_021D8818.h"
#include "overlay022/ov22_02255D44.h"

#include <nitro.h>
#include <string.h>

#include "generated/trainer_score_events.h"

#include "struct_defs/dress_up_photo.h"
#include "struct_defs/struct_02029C88.h"
#include "struct_defs/struct_0203DA00.h"
#include "struct_defs/struct_02095C60.h"
#include "struct_defs/visual_competition_app_args.h"

#include "overlay022/ov22_02254DE0.h"
#include "overlay022/ov22_02255094.h"
#include "overlay022/ov22_022578F4.h"
#include "overlay022/ov22_02257F50.h"
#include "overlay022/ov22_022588F0.h"
#include "overlay022/ov22_0225894C.h"
#include "overlay022/ov22_022589E0.h"
#include "overlay022/ov22_02259098.h"
#include "overlay022/ov22_02259484.h"
#include "overlay022/ov22_02259560.h"
#include "overlay022/ov22_022597BC.h"
#include "overlay022/ov22_02259C58.h"
#include "overlay022/ov22_0225A428.h"
#include "overlay022/ov22_0225AF44.h"
#include "overlay022/struct_ov22_02254DE0.h"
#include "overlay022/struct_ov22_02255CB8.h"
#include "overlay022/struct_ov22_02256BAC.h"
#include "overlay022/struct_ov22_02257964.h"
#include "overlay022/struct_ov22_02257F50.h"
#include "overlay022/struct_ov22_02258470.h"
#include "overlay022/struct_ov22_0225899C.h"
#include "overlay022/struct_ov22_02258A48.h"
#include "overlay022/struct_ov22_02259484.h"
#include "overlay022/struct_ov22_02259560.h"
#include "overlay022/struct_ov22_022596B0.h"
#include "overlay022/struct_ov22_022597BC.h"
#include "overlay022/struct_ov22_022599A0.h"
#include "overlay022/struct_ov22_02259C58.h"
#include "overlay022/struct_ov22_02259D2C.h"
#include "overlay022/struct_ov22_0225A0E4.h"
#include "overlay022/struct_ov22_0225A428.h"
#include "overlay022/struct_ov22_0225AF68.h"
#include "overlay022/struct_ov22_0225B388.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "font.h"
#include "game_options.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pokemon.h"
#include "render_text.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "trainer_info.h"
#include "unk_020298BC.h"
#include "unk_020363E8.h"
#include "unk_02094EDC.h"
#include "unk_02095AF0.h"
#include "yes_no_touch_menu.h"

typedef struct {
    UnkStruct_ov22_0225A0E4 unk_00;
    UnkStruct_ov22_0225899C unk_1E8;
    UnkStruct_ov22_02259484 unk_3C0;
    UnkStruct_ov22_02254DE0 *unk_3C8;
    UnkStruct_ov22_02257F50 unk_3CC;
    UnkStruct_ov22_02257964 unk_458;
    UnkStruct_ov22_0225AF68 unk_4E0;
    UnkStruct_ov22_02258A48 unk_4FC;
    UnkStruct_ov22_022597BC unk_518;
    UnkStruct_ov22_02259D2C unk_544;
    UnkStruct_ov22_0225A428 unk_5C4;
    int unk_70C;
    int unk_710;
    YesNoTouchMenu *unk_714;
    Window *unk_718;
    BOOL unk_71C;
    int unk_720;
    enum PokemonContestRank contestRank;
    int unk_728;
    enum PokemonContestType contestType;
    int unk_730;
    UnkStruct_02095C60 *unk_734;
    const Options *options;
    u32 unk_73C;
    String *unk_740;
    StringTemplate *unk_744;
} UnkStruct_ov22_02255D44;

typedef struct {
    UnkStruct_ov22_02255D44 *unk_00;
    BOOL *unk_04;
    int unk_08;
    int unk_0C;
} UnkStruct_ov22_02256C48;

typedef struct {
    UnkStruct_ov22_02259560 *unk_00;
    u32 unk_04;
} UnkStruct_ov22_02256FD8_sub1;

typedef struct {
    UnkStruct_ov22_02256FD8_sub1 unk_00[21];
    int unk_A8;
} UnkStruct_ov22_02256FD8;

void ov22_02256940(void *param0);
void ov22_022566C0(UnkStruct_ov22_02255D44 *param0);
static void ov22_022566EC(UnkStruct_ov22_02255D44 *param0);
static void ov22_022566F4(UnkStruct_ov22_02255D44 *param0);
static void ov22_02256708(UnkStruct_ov22_02255D44 *param0, Pokemon *param1, int param2, BOOL param3);
void ov22_02256790(UnkStruct_ov22_02255D44 *param0, Pokemon *param1, int param2);
static void ov22_022567D8(UnkStruct_ov22_02255D44 *param0);
void ov22_022567FC(UnkStruct_ov22_02255D44 *param0);
static void ov22_022568B8(UnkStruct_ov22_02255D44 *param0);
static void ov22_022568DC(UnkStruct_ov22_02255D44 *param0);
void ov22_02256948(UnkStruct_ov22_02255D44 *param0, int param1);
static void ov22_0225698C(UnkStruct_ov22_02255D44 *param0);
static void ov22_0225699C(UnkStruct_ov22_02255D44 *param0);
void ov22_02256A28(UnkStruct_ov22_02255D44 *param0);
static void ov22_02256AB4(UnkStruct_ov22_02255D44 *param0);
static void ov22_02256AC4(UnkStruct_ov22_02255D44 *param0);
static void ov22_02256AD4(UnkStruct_ov22_02255D44 *param0);
static void ov22_02256AE4(UnkStruct_ov22_02259C58 *param0, void *param1);
static void ov22_02256B04(UnkStruct_ov22_02259C58 *param0, void *param1);
static void ov22_02256B24(UnkStruct_ov22_02259C58 *param0, void *param1);
static void ov22_02256B44(UnkStruct_ov22_02259C58 *param0, void *param1);
static void ov22_02256B78(UnkStruct_ov22_02259C58 *param0, void *param1);
static void ov22_02256BAC(UnkStruct_ov22_02255D44 *param0, const Options *options);
void ov22_02256BF4(UnkStruct_ov22_02255D44 *param0, int param1, int param2, UnkStruct_02095C60 *param3, const Options *options);
static void ov22_02256C38(UnkStruct_ov22_02255D44 *param0);
static void ov22_02256C48(UnkStruct_ov22_02255D44 *param0, BOOL *param1);
static void ov22_02256C70(SysTask *param0, void *param1);
static void ov22_02256DB8(UnkStruct_ov22_02255D44 *param0, BOOL *param1);
static void ov22_02256DE0(SysTask *param0, void *param1);
static BOOL ov22_02257098(UnkStruct_ov22_02256C48 *param0, int param1, int param2, int param3);
static void ov22_02256F38(DressUpPhoto *photo, UnkStruct_ov22_02257964 *param1, const TrainerInfo *info);
static void ov22_02256FD8(UnkStruct_02029C88 *param0, UnkStruct_ov22_02257964 *param1, enum PokemonContestRank contestRank, const TrainerInfo *trainerInfo);
static void ov22_02257104(UnkStruct_ov22_02255D44 *param0);
static void ov22_0225718C(UnkStruct_ov22_02255D44 *param0);
static void ov22_022571D4(UnkStruct_ov22_02255D44 *param0);
static void ov22_02257258(UnkStruct_ov22_02255D44 *param0);
static u32 ov22_02257278(UnkStruct_ov22_02255D44 *param0);
static void ov22_022575B4(UnkStruct_ov22_02255D44 *param0);
static u32 ov22_02257624(UnkStruct_ov22_02255D44 *param0);
static void ov22_022574CC(UnkStruct_ov22_02255D44 *param0, u32 param1);
static void ov22_022574E4(UnkStruct_ov22_02255D44 *param0, u32 param1);
static void ov22_022574EC(UnkStruct_ov22_02255D44 *param0);
static void ov22_022574F4(UnkStruct_ov22_02255D44 *param0, u32 param1);
static u32 ov22_0225751C(UnkStruct_ov22_02255D44 *param0, u32 param1);
static void ov22_02257524(UnkStruct_ov22_02255D44 *param0, int param1, int param2);
static void ov22_02257540(UnkStruct_ov22_02255D44 *param0);
static void ov22_02257548(UnkStruct_ov22_02255D44 *param0);
static void ov22_022572A0(UnkStruct_ov22_02255D44 *param0, u32 param1, u8 param2, u8 param3, u8 param4, u8 param5);
static void ov22_02257368(UnkStruct_ov22_02255D44 *param0, u32 param1);
static u32 ov22_022573EC(UnkStruct_ov22_02255D44 *param0, u32 param1);
static void ov22_02257498(UnkStruct_ov22_02255D44 *param0);
static void ov22_022574B0(UnkStruct_ov22_02255D44 *param0);
static void ov22_02257564(UnkStruct_ov22_02255D44 *param0);
int ov22_02257580(enum PokemonContestRank contestRank);
static void ov22_0225764C(UnkStruct_ov22_02256FD8 *param0);
static void ov22_02257658(UnkStruct_ov22_02256FD8 *param0, UnkStruct_ov22_02259560 *param1, u32 param2);
static void ov22_0225768C(UnkStruct_ov22_02256FD8 *param0);
static UnkStruct_ov22_02259560 *ov22_022576E8(UnkStruct_ov22_02256FD8 *param0, u32 param1);
static BOOL ov22_022576FC(UnkStruct_ov22_02256FD8 *param0, u32 param1);
static BOOL ov22_0225771C(UnkStruct_ov22_02256FD8_sub1 *param0, UnkStruct_ov22_02256FD8_sub1 *param1);
static void ov22_02257778(UnkStruct_ov22_02256FD8 *param0, UnkStruct_ov22_02259560 *param1, u32 param2);
static void ov22_022577A0(UnkStruct_ov22_02255D44 *param0);

int ov22_02255D44(ApplicationManager *appMan, int *param1);

int ov22_02255E50(ApplicationManager *appMan, int *param1);

int ov22_02256098(ApplicationManager *appMan, int *param1);

int VisualCompetition_Init(ApplicationManager *appMan, int *param1);

int VisualCompetition_Main(ApplicationManager *appMan, int *param1);

int VisualCompetition_Exit(ApplicationManager *appMan, int *param1);

void ov22_022566C0(UnkStruct_ov22_02255D44 *param0);

void ov22_022566EC(UnkStruct_ov22_02255D44 *param0);

void ov22_022566F4(UnkStruct_ov22_02255D44 *param0);

void ov22_02256708(UnkStruct_ov22_02255D44 *param0, Pokemon *mon, int param2, BOOL param3);

void ov22_02256790(UnkStruct_ov22_02255D44 *param0, Pokemon *mon, int param2);

void ov22_022567D8(UnkStruct_ov22_02255D44 *param0);

void ov22_022567FC(UnkStruct_ov22_02255D44 *param0);

void ov22_022568B8(UnkStruct_ov22_02255D44 *param0);

void ov22_022568DC(UnkStruct_ov22_02255D44 *param0);

void ov22_02256940(void *param0);

void ov22_02256948(UnkStruct_ov22_02255D44 *param0, int param1);

void ov22_0225698C(UnkStruct_ov22_02255D44 *param0);

void ov22_0225699C(UnkStruct_ov22_02255D44 *param0);

void ov22_02256A28(UnkStruct_ov22_02255D44 *param0);

void ov22_02256AB4(UnkStruct_ov22_02255D44 *param0);

void ov22_02256AC4(UnkStruct_ov22_02255D44 *param0);

void ov22_02256AD4(UnkStruct_ov22_02255D44 *param0);

void ov22_02256AE4(UnkStruct_ov22_02259C58 *param0, void *param1);

void ov22_02256B04(UnkStruct_ov22_02259C58 *param0, void *param1);

void ov22_02256B24(UnkStruct_ov22_02259C58 *param0, void *param1);

void ov22_02256B44(UnkStruct_ov22_02259C58 *param0, void *param1);

void ov22_02256B78(UnkStruct_ov22_02259C58 *param0, void *param1);

void ov22_02256BAC(UnkStruct_ov22_02255D44 *param0, const Options *options);

void ov22_02256BF4(UnkStruct_ov22_02255D44 *param0, int param1, int param2, UnkStruct_02095C60 *param3, const Options *options);

void ov22_02256C38(UnkStruct_ov22_02255D44 *param0);

void ov22_02256C48(UnkStruct_ov22_02255D44 *param0, BOOL *param1);

void ov22_02256C70(SysTask *param0, void *param1);

void ov22_02256DB8(UnkStruct_ov22_02255D44 *param0, BOOL *param1);

void ov22_02256DE0(SysTask *param0, void *param1);

void ov22_02256F38(DressUpPhoto *photo, UnkStruct_ov22_02257964 *param1, const TrainerInfo *info);

void ov22_02256FD8(UnkStruct_02029C88 *param0, UnkStruct_ov22_02257964 *param1, enum PokemonContestRank contestRank, const TrainerInfo *trainerInfo);

BOOL ov22_02257098(UnkStruct_ov22_02256C48 *param0, int param1, int param2, int param3);

void ov22_02257104(UnkStruct_ov22_02255D44 *param0);

void ov22_0225718C(UnkStruct_ov22_02255D44 *param0);

void ov22_022571D4(UnkStruct_ov22_02255D44 *param0);

void ov22_02257258(UnkStruct_ov22_02255D44 *param0);

u32 ov22_02257278(UnkStruct_ov22_02255D44 *param0);

void ov22_022572A0(UnkStruct_ov22_02255D44 *param0, u32 param1, u8 param2, u8 param3, u8 param4, u8 param5);

void ov22_02257368(UnkStruct_ov22_02255D44 *param0, u32 param1);

u32 ov22_022573EC(UnkStruct_ov22_02255D44 *param0, u32 param1);

void ov22_02257498(UnkStruct_ov22_02255D44 *param0);

void ov22_022574B0(UnkStruct_ov22_02255D44 *param0);

void ov22_022574CC(UnkStruct_ov22_02255D44 *param0, u32 param1);

void ov22_022574E4(UnkStruct_ov22_02255D44 *param0, u32 param1);

void ov22_022574EC(UnkStruct_ov22_02255D44 *param0);

void ov22_022574F4(UnkStruct_ov22_02255D44 *param0, u32 param1);

u32 ov22_0225751C(UnkStruct_ov22_02255D44 *param0, u32 param1);

void ov22_02257524(UnkStruct_ov22_02255D44 *param0, int param1, int param2);

void ov22_02257540(UnkStruct_ov22_02255D44 *param0);

void ov22_02257548(UnkStruct_ov22_02255D44 *param0);

void ov22_02257564(UnkStruct_ov22_02255D44 *param0);

int ov22_02257580(enum PokemonContestRank contestRank);

void ov22_022575B4(UnkStruct_ov22_02255D44 *param0);

u32 ov22_02257624(UnkStruct_ov22_02255D44 *param0);

void ov22_0225764C(UnkStruct_ov22_02256FD8 *param0);

void ov22_02257658(UnkStruct_ov22_02256FD8 *param0, UnkStruct_ov22_02259560 *param1, u32 param2);

void ov22_0225768C(UnkStruct_ov22_02256FD8 *param0);

UnkStruct_ov22_02259560 *ov22_022576E8(UnkStruct_ov22_02256FD8 *param0, u32 param1);

BOOL ov22_022576FC(UnkStruct_ov22_02256FD8 *param0, u32 param1);

BOOL ov22_0225771C(UnkStruct_ov22_02256FD8_sub1 *param0, UnkStruct_ov22_02256FD8_sub1 *param1);

void ov22_02257778(UnkStruct_ov22_02256FD8 *param0, UnkStruct_ov22_02259560 *param1, u32 param2);

void ov22_022577A0(UnkStruct_ov22_02255D44 *param0);

void ov22_022577EC(u32 param0, u32 param1, u32 param2, u32 param3, u32 param4, int *param5, int *param6);

/* D/P ov17_021D83E4 = Platinum ov22_02255D44 (ov22_02255D44.c); D/P ov17_021D8DA8 has no BOOL param3 */
void ov17_021D8DA8(UnkStruct_ov22_02255D44 *param0, Pokemon *mon, int param2);
int ov17_021D83E4(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov22_02255D44 *v0;
    u32 v1;
    UnkStruct_0203DA00 *v2;

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_13, 0x20000);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_14, 0x40000);

    v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov22_02255D44), HEAP_ID_13);
    memset(v0, 0, sizeof(UnkStruct_ov22_02255D44));

    SetVBlankCallback(ov22_02256940, v0);
    DisableHBlank();

    v2 = ApplicationManager_Args(appMan);
    v0->options = v2->options;
    EnableTouchPad();
    v1 = InitializeTouchPad(4);

    if (v1 != 1) {
        (void)0;
    }

    ov22_0225894C(v2->fashionCase, &v0->unk_1E8);
    ov22_022566C0(v0);
    ov22_02259484(&v0->unk_3C0, 700 + 1 + 18, HEAP_ID_13);

    v0->unk_3C8 = ov22_02254DE0(700, HEAP_ID_13);

    ov17_021D8DA8(v0, v2->pokemon, 10);
    ov22_022567FC(v0);
    ov22_02256948(v0, 0);
    ov22_0225699C(v0);
    ov22_02256BAC(v0, v2->options);
    ov22_022589E0(&v0->unk_4FC, &v0->unk_458, &v0->unk_3CC, &v0->unk_00, &v0->unk_5C4, 1);

    v0->unk_714 = YesNoTouchMenu_New(HEAP_ID_13);
    v0->unk_718 = Window_New(HEAP_ID_13, 1);
    v0->unk_70C = 0;

    Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_53, SEQ_NONE, 0);

    return 1;
}

/* D/P ov17_021D84F0 = Platinum ov22_02255E50 (ov22_02255D44.c), D/P differences: 26, 385,=>26, 337, */
int ov17_021D84F0(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov22_02255D44 *v0 = ApplicationManager_Data(appMan);
    int v1 = 0;
    UnkStruct_0203DA00 *v2 = ApplicationManager_Args(appMan);

    switch (*param1) {
    case 0:
    case 1:
        StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_UNK_5, FADE_TYPE_UNK_5, COLOR_BLACK, 6, 1, HEAP_ID_13);
        (*param1) = 2;
        break;
    case 2:
        if (IsScreenFadeDone()) {
            (*param1)++;
        }
        break;
    case 3:
        if (v2->unk_1C == 1) {
            RenderControlFlags_SetSpeedUpOnTouch(TRUE);

            v0->unk_73C = ov22_0225A660(&v0->unk_5C4, 26, 337, 47);
            (*param1)++;
        } else {
            (*param1) = 6;
        }
        break;
    case 4:
        if (Text_IsPrinterActive(v0->unk_73C) == 0) {
            ov22_0225A6A0(&v0->unk_5C4);
            (*param1)++;
        }
        break;
    case 5:
        if ((gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) | (gSystem.touchPressed)) {
            ov22_0225A628(&v0->unk_5C4, 26, 337, 48);
            RenderControlFlags_SetSpeedUpOnTouch(FALSE);
            (*param1)++;
        }
        break;
    case 6:
        if (v0->unk_70C == 3) {
            ov22_02256C48(v0, &v0->unk_710);

            (*param1) = 7;
        }

        ov22_0225890C(&v0->unk_4FC);
        ov22_02257564(v0);
        ov22_0225A610(&v0->unk_5C4);
        ov22_02256AC4(v0);
        break;
    case 7:
        if (v0->unk_710) {
            v0->unk_710 = 0;
            (*param1) = 8;
            v0->unk_70C = 4;
            ov22_0225AF44(&v0->unk_4E0, &v0->unk_458, 14);
        }
        break;
    case 8:
        if (v0->unk_70C == 9) {
            ov22_02256DB8(v0, &v0->unk_710);
            (*param1) = 10;
            break;
        }

        if (v0->unk_70C == 8) {
            (*param1) = 9;
            v0->unk_70C = 5;
            ov22_022575B4(v0);
            break;
        }

        v0->unk_70C = ov22_02257278(v0);
        ov22_0225AF68(&v0->unk_4E0);

        break;
    case 9:
        if (v0->unk_70C == 6) {
            v0->unk_71C = 1;
            (*param1) = 11;
            break;
        }

        if (v0->unk_70C == 7) {
            v0->unk_71C = 0;
            (*param1) = 11;
            break;
        }

        v0->unk_70C = ov22_02257624(v0);
        ov22_0225AF68(&v0->unk_4E0);
        break;
    case 10:
        if (v0->unk_710) {
            v0->unk_710 = 0;
            (*param1) = 6;
            v0->unk_70C = 0;

            ov22_0225AF74(&v0->unk_4E0);
        }
        break;
    case 11:
        StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_13);
        (*param1)++;
        break;
    case 12:
        if (IsScreenFadeDone()) {
            (*param1) = 0;
            v0->unk_70C = 10;
            v1 = 1;
            ov22_0225AF74(&v0->unk_4E0);
        }
        break;
    }

    ov22_022566EC(v0);
    return v1;
}

/* D/P ov17_021D8DA8 = Platinum ov22_02256708 (ov22_02255D44.c) without the BOOL param3 (D/P always uses ov22_02257998) */
void ov17_021D8DA8(UnkStruct_ov22_02255D44 *param0, Pokemon *mon, int param2);
void ov17_021D8DA8(UnkStruct_ov22_02255D44 *param0, Pokemon *mon, int param2);

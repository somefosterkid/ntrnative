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

/* D/P VisualCompetition_Main: Platinum VisualCompetition_Main; the D/P ov22_0225A628 call passes 337 (Platinum 385) */
int VisualCompetition_Main(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov22_02255D44 *v0 = ApplicationManager_Data(appMan);
    int v1 = 0;
    int v2;

    switch (*param1) {
    case 0:
        Sound_FadeOutBGM(127 / 3, 30);
        (*param1)++;
        break;
    case 1:
        if (Sound_IsFadeActive() == FALSE) {
            (*param1)++;
        }
        break;
    case 2:
        ov22_02257104(v0);
        ov22_02257524(v0, 0, v0->unk_720);

        if (v0->unk_728 != 3) {
            v0->unk_73C = ov22_0225751C(v0, 26);
        } else {
            v0->unk_73C = ov22_0225751C(v0, 28);
        }

        (*param1)++;
        break;
    case 3:

        if (Text_IsPrinterActive(v0->unk_73C) == 0) {
            ov22_02257540(v0);
            (*param1)++;
        }
        break;
    case 4:
        v0->unk_73C = ov22_0225751C(v0, 29 + v0->unk_730);
        (*param1)++;
        break;
    case 5:
        if (Text_IsPrinterActive(v0->unk_73C) == 0) {
            ov22_02257540(v0);
            (*param1)++;
        }
        break;
    case 6:
        if (v0->unk_728 != 3) {
            v0->unk_73C = ov22_0225751C(v0, 42);
        } else {
            v0->unk_73C = ov22_0225751C(v0, 41);
        }

        (*param1)++;
        break;
    case 7:
        if (Text_IsPrinterActive(v0->unk_73C) == 0) {
            ov22_02257540(v0);
            (*param1)++;
        }
        break;
    case 8:
        if (v0->unk_734->unk_16) {
            CommTiming_StartSync(2);
        }
        (*param1)++;
        break;
    case 9:
        if (v0->unk_734->unk_16) {
            if (CommTiming_IsSyncState(2)) {
                (*param1)++;
            }
        } else {
            (*param1)++;
        }
        break;
    case 10:
        ov22_0225718C(v0);
        Sound_PlayEffect(SEQ_SE_DP_CON_016_sseq);
        (*param1)++;
        break;
    case 11:
        StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_CIRCLE_IN, FADE_TYPE_TOP_HALF_CIRCLE_IN, COLOR_BLACK, 6, 1, HEAP_ID_13);
        (*param1)++;
        break;
    case 12:
        if (IsScreenFadeDone()) {
            Sound_SetSceneAndPlayBGM(SOUND_SCENE_7, SEQ_CO_DRESS_sseq, 0);
            (*param1)++;
        }
        break;
    case 13:
        if (v0->unk_70C == 3) {
            sub_02095CA8(v0->unk_734, 1);

            if (v0->unk_734->unk_16) {
                ov22_0225A628(&v0->unk_5C4, 26, 337, 46);
            }

            (*param1) = 14;
            break;
        }

        v2 = ov22_0225A6C4(&v0->unk_5C4);

        if (0 == v2) {
            (*param1) = 15;
            Sound_PlayEffect(SEQ_SE_DP_MAZYO_sseq);
        }

        ov22_0225890C(&v0->unk_4FC);
        ov22_02257564(v0);
        ov22_0225A610(&v0->unk_5C4);
        ov22_02256AC4(v0);
        break;
    case 14:
        v2 = ov22_0225A6C4(&v0->unk_5C4);

        if (0 == v2) {
            (*param1) = 15;
            Sound_PlayEffect(SEQ_SE_DP_MAZYO_sseq);
        }

        ov22_02257564(v0);
        ov22_0225A610(&v0->unk_5C4);
        ov22_022577A0(v0);
        break;
    case 15:
        ov22_0225A610(&v0->unk_5C4);

        if (ov22_0225A6D4(&v0->unk_5C4)) {
            (*param1) = 19;
        }
        break;
    case 19:
        if (Sound_IsEffectPlaying(1664) == 1) {
            break;
        }

        StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_UNK_26, FADE_TYPE_UNK_26, COLOR_BLACK, 6, 1, HEAP_ID_13);
        Sound_PlayEffect(SEQ_SE_DP_CON_017_sseq);
        (*param1)++;
        break;
    case 20:
        if (IsScreenFadeDone()) {
            (*param1) = 0;
            v0->unk_70C = 10;
            v1 = 1;

            GX_SetVisibleWnd(GX_WNDMASK_NONE);
            ov22_02257AB0(&v0->unk_458, -(8 * 8), 5 * 8);
        }
        break;
    }

    ov22_022566EC(v0);

    return v1;
}

int VisualCompetition_Exit(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov22_02255D44 *v0 = ApplicationManager_Data(appMan);
    u32 v1;
    VisualCompetitionAppArgs *appArgs = ApplicationManager_Args(appMan);

    ov22_02256FD8(appArgs->unk_04, &v0->unk_458, v0->contestRank, appArgs->trainerInfo);

    YesNoTouchMenu_Free(v0->unk_714);
    Windows_Delete(v0->unk_718, 1);

    ov22_02256C38(v0);
    ov22_02258A34(&v0->unk_4FC);
    ov22_02256AB4(v0);
    ov22_0225698C(v0);
    ov22_022567D8(v0);
    ov22_022568B8(v0);
    ov22_02254E0C(v0->unk_3C8);

    v0->unk_3C8 = NULL;

    ov22_022594AC(&v0->unk_3C0);
    ov22_022566F4(v0);

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();

    v1 = DisableTouchPad();
    GF_ASSERT(v1 == 1);

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_13);
    Heap_Destroy(HEAP_ID_14);
    LockTextSpeed();
    NetworkIcon_Destroy();

    return 1;
}

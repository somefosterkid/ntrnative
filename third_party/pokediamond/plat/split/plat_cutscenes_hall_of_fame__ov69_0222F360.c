#include "cutscenes/hall_of_fame.h"

#include <nitro.h>

#include "constants/versions.h"

#include "struct_defs/hall_of_fame_display_data.h"
#include "struct_defs/sprite_animation_frame.h"

#include "bg_window.h"
#include "camera.h"
#include "character_sprite.h"
#include "enums.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "party.h"
#include "play_time.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"

#include "res/text/bank/hall_of_fame.h"

#define ROW_HEIGHT 16

#define POKEMON_FRAME_WIDTH  96
#define POKEMON_FRAME_HEIGHT 128
#define PLAYER_FRAME_HEIGHT  144

#define VIEWPORT_X_MIN 0
#define VIEWPORT_X_MAX 255
#define VIEWPORT_Y_MIN 0
#define VIEWPORT_Y_MAX 191

#define NUM_CONFETTI 48

#define MAX_SPOTLIGHT_TASKS 8

typedef struct HallOfFameMovement {
    fx32 start;
    fx32 stepSize;
    fx32 end;
    int numSteps;
    BOOL done;
} HallOfFameMovement;

typedef struct HallOfFameMan {
    int state;
    int monCount;
    int delay;
    HallOfFameDisplayData *displayData;
    BgConfig *bgConfig;
    Window window;
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    Sprite *monSprites[MAX_PARTY_SIZE];
    Sprite *sprite;
    void *unk_1D0;
    void *unk_1D4;
    SpriteAnimFrame animFrames[MAX_PARTY_SIZE][MAX_ANIMATION_FRAMES];
    int slotIndexes[MAX_PARTY_SIZE];
    int species[MAX_PARTY_SIZE];
    u32 forms[MAX_PARTY_SIZE];
    u8 unk_310[6400];
    Camera *camera;
    VecFx32 position;
    CameraAngle cameraAngle;
    SysTask *task_1C28;
    SysTask *taskSpotlights;
    SysTask *taskConfetti;
    SysTask *tasks[4];
    StringTemplate *strTemplate;
    String *string_1C30;
    String *string_1C4C;
    MessageLoader *msgLoaderHallOfFame;
    NARC *narc;
} HallOfFameMan;

typedef struct HallOfFameConfetti {
    int color;
    int unk_04;
    VecFx16 unk_08[4];
    VecFx16 unk_20;
    VecFx16 unk_26;
    MtxFx44 pDst;
    BOOL unk_6C;
} HallOfFameConfetti;

typedef struct HallOfFameConfettiAnimation {
    BOOL active;
    volatile BOOL unk_04;
    HallOfFameConfetti confetti[48];
    GXDLInfo info;
    u32 unk_151C[7680];
    u32 unk_8D1C;
    int unk_8D20;
    MtxFx44 pDst;
} HallOfFameConfettiAnimation;

typedef struct HallOfFameTask {
    void *data;
    SysTask **task;
} HallOfFameTask;

typedef struct HallOfFamePokemonSprite {
    HallOfFameTask hallOfFameTask;
    Sprite *sprite;
    VecFx32 position;
    HallOfFameMovement movement;
} HallOfFamePokemonSprite;

typedef struct HallOfFamePlayerSprite {
    HallOfFameTask hallOfFameTask;
    Sprite *sprite;
    VecFx32 position;
    HallOfFameMovement movement;
} HallOfFamePlayerSprite;

typedef struct HallOfFameFrameSliderHorizontal {
    HallOfFameTask hallOfFameTask;
    HallOfFameMovement movement;
} HallOfFameFrameSliderHorizontal;

typedef struct HallOfFameFrameSliderVertical {
    HallOfFameTask hallOfFameTask;
    HallOfFameMovement movement;
    int left;
    int right;
    int height;
} HallOfFameFrameSliderVertical;

typedef struct HallOfFameFrameExpander {
    HallOfFameTask hallOfFameTask;
    HallOfFameMovement movementLeft;
    HallOfFameMovement movementRight;
    int top;
    int bottom;
} HallOfFameFrameExpander;

typedef struct HallOfFameSliderToBlack {
    HallOfFameTask hallOfFameTask;
    HallOfFameMovement movementTop;
    HallOfFameMovement movementBottom;
    int left;
    int right;
} HallOfFameSliderToBlack;

typedef struct HallOfFamePokemonAnimation {
    HallOfFameTask hallOfFameTask;
    Sprite *sprite;
    const SpriteAnimFrame *animFrame;
    PokemonSpriteTaskAnim anim;
    NNSG2dImageProxy imageProxies[2];
    BOOL playCry;
    int species;
    u32 form;
} HallOfFamePokemonAnimation;

typedef struct HallOfFamePokemonTextAdder {
    HallOfFameTask hallOfFameTask;
    HallOfFameMan *hallOfFameMan;
    BgConfig *bgConfig;
    Window *window;
    StringTemplate *strTemplate;
    String *string_18;
    String *string_1C;
    MessageLoader *msgLoader;
    Pokemon *mon;
    const TrainerInfo *trainerInfo;
    int xPosition;
    int delay;
    int state;
} HallOfFamePokemonTextAdder;

typedef struct HallOfFamePokemonTextRemover {
    HallOfFameTask hallOfFameTask;
    HallOfFameMan *hallOfFameMan;
    BgConfig *bgConfig;
    Window *window;
    HallOfFameMovement movement;
    int state;
    int bgLayer;
} HallOfFamePokemonTextRemover;

typedef struct HallOfFamePartySprites {
    HallOfFameTask hallOfFameTask;
    Sprite **sprites;
    HallOfFameMan *hallOfFameMan;
    int monIndex;
    int monCount;
    int delay;
    HallOfFameMovement movements[6];
    VecFx32 positions[6];
} HallOfFamePartySprites;

typedef struct HallOfFameSpotlights {
    GXDLInfo info;
    u32 ptr[512];
    u32 ptrSize;
    SysTask *tasks[MAX_SPOTLIGHT_TASKS];
    SysTask *task;
    int taskID;
    HallOfFameMan *hallOfFameMan;
} HallOfFameSpotlights;

typedef struct {
    GXDLInfo *info;
    u32 unk_04[512];
    u32 unk_804;
    fx32 unk_808;
    fx32 unk_80C;
    int color;
    int unk_814;
    fx16 unk_818;
    VecFx16 unk_81A;
    VecFx16 unk_820;
    VecFx16 unk_826;
    VecFx16 unk_82C;
    HallOfFameMan *hallOfFameMan;
} UnkStruct_ov86_0223CAE4;

static void inline inline_ov86_0223CB74(UnkStruct_ov86_0223CAE4 *wk);
BOOL HallOfFame_State_FadeIn(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_FadeOut(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_ShowIndividualPokemon(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_ShowPartyAndPlayer(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_State_WipeToBlack(HallOfFameMan *hallOfFameMan);
BOOL HallOfFame_IsSysTaskDone(HallOfFameMan *hallOfFameMan, int taskID);
void ov86_0223B6CC(SysTask *task, void *data);
SysTask *HallOfFame_ExecuteSysTaskOnVBlank(SysTaskFunc callback, void *param, int priority);
void ov86_0223B74C(HallOfFameMan *hallOfFameMan);
void ov86_0223B8C4(HallOfFameMan *hallOfFameMan);
void ov86_0223B900(HallOfFameMan *hallOfFameMan);
void HallOfFame_InitCamera(HallOfFameMan *hallOfFameMan);
void HallOfFame_DeleteCamera(HallOfFameMan *hallOfFameMan);
void ov86_0223BA44(HallOfFameMan *hallOfFameMan);
void ov86_0223BAC8(HallOfFameMan *hallOfFameMan, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank, NARC *narc);
void HallOfFame_DeleteSprites(HallOfFameMan *hallOfFameMan);
void HallOfFame_ShowPokemonSprite(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_SlideInPokemonSprite(SysTask *task, void *data);
void HallOfFame_ShowPlayerSprite(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_SlideInPlayerSprite(SysTask *task, void *data);
void HallOfFame_SlideFrameHorizontal(SysTask *task, void *data);
void HallOfFame_SlideFrameVertical(SysTask *task, void *data);
void HallOfFame_ExpandFrameHorizontal(SysTask *task, void *data);
void HallOfFame_SlideToBlack(SysTask *task, void *data);
void HallOfFame_ShowPokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_RemovePokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_ShowPlayerFrame(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_ExpandFrame(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_WipeToBlack(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_InitPokemonAnimation(HallOfFameMan *hallOfFameMan, int monIndex, BOOL playCry, int taskID);
void HallOfFame_PlayPokemonAnimation(SysTask *task, void *data);
void HallOfFame_ShowPokemonText(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);
void HallOfFame_PrintPokemonText(SysTask *task, void *data);
void HallOfFame_RemovePokemonText(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_SlideOutPokemonText(SysTask *task, void *data);
void HallOfFame_ShowPlayerText(HallOfFameMan *hallOfFameMan);
void HallOfFame_ShowPartySprites(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_SlideInPartySprites(SysTask *task, void *data);
SysTask *HallOfFame_InitSpotlightsTask(HallOfFameMan *hallOfFameMan);
void ov86_0223CA10(SysTask *task, void *data);
void ov86_0223CA64(SysTask *task, void *data);
void ov86_0223CAA0(SysTask *task, fx16 param1, fx32 param2);
void ov86_0223CB74(SysTask *task, void *data);
void ov86_0223CD00(SysTask *task);
void HallOfFame_FreeSpotlightTasks(SysTask *task);
BOOL ov86_0223CD80(void);
SysTask *HallOfFame_InitConfettiTask(HallOfFameMan *hallOfFameMan);
void HallOfFame_SysTaskDone(SysTask *task);
void HallOfFame_SetConfettiActive(SysTask *task);
void HallOfFame_DoConfettiAnimation(SysTask *task, void *data);
void ov86_0223D220(SysTask *task);
void HallOfFameMovement_Init(HallOfFameMovement *movement, fx32 start, fx32 end, int numSteps);
fx32 HallOfFameMovement_Run(HallOfFameMovement *movement);
BOOL HallOfFameMovement_IsDone(HallOfFameMovement *movement);
int HallOfFame_GetMetStringIndex(HallOfFameMan *hallOfFameMan, Pokemon *mon, const TrainerInfo *trainerInfo);
SysTask *ov86_0223CAE4(HallOfFameSpotlights *spotlights, fx16 param1, fx32 param2, int taskID);

BOOL HallOfFameManager_Init(ApplicationManager *appMan, int *state);

BOOL HallOfFameManager_Exit(ApplicationManager *appMan, int *state);

BOOL HallOfFameManager_Main(ApplicationManager *appMan, int *state);

BOOL HallOfFame_State_FadeIn(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_FadeOut(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_ShowIndividualPokemon(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_ShowPartyAndPlayer(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_State_WipeToBlack(HallOfFameMan *hallOfFameMan);

BOOL HallOfFame_IsSysTaskDone(HallOfFameMan *hallOfFameMan, int taskID);

void ov86_0223B6CC(SysTask *task, void *data);

SysTask *HallOfFame_ExecuteSysTaskOnVBlank(SysTaskFunc callback, void *param, int priority);

void ov86_0223B74C(HallOfFameMan *hallOfFameMan);

void ov86_0223B8C4(HallOfFameMan *hallOfFameMan);

void ov86_0223B900(HallOfFameMan *hallOfFameMan);

void HallOfFame_InitCamera(HallOfFameMan *hallOfFameMan);

void HallOfFame_DeleteCamera(HallOfFameMan *hallOfFameMan);

void ov86_0223BA44(HallOfFameMan *hallOfFameMan);

void ov86_0223BAC8(HallOfFameMan *hallOfFameMan, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank, NARC *narc);

void HallOfFame_DeleteSprites(HallOfFameMan *hallOfFameMan);

void HallOfFameTask_Finish(SysTask *task, void *data);

void HallOfFameTask_Init(HallOfFameTask *hallOfFameTask, void *data, SysTask **task);

void HallOfFameTask_FinishAfterVBlank(HallOfFameTask *hallOfFameTask);

void HallOfFame_ShowPokemonSprite(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_SlideInPokemonSprite(SysTask *task, void *data);

void HallOfFame_ShowPlayerSprite(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_SlideInPlayerSprite(SysTask *task, void *data);

void HallOfFame_SlideFrameHorizontal(SysTask *task, void *data);

void HallOfFame_SlideFrameVertical(SysTask *task, void *data);

void HallOfFame_ExpandFrameHorizontal(SysTask *task, void *data);

void HallOfFame_SlideToBlack(SysTask *task, void *data);

void HallOfFame_ShowPokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_RemovePokemonFrame(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_ShowPlayerFrame(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_ExpandFrame(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_WipeToBlack(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_InitPokemonAnimation(HallOfFameMan *hallOfFameMan, int monIndex, BOOL playCry, int taskID);

void HallOfFame_PlayPokemonAnimation(SysTask *task, void *data);

void HallOfFame_ShowPokemonText(HallOfFameMan *hallOfFameMan, int monIndex, int taskID);

void HallOfFame_PrintTextAtRow(HallOfFamePokemonTextAdder *textAdder, int yOffset);

void HallOfFame_LoadPokemonText(HallOfFamePokemonTextAdder *textAdder);

void HallOfFame_LoadMetString(HallOfFamePokemonTextAdder *textAdder);

void HallOfFame_PrintPokemonText(SysTask *task, void *data);

void HallOfFame_RemovePokemonText(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_SlideOutPokemonText(SysTask *task, void *data);

void HallOfFame_ShowPlayerText(HallOfFameMan *hallOfFameMan);

void HallOfFame_ShowPartySprites(HallOfFameMan *hallOfFameMan, int taskID);

void HallOfFame_SlideInPartySprites(SysTask *task, void *data);

extern u32 Unk_ov86_0223D564;
extern BOOL Unk_ov86_0223D540;

SysTask *HallOfFame_InitSpotlightsTask(HallOfFameMan *hallOfFameMan);

void ov86_0223CA10(SysTask *task, void *data);

void ov86_0223CA64(SysTask *task, void *data);

void ov86_0223CAA0(SysTask *task, fx16 param1, fx32 param2);

SysTask *ov86_0223CAE4(HallOfFameSpotlights *spotlights, fx16 param1, fx32 param2, int taskID);

static void inline inline_ov86_0223CB74(UnkStruct_ov86_0223CAE4 *param0)
{
    int v0 = param0->unk_808 >> FX32_SHIFT;
    fx32 v1 = param0->unk_818 + FX_Mul(CalcCosineDegrees(v0), 10240);
    fx32 v2 = FX_Mul(CalcSineDegrees(v0), 10240) - FX16_ONE;

    VEC_Fx16Set(&(param0->unk_826), v1 - 576, v2, 0);
    VEC_Fx16Set(&(param0->unk_82C), v1 + 576, v2, 0);
}

void ov86_0223CB74(SysTask *task, void *data);

void ov86_0223CD00(SysTask *task);

void HallOfFame_FreeSpotlightTasks(SysTask *task);

BOOL ov86_0223CD80(void);

SysTask *HallOfFame_InitConfettiTask(HallOfFameMan *hallOfFameMan);

void HallOfFame_SysTaskDone(SysTask *task)
{
    if (task) {
        Heap_Free(SysTask_GetParam(task));
        SysTask_Done(task);
    }
}

void HallOfFame_SetConfettiActive(SysTask *task)
{
    if (task) {
        HallOfFameConfettiAnimation *confettiAnim = SysTask_GetParam(task);
        confettiAnim->active = TRUE;
    }
}

void HallOfFame_DoConfettiAnimation(SysTask *task, void *data)
{
    HallOfFameConfettiAnimation *confettiAnim = data;

    if (confettiAnim->active) {
        int i, v2;

        G3_BeginMakeDL(&confettiAnim->info, confettiAnim->unk_151C, sizeof(confettiAnim->unk_151C));
        G3B_PolygonAttr(&confettiAnim->info, GX_LIGHTMASK_01, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 63, 31, 0);
        G3B_MaterialColorDiffAmb(&confettiAnim->info, GX_RGB(20, 20, 20), GX_RGB(0, 0, 0), 0);

        for (i = 0; i < NUM_CONFETTI; i++) {
            confettiAnim->confetti[i].unk_08[3].y -= 85;

            if (confettiAnim->confetti[i].unk_08[3].y <= -4096) {
                confettiAnim->confetti[i].unk_08[3].y = 4096 - (-4096 - confettiAnim->confetti[i].unk_08[3].y);
            }

            confettiAnim->confetti[i].unk_08[0].y = confettiAnim->confetti[i].unk_08[3].y - (205 * 2);
            confettiAnim->confetti[i].unk_08[1].y = confettiAnim->confetti[i].unk_08[0].y;
            confettiAnim->confetti[i].unk_08[2].y = confettiAnim->confetti[i].unk_08[3].y;

            VEC_Fx16Add(&confettiAnim->confetti[i].unk_20, &confettiAnim->confetti[i].unk_26, &confettiAnim->confetti[i].unk_20);

            MTX_Identity44(&(confettiAnim->confetti[i].pDst));
            MTX_TransApply44(&(confettiAnim->confetti[i].pDst), &(confettiAnim->confetti[i].pDst), confettiAnim->confetti[i].unk_08[0].x, confettiAnim->confetti[i].unk_08[0].y, confettiAnim->confetti[i].unk_08[0].z);

            G3B_LightColor(&(confettiAnim->info), GX_LIGHTID_0, GX_RGB(11, 11, 11));
            G3B_LightColor(&(confettiAnim->info), GX_LIGHTID_1, confettiAnim->confetti[i].color);

            VecFx16 v3;

            VEC_Fx16Set(&v3, 0, FX16_ONE - 1, -FX16_ONE + 1);
            VEC_Fx16Normalize(&v3, &v3);

            G3B_LightVector(&confettiAnim->info, GX_LIGHTID_0, v3.x, v3.y, v3.z);

            VEC_Fx16Set(&v3, 0, -FX16_ONE + 1, FX16_ONE - 1);
            VEC_Fx16Normalize(&v3, &v3);

            G3B_LightVector(&confettiAnim->info, GX_LIGHTID_1, v3.x, v3.y, v3.z);

            MtxFx44 pDst;

            MTX_RotX44(&pDst, FX_SinIdx((u16)(confettiAnim->confetti[i].unk_20.x)), FX_CosIdx((u16)(confettiAnim->confetti[i].unk_20.x)));
            MTX_Concat44(&pDst, &(confettiAnim->confetti[i].pDst), &(confettiAnim->confetti[i].pDst));

            MTX_RotY44(&pDst, FX_SinIdx((u16)(confettiAnim->confetti[i].unk_20.y)), FX_CosIdx((u16)(confettiAnim->confetti[i].unk_20.y)));
            MTX_Concat44(&pDst, &(confettiAnim->confetti[i].pDst), &(confettiAnim->confetti[i].pDst));

            MTX_RotZ44(&pDst, FX_SinIdx((u16)(confettiAnim->confetti[i].unk_20.z)), FX_CosIdx((u16)(confettiAnim->confetti[i].unk_20.z)));
            MTX_Concat44(&pDst, &(confettiAnim->confetti[i].pDst), &(confettiAnim->confetti[i].pDst));

            G3B_MaterialColorSpecEmi(&confettiAnim->info, GX_RGB(31, 31, 31), confettiAnim->confetti[i].color, 0);
            G3B_PushMtx(&confettiAnim->info);
            G3B_LoadMtx44(&confettiAnim->info, &(confettiAnim->confetti[i].pDst));
            G3B_Begin(&confettiAnim->info, GX_BEGIN_QUADS);

            G3B_Normal(&confettiAnim->info, 0, 0, -FX16_ONE + 1);
            G3B_Vtx(&confettiAnim->info, -156, -205, 0);
            G3B_Vtx(&confettiAnim->info, 156, -205, 0);
            G3B_Vtx(&confettiAnim->info, 156, 205, 0);
            G3B_Vtx(&confettiAnim->info, -156, 205, 0);

            G3B_End(&confettiAnim->info);
            G3B_PopMtx(&confettiAnim->info, 1);
        }

        confettiAnim->unk_8D1C = G3_EndMakeDL(&confettiAnim->info);
        DC_FlushRange(confettiAnim->unk_151C, confettiAnim->unk_8D1C);

        GF_ASSERT(confettiAnim->unk_8D1C < sizeof(confettiAnim->unk_151C));
        confettiAnim->unk_04 = 1;
    }
}

void ov86_0223D220(SysTask *task)
{
    if (task) {
        HallOfFameConfettiAnimation *confettiAnim = SysTask_GetParam(task);

        if (confettiAnim->unk_04) {
            G3_PushMtx();
            MI_SendGXCommand(3, confettiAnim->unk_151C, confettiAnim->unk_8D1C);
            G3_PopMtx(1);
            confettiAnim->unk_04 = 0;
        } else {
            (void)0;
        }
    }
}

void HallOfFameMovement_Init(HallOfFameMovement *movement, fx32 start, fx32 end, int numSteps)
{
    movement->start = start;
    movement->end = end;
    movement->stepSize = (end - start) / numSteps;
    movement->numSteps = numSteps - 1;
    movement->done = FALSE;
}

fx32 HallOfFameMovement_Run(HallOfFameMovement *movement)
{
    if (movement->numSteps) {
        movement->numSteps--;
        movement->start += movement->stepSize;
        return movement->start;
    } else {
        movement->done = TRUE;
        return movement->end;
    }
}

BOOL HallOfFameMovement_IsDone(HallOfFameMovement *movement)
{
    return movement->done;
}

int HallOfFame_GetMetStringIndex(HallOfFameMan *hallOfFameMan, Pokemon *mon, const TrainerInfo *trainerInfo);

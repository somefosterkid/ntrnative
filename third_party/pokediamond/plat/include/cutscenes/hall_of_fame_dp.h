#ifndef POKEDIAMOND_CUTSCENES_HALL_OF_FAME_DP_H
#define POKEDIAMOND_CUTSCENES_HALL_OF_FAME_DP_H

#include <nitro.h>

#include "nnsys/g2d/fmt/g2d_Anim_data.h"
#include "nnsys/g2d/fmt/g2d_Cell_data.h"

#include "struct_defs/hall_of_fame_display_data.h"
#include "struct_defs/sprite_animation_frame.h"

#include "bg_window.h"
#include "camera.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"

// Private to the Diamond/Pearl hall_of_fame pieces: the D/P layout of the Platinum-private
// hall_of_fame.c types. Include after bg_window.h, camera.h, sprite.h, sys_task.h, message.h, string_gf.h,
// string_template.h, pokemon_sprite.h and the struct_defs headers named in the pieces.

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
    void *cellBankBuffer; // D/P: the NCER/NANR file buffers (Platinum: unk_1D0/unk_1D4)
    void *animBankBuffer;
    // D/P: 5 anim frames per mon, no forms[] (species only)
    SpriteAnimFrame animFrames[MAX_PARTY_SIZE][5];
    int slotIndexes[MAX_PARTY_SIZE];
    int species[MAX_PARTY_SIZE];
    u8 objCharBuffer[2][3200];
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

#endif

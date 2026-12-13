// D/P layout layer (METHOD.md "D/P layout layer"): Platinum battle/battle_subscreen.h with the D/P BattleSubscreen layout (proved from ov11_022584D4 and friends, see the checks below).
#ifndef POKEPLATINUM_BATTLE_BATTLE_SUBSCREEN_H
#define POKEPLATINUM_BATTLE_BATTLE_SUBSCREEN_H

#include <stddef.h>
#include "constants/battle.h"
#include "constants/moves.h"
#include "constants/pokemon.h"

#include "struct_decls/battle_system.h"
#include "struct_decls/font_oam.h"
#include "struct_decls/struct_02012744_decl.h"
#include "struct_decls/struct_02012B20_decl.h"

#include "battle/cursor_renderer.h"
#include "battle/indicator.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "coordinates.h"
#include "narc.h"
#include "sys_task.h"
#include "touch_screen.h"

typedef struct SubscreenTilemapRect {
    u8 top;
    u8 bottom;
    u8 left;
    u8 right;
} SubscreenTilemapRect;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
} UnusedStruct_ov16_0226A3F4;

typedef struct {
    SysTask *unk_00;
    u8 *unk_04;
    void *unk_08;
    u8 *unk_0C;
    UnusedStruct_ov16_0226A3F4 unk_10;
    u16 unk_1C;
} UnusedStruct_ov16_02268A14_sub3_sub1;

typedef struct MenuButtonPressAnimState {
    s16 phase;
    s16 waitTimer;
    union {
        struct {
            const s16 *keyframes;
            const SubscreenTilemapRect *subscreenTilemapRect;
            int selectedButton;
            u8 srcBufIndex;
            u8 fontOAMIdx;
            u8 spriteIndex;
            u8 unread;
            // D/P has no freeSprites byte: screenPos sits at +0x10 of the animation state (BattleSubscreen_ProcessActionInput strh at 0x6C4)
            CoordinatesS16 screenPos;
        } ButtonPressAnimationState;
        struct {
            UnusedStruct_ov16_02268A14_sub3_sub1 *unused_00[4];
            UnusedStruct_ov16_02268A14_sub3_sub1 *unused_10;
            NNSG2dCharacterData *unused_14;
            void *unused_18;
            int selectedTarget;
        } TargetSelectAnimationState;
    };
} MenuButtonPressAnimState;

typedef struct {
    int unk_00;
    s16 unk_04;
    s16 unk_06;
    u8 unk_08;
    u8 unk_09;
} UnusedStruct_ov16_02268A14_sub4;

typedef struct {
    const SubscreenTilemapRect *unk_00;
    u8 unk_04;
    s8 unk_05;
} UnusedStruct_ov16_02268A14_sub1;

typedef struct FontOAMEntry {
    FontOAM *fontOAM;
    CharTransferAllocation allocation;
    u16 textWidth;
} FontOAMEntry;

typedef struct PartyBallAnimState {
    s16 xOffset;
    u8 expPercent;
    u8 phase;
    u8 unused_04;
    u8 delay;
    u8 frameCount;
    u8 duration;
    u8 bounceCount;
} PartyBallAnimState;

typedef struct MenuCursor {
    u8 isActive;
    s8 y;
    s8 x;
    u8 unused_03;
} MenuCursor;

typedef struct ActionSelectData {
    u8 battlerType;
    u8 battler;
    u8 partySlot;
    u8 ballStatusBattler;
    s16 curHp;
    u16 maxHp;
} ActionSelectData;

typedef struct MoveSelectData {
    u16 moveIDs[4];
    u8 currPP[4];
    u8 maxPP[4];
    u8 battlerType;
} MoveSelectData;

typedef struct TargetMonData {
    u8 partySlot;
    u8 gender : 2;
    u8 isPresent : 1;
    u8 : 5;
    u8 stockStatus;
    u8 padding_03;
    s16 curHP;
    u16 maxHP;
} TargetMonData;

typedef struct TargetSelectData {
    TargetMonData targetMonData[MAX_BATTLERS];
    u8 battlerType;
    u8 targetingLayout;
} TargetSelectData;

typedef struct GiveUpMoveData {
    u16 move;
    u16 unused_02;
} GiveUpMoveData;

typedef union ActiveMenuData {
    ActionSelectData actionData;
    MoveSelectData moveData;
    TargetSelectData targetSelectData;
    GiveUpMoveData giveUpMoveData;
} ActiveMenuData;

typedef struct TextWindowLayout {
    Window window;
    u16 width;
    u16 height;
} TextWindowLayout;

typedef struct MoveDisplayInfo {
    u16 move[LEARNED_MOVES_MAX];
    u16 curPP[LEARNED_MOVES_MAX];
    u16 maxPP[LEARNED_MOVES_MAX];
} MoveDisplayInfo;

typedef struct MoveDisplayData {
    MoveDisplayInfo moveDisplayInfo;
    u16 *moveIcons[LEARNED_MOVES_MAX];
    TextWindowLayout moveNameWindows[LEARNED_MOVES_MAX];
    TextWindowLayout ppCountWindows[LEARNED_MOVES_MAX];
    TextWindowLayout ppLabelWindows[LEARNED_MOVES_MAX];
} MoveDisplayData;

typedef struct BattleSubscreen {
    BattleSystem *battleSys;
    SysTask *animatePartyBallsTask;
    SysTask *menuTransitionTask;
    SysTask *unused_10;
    UnusedStruct_ov16_02268A14_sub1 unused_14;
    ActiveMenuData activeMenuData;
    u16 *tilemapBuffers[7];
    u16 *subscreenPaletteBuf;
    u16 *normalMovePalBuf;
    u16 *speedUpMovePalBuf;
    SysTask *speedUpPaletteTask;
    MoveDisplayData moveDisplayData[MAX_BATTLERS];
    UnkStruct_02012744 *fontOAMManager;
    FontOAMEntry fontOAMEntry[13];
    UnkStruct_02012B20 *unused_5B8;
    ManagedSprite *playerPartyBallSprites[MAX_PARTY_SIZE];
    ManagedSprite *opponentPartyBallSprites[MAX_PARTY_SIZE];
    ManagedSprite *moveSelectSprites[LEARNED_MOVES_MAX];
    ManagedSprite *categoryIconSprites[LEARNED_MOVES_MAX];
    ManagedSprite *targetSelectPokeIconSprites[MAX_BATTLERS];
    SysTask *pokeIconAnimTasks[MAX_BATTLERS];
    PartyBallAnimState partyBallAnimState[MAX_PARTY_SIZE];
    SysTask *unused_664;
    void *unused_684; // D/P only: BattleSubscreen_IsReady tests it (ldr [r0, #0x684]) before the unused_664-style stub ov11_0225B780
    u8 unused_688[22]; // D/P only, never accessed: battlerType is at 0x69E
    u8 battlerType;
    s8 activeMenuConfigIndex;
    u8 targetingLayout;
    u8 trainerGender;
    u8 isPanelSliding;
    u8 hasCancelButton;
    u8 unused_670;
    s16 unused_672;
    u8 pulseCursorDirection;
    s16 pulseCursorBlendValue;
    SysTask *pulseCursorTask;
    MenuButtonPressAnimState menuButtonPressAnimState;
    UnusedStruct_ov16_02268A14_sub4 unused_6A0;
    s32 panelScrollPos;
    s32 slideSpeed;
    s32 targetOffset;
    CursorRenderer *cursorRenderer;
    MenuCursor cursor;
    u8 suppressActivationSfx;
    u8 isWaitingForPartner;
    struct {
        Indicator *indicator;
        u8 step;
        u8 phase;
        u8 delay;
    } catchTutorialState;
} BattleSubscreen;

#ifndef __LP64__ // D/P offsets (DS ABI only: a 64-bit host lays the pointers out wider)
// Evidence: ov11_022584D4 (BattleSubscreen_New/IsReady/SysTask_AnimatePartyBalls), ov11_02259284, ov11_0225B8B0 (cursor save), ov11_0225B794, ov11_0225ADD8.
// D/P has no suppressActivationSfxPtr (animatePartyBallsTask at 0x04, menuTransitionTask at 0x08, activeMenuData at 0x18); ball/sprite arrays sit 4 below
// Platinum up to partyBallAnimState (0x644), then 20 above from battlerType (0x69E) to the end (catchTutorialState 0x6F8).
typedef char BattleSubscreen_DPMenuTransitionTask[(offsetof(BattleSubscreen, menuTransitionTask) == 0x08) ? 1 : -1];
typedef char BattleSubscreen_DPActiveMenuData[(offsetof(BattleSubscreen, activeMenuData) == 0x18) ? 1 : -1];
typedef char BattleSubscreen_DPSubscreenPaletteBuf[(offsetof(BattleSubscreen, subscreenPaletteBuf) == 0x58) ? 1 : -1];
typedef char BattleSubscreen_DPFontOAMEntry[(offsetof(BattleSubscreen, fontOAMEntry) == 0x4CC) ? 1 : -1];
typedef char BattleSubscreen_DPPlayerPartyBallSprites[(offsetof(BattleSubscreen, playerPartyBallSprites) == 0x5D4) ? 1 : -1];
typedef char BattleSubscreen_DPPartyBallAnimState[(offsetof(BattleSubscreen, partyBallAnimState) == 0x644) ? 1 : -1];
typedef char BattleSubscreen_DPUnused684[(offsetof(BattleSubscreen, unused_684) == 0x684) ? 1 : -1];
typedef char BattleSubscreen_DPBattlerType[(offsetof(BattleSubscreen, battlerType) == 0x69E) ? 1 : -1];
typedef char BattleSubscreen_DPTargetingLayout[(offsetof(BattleSubscreen, targetingLayout) == 0x6A0) ? 1 : -1];
typedef char BattleSubscreen_DPPulseCursorTask[(offsetof(BattleSubscreen, pulseCursorTask) == 0x6AC) ? 1 : -1];
typedef char BattleSubscreen_DPMenuButtonPressAnimState[(offsetof(BattleSubscreen, menuButtonPressAnimState) == 0x6B0) ? 1 : -1];
typedef char BattleSubscreen_DPSuppressActivationSfx[(offsetof(BattleSubscreen, suppressActivationSfx) == 0x6F4) ? 1 : -1];
typedef char BattleSubscreen_DPCatchTutorialState[(offsetof(BattleSubscreen, catchTutorialState) == 0x6F8) ? 1 : -1];
typedef char BattleSubscreen_DPSize[(sizeof(BattleSubscreen) == 0x700) ? 1 : -1];
#endif

typedef struct SlideInPanelState {
    BattleSubscreen *btlSubscreen;
    SysTask *task;
    s16 xShift;
    s16 yShift;
    s16 bgXOffset;
    s16 bgYOffset;
    s16 prevBgYOffset;
    u8 direction;
    u8 phase;
} SlideInPanelState;

typedef struct BattleMenuConfig {
    u16 unused_00;
    u16 unused_02;
    u16 bgTilemapBufIndices[4];
    u16 bgPriorities[4];
    const TouchScreenRect *touchScreenRects;
    const int *buttonResults;
    const u8 *buttonSlots;
    int (*handleCursorInput)(BattleSubscreen *btlSubscreen, int param1);
    void (*saveCursorPos)(BattleSubscreen *btlSubscreen, int param1);
    void (*drawMenu)(BattleSubscreen *btlSubscreen, int param1, int param2);
    int (*processInput)(BattleSubscreen *btlSubscreen, int param1, int param2);
} BattleMenuConfig;

void BattleSubscreenBg_Init(BgConfig *bgConfig);
void BattleSubscreenBg_Free(BgConfig *bgConfig);
// D/P signatures (no NARC arguments; Platinum's differ):
BattleSubscreen *BattleSubscreen_New(BattleSystem *battleSys, int trainerGender);
void BattleSubscreen_SetupBackground(BattleSubscreen *btlSubscreen, int menuConfigIndex, int forceRedraw, void *battleDisplayData);
void BattleSubscreen_LoadSprites(BattleSubscreen *btlSubscreen);
void BattleSubscreen_Free(BattleSubscreen *btlSubscreen);
void BattleSubscreen_LoadGraphics(BattleSubscreen *btlSubscreen);
void BattleSubscreen_FreeGraphics(BattleSubscreen *btlSubscreen);
void BattleSubscreen_SetExpPercents(BattleSubscreen *btlSubscreen, const u8 *expPercents);
void BattleSubscreen_SetBallStatus(BattleSubscreen *btlSubscreen, u8 playerBallStatuses[], u8 opponentBallStatuses[]);
void BattleSubscreen_ShowBallSprites(BattleSubscreen *btlSubscreen);
void BattleSubscreen_HideBallSprites(BattleSubscreen *btlSubscreen);
int BattleSystem_MenuInput(BattleSubscreen *btlSubscreen);
BOOL BattleSubscreen_IsReady(BattleSubscreen *btlSubscreen);
int GetTargetSelectLayout(int range, int battlerType);
void BattleSubscreen_UpdateSlideWindow(BattleSubscreen *btlSubscreen);
void BattleSubscreen_StartPanelSlide(BattleSubscreen *btlSubscreen, int slideSpeed, int targetOffset);
void BattleSubscreen_UpdateMoveDisplay(BattleSubscreen *btlSubscreen, int battlerSlot, const MoveDisplayInfo *moveDisplayInfo);
void ov16_Dummy3(BattleSubscreen *btlSubscreen, int param1);
BOOL useless_0226BCD0(BattleSubscreen *btlSubscreen);
int BattleSubscreen_GetSuppressActivationSFX(BattleSubscreen *btlSubscreen);
void BattleSubscreen_SetSuppressActivationSFX(BattleSubscreen *btlSubscreen, int isCursorEnabled);
void BattleSubscreen_ShowStopRecordingMessage(BattleSubscreen *btlSubscreen, int flag);
u8 BattleSubscreen_IsWaitingForPartner(BattleSubscreen *btlSubscreen);

#endif // POKEPLATINUM_BATTLE_BATTLE_SUBSCREEN_H

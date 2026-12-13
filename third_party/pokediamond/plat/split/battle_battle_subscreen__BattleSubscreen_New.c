#include "battle/battle_subscreen.h"

#include <nitro.h>

#include "constants/moves.h"
#include "generated/genders.h"
#include "generated/moves.h"
#include "generated/pokemon_types.h"

#include "struct_decls/battle_system.h"
#include "struct_decls/font_oam.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/struct_020127E8.h"

#include "battle/battle_display.h"
#include "battle/battle_system.h"
#include "battle/cursor_renderer.h"
#include "battle/indicator.h"
#include "overlay011/move_palettes.h"

#include "assert.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "coordinates.h"
#include "enums.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "message_util.h"
#include "move_table.h"
#include "narc.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "render_text.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"
#include "type_icon.h"
#include "unk_02012744.h"
#include "unk_0208C098.h"

#include "res/text/bank/battle_strings.h"

void *BattleSubscreen_Alloc(void);
void BattleSubscreen_OpenActionMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void BattleSubscreen_DrawActionMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void BattleSubscreen_OpenFirstBattleMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void BattleSubscreen_DrawFirstBattleMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void BattleSubscreen_OpenPalParkMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void BattleSubscreen_DrawPalParkMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
static void BattleSubscreen_DrawStopMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
int BattleSubscreen_ProcessActionInput(BattleSubscreen *btlSubscreen, int selectedAction, int unused);
int BattleSubscreen_ProcessMoveInput(BattleSubscreen *btlSubscreen, int selectedMove, int unused);
void BattleSubscreen_DrawMoveSelectMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void DrawMoveTypeIcons(BattleSubscreen *btlSubscreen);
void FreeMoveTypeIcons(BattleSubscreen *btlSubscreen);
void FreeCategoryIcons(BattleSubscreen *btlSubscreen);
void StartMenuTransitionTask(SysTaskFunc callback, BattleSubscreen *btlSubscreen);
void StopMenuTransitionTask(BattleSubscreen *btlSubscreen);
int BattleSubscreen_ProcessYesNoInput(BattleSubscreen *btlSubscreen, int selectedButton, int unused);
static int BattleSubscreen_ProcessStopInput(BattleSubscreen *btlSubscreen, int selectedButton, int unused);
int BattleSubscreen_ProcessTargetInput(BattleSubscreen *btlSubscreen, int selectedTarget, int unused);
void BattleSubscreen_DrawYesNoMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void BattleSubscreen_DrawForgetMoveMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void BattleSubscreen_DrawGiveUpMoveMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void BattleSubscreen_DrawUseNextMonMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void BattleSubscreen_DrawSwitchMonMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void BattleSubscreen_DrawTargetSelectMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);
void LoadMoveSelectPlttSlot(BattleSubscreen *btlSubscreen, enum PokemonType moveType, int moveSlot);
void LoadEmptyMoveSlotBg(BattleSubscreen *btlSubscreen, int startSlot);
void ClearMenuSlotBg(BattleSubscreen *btlSubscreen, int slotIndex);
int GetBallStatusAnimID(u8 ballStatus);
void BattleSubscreen_FreeSprites(BattleSubscreen *btlSubscreen);
void BattleSubscreen_SetBallStatus(BattleSubscreen *btlSubscreen, u8 playerBallStatuses[], u8 opponentBallStatuses[]);
void BattleSubscreen_ShowBallSprites(BattleSubscreen *btlSubscreen);
void BattleSubscreen_HideBallSprites(BattleSubscreen *btlSubscreen);
static void SysTask_ConfigureBgLayers(SysTask *task, void *subscreen);
void ResetSubscreenBgLayers(void);
void SysTask_ResetSubscreenBg(SysTask *task, void *unused);
void BattleSubscreen_Cleanup(BattleSubscreen *btlSubscreen, BOOL freeSprites, BOOL resetBg);
void BattleSubscreen_FreeAllSprites(BattleSubscreen *btlSubscreen);
void SysTask_AnimateMenuButtonPress(SysTask *unused, void *subscreen);
static void SysTask_AnimateMoveButtonPress(SysTask *unused, void *subscreen);
static void SysTask_AnimateTargetButtonPress(SysTask *unused, void *subscreen);
void GetBattlerTargetFlags(BattleSubscreen *btlSubscreen, int selectedTarget, u8 *outFlags, int checkPresence);
void GetTargetSlotFlags(BattleSubscreen *btlSubscreen, u8 *outFlags, BOOL checkPresence);
static void ov16_Dummy2(BattleSubscreen *unused1, int unused2);
void BattleSubscreen_StartPanelSlide(BattleSubscreen *btlSubscreen, int slideSpeed, int targetOffset);
void SysTask_SlidePanel(SysTask *task, void *subscreen);
static void ov16_Dummy1(BattleSubscreen *unused1, int unused2);
void BattleSubscreen_NewFontOAM(BattleSubscreen *btlSubscreen, FontOAMEntry *fontOAMEntry, const String *str, enum Font font, TextColor textColor, int plttOffset, int plttResID, int x, int y, int centerX, TextWindowLayout *precomputedLayout);
void BattleSubscreen_FreeFontOAMs(BattleSubscreen *btlSubscreen);
void BattleSubscreen_LoadPokeIconResources(BattleSubscreen *btlSubscreen);
void BattleSubscreen_FreePokeIconResources(BattleSubscreen *btlSubscreen);
void BattleSubscreen_FreePokeIconSprites(BattleSubscreen *btlSubscreen);
ManagedSprite *BattleSubscreen_NewPokeIconSprite(BattleSubscreen *btlSubscreen, Pokemon *mon, int iconSlot, int curHP, int maxHP, int monStatus);
void SysTask_TickPokeIconAnim(SysTask *task, void *sprite);
static void SysTask_SlideInPanel(SysTask *task, void *panelState);
static void SysTask_ApplySlideInBgOffsets(SysTask *unused, void *panelState);
static void HBlankCallback_SlideInPanel(void *panelState);
TextColor GetPPTextColor(int currPP, int maxPP);
void ov16_Dummy3(BattleSubscreen *unused1, int unused2);
BOOL useless_0226BCD0(BattleSubscreen *btlSubscreen);
static void SysTask_PulseCursorHighlight(SysTask *unused, void *subscreen);
void SysTask_AnimatePartyBalls(SysTask *unused, void *subscreen);
static int BattleSystem_MenuKeys(BattleSubscreen *btlSubscreen);
static int BattleSystem_Cursor_Menu(BattleSubscreen *btlSubscreen, BOOL cursorHidden);
static int BattleSystem_Cursor_Moves(BattleSubscreen *btlSubscreen, BOOL cursorHidden);
static int BattleSystem_Cursor_Battler(BattleSubscreen *btlSubscreen, BOOL isCursorHidden);
static int BattleSystem_Cursor_YesNo(BattleSubscreen *btlSubscreen, BOOL isCursorHidden);
static u32 BattleSystem_MoveCursor(MenuCursor *cursor, int width, int height, const u8 *layout);
static void SaveActionMenuCursorPos(BattleSubscreen *btlSubscreen, int selectedAction);
static void SaveMoveSelectMenuCursorPos(BattleSubscreen *btlSubscreen, int selectedMove);
static void SaveTargetSelectMenuCursorPos(BattleSubscreen *btlSubscreen, int selectedTarget);
static void ApplyMoveSlotTilemap(BattleSubscreen *btlSubscreen, const s16 *tileOffsets, const SubscreenTilemapRect *tilemapRect, int srcBufIndex, int offsetIndex);
MoveDisplayData *GetMoveDisplayData(BattleSubscreen *btlSubscreen, int battlerSlot);
void FreeMoveDisplayData(BattleSubscreen *btlSubscreen);
void CalcStringDimensions(const String *str, int font, int *textWidth, int *width);
void PrepareTextWindow(BattleSubscreen *btlSubscreen, const String *str, enum Font font, TextWindowLayout *textLayout, TextColor textColor);
void BattleSubscreen_DrawTargetSelectBg(BattleSubscreen *btlSubscreen);
static int BattleSystem_Cursor_PalPark(BattleSubscreen *btlSubscreen, BOOL isCursorHidden);
static void SysTask_UpdateSpeedUpPalette(SysTask *unused, void *subscreen);
static int GetCatchTutorialInput(BattleSubscreen *btlSubscreen);
static int GetCatchTutorialInputStep0(BattleSubscreen *btlSubscreen);
static int GetCatchTutorialInputStep1(BattleSubscreen *btlSubscreen);
static int GetCatchTutorialLowHPInput(BattleSubscreen *btlSubscreen);

extern __attribute__((aligned(4))) const u16 sBgScreenNarcIndices[7];

extern __attribute__((aligned(4))) const u16 sMoveTypeIconPositions[4][2];

extern __attribute__((aligned(4))) const u16 sMoveSlotPPLabelPositions[4][2];

extern __attribute__((aligned(4))) const u16 sMoveSlotPPCountPositions[4][2];

extern __attribute__((aligned(4))) const u16 sTargetSelectNamePositions[5][2];

extern __attribute__((aligned(4))) const u16 sTargetSelectIconPositions[4][2];

extern const BgTemplate sSubscreenBgTemplates[4];

extern const TouchScreenRect sActionMenuTouchRects[5];

extern const int sActionMenuButtonResults[NELEMS(sActionMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 Unused_ov16_02270A08[NELEMS(sActionMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 sBattleMenuButtonLayout[2][3];

extern const TouchScreenRect sFirstBattleMenuTouchRects[2];

extern const TouchScreenRect sPalParkMenuTouchRects[3];

extern const int sFightRunButtonResults[NELEMS(sActionMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 sFightRunButtonSlots[NELEMS(sActionMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 palParkMenuButtonLayout[2][1];

extern const TouchScreenRect sMoveSelectMenuTouchRects[6];

extern const int sMoveSelectButtonResults[NELEMS(sMoveSelectMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 sMoveSelectButtonSlots[NELEMS(sMoveSelectMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 sMoveMenuButtonLayout[3][2];

extern const TouchScreenRect sYesNoMenuTouchRects[3];

extern const int sYesNoButtonResults[NELEMS(sYesNoMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 sYesNoButtonSlots[NELEMS(sYesNoMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 sYesNoMenuButtonLayout[2][1];

extern const TouchScreenRect sTargetSelectMenuTouchRects[6];

extern const int sTargetSelectButtonResults[NELEMS(sTargetSelectMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 sTargetSelectButtonSlots[NELEMS(sTargetSelectMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 sSelectTargetMenuButtonLayout[3][2];

extern const TouchScreenRect sStopMenuTouchRects[2];

extern const int sStopMenuButtonResults[NELEMS(sStopMenuTouchRects) - 1];

extern __attribute__((aligned(4))) const u8 sStopMenuButtonSlots[NELEMS(sStopMenuTouchRects) - 1];

extern const BattleMenuConfig sBattleMenuConfigs[19];

extern const SpriteTemplate sPlayerPartyBallTemplate;

extern const SpriteTemplate sOpponentPartyBallTemplate;

extern const SpriteTemplate sMoveTypeIconTemplate;

extern const SpriteTemplate sTargetSelectPokeIconTemplate;

extern __attribute__((aligned(4))) const s16 sMenuButtonPressKeyframes[4][3];

extern __attribute__((aligned(4))) const SubscreenTilemapRect sMenuButtonPressTilemapRects[4];

extern __attribute__((aligned(4))) const s16 sMoveButtonPressKeyframes[5][3];

extern __attribute__((aligned(4))) const SubscreenTilemapRect sMoveButtonPressTilemapRects[5];

extern __attribute__((aligned(4))) const s16 sEmptyMoveSlotTileOffsets[4];

extern __attribute__((aligned(4))) const SubscreenTilemapRect sEmptyMoveSlotTilemapRects[4];

extern __attribute__((aligned(4))) const s16 sTargetSelectButtonPressKeyframes[5][3];

extern __attribute__((aligned(4))) const SubscreenTilemapRect sTargetSelectButtonPressTilemapRects[5];

extern __attribute__((aligned(4))) const s16 sClearMenuSlotTileOffsets[4];

extern __attribute__((aligned(4))) const SubscreenTilemapRect sClearMenuSlotTilemapRects[4];

extern __attribute__((aligned(4))) const s16 sYesNoButtonPressKeyframes[2][3];

extern __attribute__((aligned(4))) const SubscreenTilemapRect sYesNoButtonPressTilemapRects[2];

extern __attribute__((aligned(4))) const s16 sStopButtonPressKeyframes[3];

extern __attribute__((aligned(4))) const SubscreenTilemapRect sStopButtonPressTilemapRects[1];

extern const CoordinatesS16 screenPos[4];

extern __attribute__((aligned(4))) const int sMoveTargetSlotFlags[12][4];

static const struct {
    u16 bgPlttIndex;
    u16 moveSlotPlttIndex;
} sSubscreenBgPlttIndices[] = {
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

void *BattleSubscreen_Alloc(void);

void BattleSubscreenBg_Init(BgConfig *bgConfig);

void BattleSubscreenBg_Free(BgConfig *bgConfig);


void BattleSubscreen_Free(BattleSubscreen *btlSubscreen);

void BattleSubscreen_LoadGraphics(BattleSubscreen *btlSubscreen);

void BattleSubscreen_FreeGraphics(BattleSubscreen *btlSubscreen);

void BattleSubscreen_SetupBackground(BattleSubscreen *btlSubscreen, int menuConfigIndex, int forceRedraw, void *battleDisplayData);

void BattleSubscreen_LoadSprites(BattleSubscreen *btlSubscreen);

void BattleSubscreen_FreeSprites(BattleSubscreen *btlSubscreen);

void SysTask_AnimatePartyBalls(SysTask *unused, void *subscreen);

void BattleSubscreen_SetExpPercents(BattleSubscreen *btlSubscreen, const u8 *expPercents);

void BattleSubscreen_SetBallStatus(BattleSubscreen *btlSubscreen, u8 playerBallStatuses[], u8 opponentBallStatuses[]);

void BattleSubscreen_ShowBallSprites(BattleSubscreen *btlSubscreen);

void BattleSubscreen_HideBallSprites(BattleSubscreen *btlSubscreen);

int BattleSystem_MenuInput(BattleSubscreen *btlSubscreen);

BOOL BattleSubscreen_IsReady(BattleSubscreen *btlSubscreen);

int GetTargetSelectLayout(int range, int battlerType);

void BattleSubscreen_UpdateSlideWindow(BattleSubscreen *btlSubscreen);

void BattleSubscreen_StartPanelSlide(BattleSubscreen *btlSubscreen, int slideSpeed, int targetOffset);

void SysTask_SlidePanel(SysTask *task, void *subscreen);

void BattleSubscreen_SlideInPanel(BattleSubscreen *btlSubscreen, int direction);

void BattleSubscreen_OpenActionMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawActionMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_OpenFirstBattleMenu(BattleSubscreen *btlSubscreen, int unsed1, int unused2);

void BattleSubscreen_DrawFirstBattleMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_OpenPalParkMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawPalParkMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawMoveSelectMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawYesNoMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawForgetMoveMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawGiveUpMoveMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawStopMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawUseNextMonMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawSwitchMonMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawTargetSelectMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

int BattleSubscreen_ProcessActionInput(BattleSubscreen *btlSubscreen, int selectedAction, int unused);

int BattleSubscreen_ProcessMoveInput(BattleSubscreen *btlSubscreen, int selectedMove, int unused);

int BattleSubscreen_ProcessYesNoInput(BattleSubscreen *btlSubscreen, int selectedButton, int unused);

int BattleSubscreen_ProcessTargetInput(BattleSubscreen *btlSubscreen, int selectedTarget, int unused);

int BattleSubscreen_ProcessStopInput(BattleSubscreen *btlSubscreen, int selectedButton, int unused);

void BattleSubscreen_LoadPokeIconResources(BattleSubscreen *btlSubscreen);

void BattleSubscreen_FreePokeIconResources(BattleSubscreen *btlSubscreen);

void BattleSubscreen_FreePokeIconSprites(BattleSubscreen *btlSubscreen);

ManagedSprite *BattleSubscreen_NewPokeIconSprite(BattleSubscreen *btlSubscreen, Pokemon *mon, int iconSlot, int curHP, int maxHP, int monStatus);

void SysTask_TickPokeIconAnim(SysTask *task, void *sprite);

int GetBallStatusAnimID(u8 ballStatus);

void CalcStringDimensions(const String *str, int font, int *textWidth, int *width);

void BattleSubscreen_NewFontOAM(BattleSubscreen *btlSubscreen, FontOAMEntry *fontOAMEntry, const String *str, enum Font font, TextColor textColor, int plttOffset, int plttResID, int x, int y, int centerX, TextWindowLayout *precomputedLayout);

void BattleSubscreen_FreeFontOAMs(BattleSubscreen *btlSubscreen);

void BattleSubscreen_DrawTargetSelectBg(BattleSubscreen *btlSubscreen);

MoveDisplayData *GetMoveDisplayData(BattleSubscreen *btlSubscreen, int battlerSlot);

void FreeMoveDisplayData(BattleSubscreen *btlSubscreen);

void BattleSubscreen_UpdateMoveDisplay(BattleSubscreen *btlSubscreen, int battlerSlot, const MoveDisplayInfo *moveDisplayInfo);

void PrepareTextWindow(BattleSubscreen *btlSubscreen, const String *str, enum Font font, TextWindowLayout *textLayout, TextColor textColor);

void DrawMoveTypeIcons(BattleSubscreen *btlSubscreen);

void FreeMoveTypeIcons(BattleSubscreen *btlSubscreen);

void FreeCategoryIcons(BattleSubscreen *btlSubscreen);

void LoadMoveSelectPlttSlot(BattleSubscreen *btlSubscreen, enum PokemonType moveType, int moveSlot);

void LoadEmptyMoveSlotBg(BattleSubscreen *btlSubscreen, int startSlot);

void ClearMenuSlotBg(BattleSubscreen *btlSubscreen, int slotIndex);

void ResetSubscreenBgLayers(void);

void BattleSubscreen_Cleanup(BattleSubscreen *btlSubscreen, BOOL freeSprites, BOOL resetBg);

void BattleSubscreen_FreeAllSprites(BattleSubscreen *btlSubscreen);

void GetTargetSlotFlags(BattleSubscreen *btlSubscreen, u8 *outFlags, BOOL checkPresence);

void GetBattlerTargetFlags(BattleSubscreen *btlSubscreen, int selectedTarget, u8 *outFlags, int checkPresence);

void StartMenuTransitionTask(SysTaskFunc callback, BattleSubscreen *btlSubscreen);

void StopMenuTransitionTask(BattleSubscreen *btlSubscreen);

void ov16_Dummy1(BattleSubscreen *unused1, int unused2) // CLEANUP
;

void ov16_Dummy2(BattleSubscreen *unused1, int unused2) // CLEANUP
;

void ApplyMoveSlotTilemap(BattleSubscreen *btlSubscreen, const s16 *tileOffsets, const SubscreenTilemapRect *tilemapRect, int srcBufIndex, int offsetIndex);

void SysTask_AnimateMenuButtonPress(SysTask *unused, void *subscreen);

void SysTask_AnimateMoveButtonPress(SysTask *unused, void *subscreen);

void SysTask_AnimateTargetButtonPress(SysTask *unused, void *subscreen);

TextColor GetPPTextColor(int currPP, int maxPP);

void SysTask_SlideInPanel(SysTask *task, void *panelState);

void SysTask_ApplySlideInBgOffsets(SysTask *unused, void *panelState);

void HBlankCallback_SlideInPanel(void *panelState);

void SysTask_ConfigureBgLayers(SysTask *task, void *subscreen);

void SysTask_ResetSubscreenBg(SysTask *task, void *unused);

void ov16_Dummy3(BattleSubscreen *unused1, int unused2);

BOOL useless_0226BCD0(BattleSubscreen *btlSubscreen);

void SysTask_PulseCursorHighlight(SysTask *unused, void *subscreen);

void SysTask_UpdateSpeedUpPalette(SysTask *unused, void *subscreen);

int BattleSystem_MenuKeys(BattleSubscreen *btlSubscreen);

int BattleSystem_Cursor_Menu(BattleSubscreen *btlSubscreen, BOOL cursorHidden);

void SaveActionMenuCursorPos(BattleSubscreen *btlSubscreen, int selectedAction);

int BattleSystem_Cursor_PalPark(BattleSubscreen *btlSubscreen, BOOL isCursorHidden);

int BattleSystem_Cursor_Moves(BattleSubscreen *btlSubscreen, BOOL cursorHidden);

void SaveMoveSelectMenuCursorPos(BattleSubscreen *btlSubscreen, int selectedMove);

int BattleSystem_Cursor_Battler(BattleSubscreen *btlSubscreen, BOOL isCursorHidden);

void SaveTargetSelectMenuCursorPos(BattleSubscreen *btlSubscreen, int selectedTarget);

int BattleSystem_Cursor_YesNo(BattleSubscreen *btlSubscreen, BOOL isCursorHidden);

u32 BattleSystem_MoveCursor(MenuCursor *cursor, int width, int height, const u8 *layout);

int BattleSubscreen_GetSuppressActivationSFX(BattleSubscreen *btlSubscreen);

void BattleSubscreen_SetSuppressActivationSFX(BattleSubscreen *btlSubscreen, int isCursorEnabled);

extern int (*const sCatchTutorialInputHandlers[2])(BattleSubscreen *);

int GetCatchTutorialInput(BattleSubscreen *btlSubscreen);

int GetCatchTutorialInputStep0(BattleSubscreen *btlSubscreen);

int GetCatchTutorialInputStep1(BattleSubscreen *btlSubscreen);

int GetCatchTutorialLowHPInput(BattleSubscreen *btlSubscreen);

void BattleSubscreen_ShowStopRecordingMessage(BattleSubscreen *btlSubscreen, int flag);

u8 BattleSubscreen_IsWaitingForPartner(BattleSubscreen *btlSubscreen);

BattleSubscreen *BattleSubscreen_New(BattleSystem *battleSys, int trainerGender)
{
    BattleSubscreen *btlSubscreen = BattleSubscreen_Alloc();
    btlSubscreen->battleSys = battleSys;
    btlSubscreen->trainerGender = trainerGender;

    PaletteData *pltData = BattleSystem_GetPaletteData(battleSys);

    btlSubscreen->fontOAMManager = sub_02012744(13, HEAP_ID_BATTLE);
    btlSubscreen->pulseCursorTask = SysTask_Start(SysTask_PulseCursorHighlight, btlSubscreen, 1310);

    NNSG2dScreenData *screenData;

    for (int i = 0; i < SNELEMS(btlSubscreen->tilemapBuffers); i++) {
        btlSubscreen->tilemapBuffers[i] = Heap_Alloc(HEAP_ID_BATTLE, 0x800);

        void *scrnAlloc = Graphics_GetScrnData(NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_BG, sBgScreenNarcIndices[i], TRUE, &screenData, HEAP_ID_BATTLE);

        MI_CpuCopy32(screenData->rawData, btlSubscreen->tilemapBuffers[i], 0x800);
        Heap_Free(scrnAlloc);
    }

    btlSubscreen->subscreenPaletteBuf = Heap_Alloc(HEAP_ID_BATTLE, 0x200);

    PaletteData_LoadBufferFromFileStart(pltData, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_BG, 195, HEAP_ID_BATTLE, PLTTBUF_SUB_BG, 0, PLTT_DEST(0));

    u16 *unfadedPltBuf = PaletteData_GetUnfadedBuffer(pltData, 1);
    MI_CpuCopy16(unfadedPltBuf, btlSubscreen->subscreenPaletteBuf, 0x200);

    for (int i = 0; i < SNELEMS(btlSubscreen->moveDisplayData); i++) {
        MI_CpuFill8(&btlSubscreen->moveDisplayData[i].moveDisplayInfo, 0xff, sizeof(MoveDisplayInfo));
    }

    int j;

    for (int i = 0; i < SNELEMS(btlSubscreen->moveDisplayData); i++) {
        for (j = 0; j < SNELEMS(btlSubscreen->moveDisplayData[0].moveIcons); j++) {
            btlSubscreen->moveDisplayData[i].moveIcons[j] = Heap_Alloc(HEAP_ID_BATTLE, sub_0208C098(6));
        }
    }

    NNSG2dPaletteData *paletteData;

    btlSubscreen->normalMovePalBuf = Heap_Alloc(HEAP_ID_BATTLE, 0x20);
    btlSubscreen->speedUpMovePalBuf = Heap_Alloc(HEAP_ID_BATTLE, 0x20);
    MI_CpuCopy16(btlSubscreen->subscreenPaletteBuf, btlSubscreen->normalMovePalBuf, 0x20);

    void *plttAlloc = Graphics_GetPlttData(NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_BG, 202, &paletteData, HEAP_ID_BATTLE);
    MI_CpuCopy16(paletteData->pRawData, btlSubscreen->speedUpMovePalBuf, 0x20);

    Heap_Free(plttAlloc);
    RenderControlFlags_ZeroSpeedUpBattle();
    RenderControlFlags_ZeroWaitBattle();

    btlSubscreen->speedUpPaletteTask = SysTask_Start(SysTask_UpdateSpeedUpPalette, btlSubscreen, 55000);

    return btlSubscreen;
}

void BattleSubscreen_Free(BattleSubscreen *btlSubscreen)
{
    BattleSubscreen_FreeAllSprites(btlSubscreen);
    BattleSubscreen_FreeSprites(btlSubscreen);
    BattleSubscreen_FreeGraphics(btlSubscreen);

    sub_020127BC(btlSubscreen->fontOAMManager);
    SysTask_Done(btlSubscreen->pulseCursorTask);

    for (int i = 0; i < SNELEMS(btlSubscreen->tilemapBuffers); i++) {
        Heap_Free(btlSubscreen->tilemapBuffers[i]);
    }

    Heap_Free(btlSubscreen->subscreenPaletteBuf);
    FreeMoveDisplayData(btlSubscreen);
    Heap_Free(btlSubscreen->normalMovePalBuf);
    Heap_Free(btlSubscreen->speedUpMovePalBuf);
    SysTask_Done(btlSubscreen->speedUpPaletteTask);
    Heap_Free(btlSubscreen);
}

void BattleSubscreen_LoadGraphics(BattleSubscreen *btlSubscreen)
{
    SpriteSystem *spriteSys = BattleSystem_GetSpriteSystem(btlSubscreen->battleSys);
    SpriteManager *spriteMan = BattleSystem_GetSpriteManager(btlSubscreen->battleSys);
    BgConfig *bgConfig = BattleSystem_GetBgConfig(btlSubscreen->battleSys);
    PaletteData *paletteData = BattleSystem_GetPaletteData(btlSubscreen->battleSys);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_BG, 17, bgConfig, 4, 0, 0x6000, 1, HEAP_ID_BATTLE);

    TypeIcon_LoadAnim(spriteSys, spriteMan, 20013, 20013);
    TypeIcon_LoadPltt(BattleSystem_GetPaletteData(btlSubscreen->battleSys), PLTTBUF_SUB_OBJ, spriteSys, spriteMan, NNS_G2D_VRAM_TYPE_2DSUB, 20016);

    for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
        TypeIcon_LoadChar(spriteSys, spriteMan, NNS_G2D_VRAM_TYPE_2DSUB, TYPE_NORMAL, 20021 + i);
    }

    if (BattleSystem_GetBattleType(btlSubscreen->battleSys) & BATTLE_TYPE_CATCH_TUTORIAL) {
        Indicator_LoadResources(spriteSys, spriteMan, paletteData, 20408, 20032, 20402, 20391);
        btlSubscreen->catchTutorialState.indicator = Indicator_New(spriteSys, spriteMan, HEAP_ID_BATTLE, 20408, 20032, 20402, 20391, 10, 0);
    }
}

void BattleSubscreen_FreeGraphics(BattleSubscreen *btlSubscreen)
{
    int i;
    SpriteSystem *unused = BattleSystem_GetSpriteSystem(btlSubscreen->battleSys);
    SpriteManager *spriteMan = BattleSystem_GetSpriteManager(btlSubscreen->battleSys);

    for (i = 0; i < 4; i++) {
        TypeIcon_UnloadChar(spriteMan, 20021 + i);
    }

    TypeIcon_UnloadPlttSrc(spriteMan, 20016);
    TypeIcon_UnloadAnim(spriteMan, 20013, 20013);

    if (BattleSystem_GetBattleType(btlSubscreen->battleSys) & BATTLE_TYPE_CATCH_TUTORIAL) {
        Indicator_Delete(btlSubscreen->catchTutorialState.indicator);
        Indicator_UnloadResources(spriteMan, 20408, 20032, 20402, 20391);
    }
}

void BattleSubscreen_SetupBackground(BattleSubscreen *btlSubscreen, int menuConfigIndex, int forceRedraw, void *battleDisplayData)
{
    const BattleMenuConfig *newBattleMenuConfig, *activeBattleMenuConfig;

    if (battleDisplayData) {
        MI_CpuCopy8(battleDisplayData, &btlSubscreen->activeMenuData, sizeof(ActiveMenuData));
    }

    btlSubscreen->isPanelSliding = 0;

    BgConfig *bgConfig = BattleSystem_GetBgConfig(btlSubscreen->battleSys);
    SpriteSystem *spriteSys = BattleSystem_GetSpriteSystem(btlSubscreen->battleSys);
    SpriteManager *spriteMan = BattleSystem_GetSpriteManager(btlSubscreen->battleSys);

    if (btlSubscreen->activeMenuConfigIndex == -1) {
        forceRedraw = 1;
        activeBattleMenuConfig = NULL;
    } else {
        activeBattleMenuConfig = &sBattleMenuConfigs[btlSubscreen->activeMenuConfigIndex];
    }

    newBattleMenuConfig = &sBattleMenuConfigs[menuConfigIndex];

    PaletteData_LoadBuffer(BattleSystem_GetPaletteData(btlSubscreen->battleSys), btlSubscreen->subscreenPaletteBuf, PLTTBUF_SUB_BG, 0, PALETTE_SIZE_BYTES * 16);

    for (int i = 0; i < SNELEMS(newBattleMenuConfig->bgTilemapBufIndices); i++) {
        if (newBattleMenuConfig->bgTilemapBufIndices[i] != 0xffff && (forceRedraw == TRUE || newBattleMenuConfig->bgTilemapBufIndices[i] != activeBattleMenuConfig->bgTilemapBufIndices[i])) {
            Bg_LoadTilemapBuffer(bgConfig, 4 + i, btlSubscreen->tilemapBuffers[newBattleMenuConfig->bgTilemapBufIndices[i]], 0x800);
            Bg_ScheduleTilemapTransfer(bgConfig, 4 + i);
        }
    }

    SpriteSystem_LoadPaletteBuffer(BattleSystem_GetPaletteData(btlSubscreen->battleSys), 3, spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 36, FALSE, 7, NNS_G2D_VRAM_TYPE_2DSUB, 20019);
    btlSubscreen->activeMenuConfigIndex = menuConfigIndex;

    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_BGALL, 27, 4);
    BattleSubscreen_FreeAllSprites(btlSubscreen);

    if (newBattleMenuConfig->drawMenu) {
        newBattleMenuConfig->drawMenu(btlSubscreen, menuConfigIndex, forceRedraw);
    }

    SysTask_ExecuteAfterVBlank(SysTask_ConfigureBgLayers, btlSubscreen, 10);
}

void BattleSubscreen_LoadSprites(BattleSubscreen *btlSubscreen)
{
    GF_ASSERT(!btlSubscreen->playerPartyBallSprites[0] && !btlSubscreen->opponentPartyBallSprites[0]);

    int i;
    SpriteSystem *spriteSys = BattleSystem_GetSpriteSystem(btlSubscreen->battleSys);
    SpriteManager *spriteMan = BattleSystem_GetSpriteManager(btlSubscreen->battleSys);

    SpriteSystem_LoadCharResObj(spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 144, TRUE, NNS_G2D_VRAM_TYPE_2DSUB, 20019);
    SpriteSystem_LoadCellResObj(spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 143, TRUE, 20011);
    SpriteSystem_LoadAnimResObj(spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 145, TRUE, 20011);

    SpriteSystem_LoadCharResObj(spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 141, TRUE, NNS_G2D_VRAM_TYPE_2DSUB, 20020);
    SpriteSystem_LoadCellResObj(spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 140, TRUE, 20012);
    SpriteSystem_LoadAnimResObj(spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 142, TRUE, 20012);

    for (i = 0; i < SNELEMS(btlSubscreen->playerPartyBallSprites); i++) {
        btlSubscreen->playerPartyBallSprites[i] = SpriteSystem_NewSprite(spriteSys, spriteMan, &sPlayerPartyBallTemplate);
        Sprite_SetPositionXYWithSubscreenOffset(btlSubscreen->playerPartyBallSprites[i]->sprite, 12 + 19 * i, 13, (192 + 80) << FX32_SHIFT);
        ManagedSprite_SetAffineOverwriteMode(btlSubscreen->playerPartyBallSprites[i], AFFINE_OVERWRITE_MODE_NORMAL);

        btlSubscreen->opponentPartyBallSprites[i] = SpriteSystem_NewSprite(spriteSys, spriteMan, &sOpponentPartyBallTemplate);
        Sprite_SetPositionXYWithSubscreenOffset(btlSubscreen->opponentPartyBallSprites[i]->sprite, 246 + -12 * i, 9, (192 + 80) << FX32_SHIFT);
    }

    BattleSubscreen_HideBallSprites(btlSubscreen);

    GF_ASSERT(!btlSubscreen->animatePartyBallsTask);
    btlSubscreen->animatePartyBallsTask = SysTask_Start(SysTask_AnimatePartyBalls, btlSubscreen, 1300);

    PaletteData *pltData = BattleSystem_GetPaletteData(btlSubscreen->battleSys);
    CursorRenderer_LoadResources(spriteSys, spriteMan, pltData, 20407, 20031, 20401, 20390);
    btlSubscreen->cursorRenderer = CursorRenderer_New(spriteSys, spriteMan, HEAP_ID_BATTLE, 20407, 20031, 20401, 20390, 5, 0);
}

void BattleSubscreen_FreeSprites(BattleSubscreen *btlSubscreen)
{
    GF_ASSERT(btlSubscreen->playerPartyBallSprites[0] && btlSubscreen->opponentPartyBallSprites[0]);

    SpriteSystem *unused = BattleSystem_GetSpriteSystem(btlSubscreen->battleSys);
    SpriteManager *spriteMan = BattleSystem_GetSpriteManager(btlSubscreen->battleSys);

    SpriteManager_UnloadCharObjById(spriteMan, 20019);
    SpriteManager_UnloadCellObjById(spriteMan, 20011);
    SpriteManager_UnloadAnimObjById(spriteMan, 20011);
    SpriteManager_UnloadCharObjById(spriteMan, 20020);
    SpriteManager_UnloadCellObjById(spriteMan, 20012);
    SpriteManager_UnloadAnimObjById(spriteMan, 20012);
    SpriteManager_UnloadPlttObjById(spriteMan, 20019);

    for (int i = 0; i < SNELEMS(btlSubscreen->playerPartyBallSprites); i++) {
        Sprite_DeleteAndFreeResources(btlSubscreen->playerPartyBallSprites[i]);
        btlSubscreen->playerPartyBallSprites[i] = NULL;

        Sprite_DeleteAndFreeResources(btlSubscreen->opponentPartyBallSprites[i]);
        btlSubscreen->opponentPartyBallSprites[i] = NULL;
    }

    SysTask_Done(btlSubscreen->animatePartyBallsTask);
    btlSubscreen->animatePartyBallsTask = NULL;

    CursorRenderer_UnloadResources(spriteMan, 20407, 20031, 20401, 20390);
    CursorRenderer_Delete(btlSubscreen->cursorRenderer);
}

int BattleSubscreen_ProcessMoveInput(BattleSubscreen *btlSubscreen, int selectedMove, int unused);

int BattleSubscreen_ProcessYesNoInput(BattleSubscreen *btlSubscreen, int selectedButton, int unused);

int BattleSubscreen_ProcessTargetInput(BattleSubscreen *btlSubscreen, int selectedTarget, int unused);

void SysTask_AnimateMenuButtonPress(SysTask *unused, void *subscreen);

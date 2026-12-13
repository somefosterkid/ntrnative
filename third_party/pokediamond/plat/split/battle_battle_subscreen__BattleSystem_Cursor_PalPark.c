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
void SysTask_ConfigureBgLayers(SysTask *task, void *subscreen);
void ResetSubscreenBgLayers(void);
void SysTask_ResetSubscreenBg(SysTask *task, void *unused);
void BattleSubscreen_Cleanup(BattleSubscreen *btlSubscreen, BOOL freeSprites, BOOL resetBg);
void BattleSubscreen_FreeAllSprites(BattleSubscreen *btlSubscreen);
static void SysTask_AnimateMenuButtonPress(SysTask *unused, void *subscreen);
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
void SysTask_SlideInPanel(SysTask *task, void *panelState);
static void SysTask_ApplySlideInBgOffsets(SysTask *unused, void *panelState);
static void HBlankCallback_SlideInPanel(void *panelState);
TextColor GetPPTextColor(int currPP, int maxPP);
void ov16_Dummy3(BattleSubscreen *unused1, int unused2);
BOOL useless_0226BCD0(BattleSubscreen *btlSubscreen);
void SysTask_PulseCursorHighlight(SysTask *unused, void *subscreen);
void SysTask_AnimatePartyBalls(SysTask *unused, void *subscreen);
static int BattleSystem_MenuKeys(BattleSubscreen *btlSubscreen);
int BattleSystem_Cursor_Menu(BattleSubscreen *btlSubscreen, BOOL cursorHidden);
int BattleSystem_Cursor_Moves(BattleSubscreen *btlSubscreen, BOOL cursorHidden);
int BattleSystem_Cursor_Battler(BattleSubscreen *btlSubscreen, BOOL isCursorHidden);
int BattleSystem_Cursor_YesNo(BattleSubscreen *btlSubscreen, BOOL isCursorHidden);
static u32 BattleSystem_MoveCursor(MenuCursor *cursor, int width, int height, const u8 *layout);
static void SaveActionMenuCursorPos(BattleSubscreen *btlSubscreen, int selectedAction);
void SaveMoveSelectMenuCursorPos(BattleSubscreen *btlSubscreen, int selectedMove);
static void SaveTargetSelectMenuCursorPos(BattleSubscreen *btlSubscreen, int selectedTarget);
void ApplyMoveSlotTilemap(BattleSubscreen *btlSubscreen, const s16 *tileOffsets, const SubscreenTilemapRect *tilemapRect, int srcBufIndex, int offsetIndex);
MoveDisplayData *GetMoveDisplayData(BattleSubscreen *btlSubscreen, int battlerSlot);
void FreeMoveDisplayData(BattleSubscreen *btlSubscreen);
void CalcStringDimensions(const String *str, int font, int *textWidth, int *width);
void PrepareTextWindow(BattleSubscreen *btlSubscreen, const String *str, enum Font font, TextWindowLayout *textLayout, TextColor textColor);
void BattleSubscreen_DrawTargetSelectBg(BattleSubscreen *btlSubscreen);
int BattleSystem_Cursor_PalPark(BattleSubscreen *btlSubscreen, BOOL isCursorHidden);
static void SysTask_UpdateSpeedUpPalette(SysTask *unused, void *subscreen);
int GetCatchTutorialInput(BattleSubscreen *btlSubscreen);
int GetCatchTutorialInputStep0(BattleSubscreen *btlSubscreen);
int GetCatchTutorialInputStep1(BattleSubscreen *btlSubscreen);
int GetCatchTutorialLowHPInput(BattleSubscreen *btlSubscreen);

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

void SysTask_AnimatePartyBalls(SysTask *unused, void *subscreen);

void BattleSubscreen_SetExpPercents(BattleSubscreen *btlSubscreen, const u8 *expPercents);

void BattleSubscreen_HideBallSprites(BattleSubscreen *btlSubscreen);

void ov11_0225902C(BattleSubscreen *btlSubscreen);

void BattleSubscreen_SlideInPanel(BattleSubscreen *btlSubscreen, int direction);

void BattleSubscreen_DrawGiveUpMoveMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawUseNextMonMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_FreePokeIconSprites(BattleSubscreen *btlSubscreen);

ManagedSprite *BattleSubscreen_NewPokeIconSprite(BattleSubscreen *btlSubscreen, Pokemon *mon, int iconSlot, int curHP, int maxHP, int monStatus);

void ov11_0225A458(BattleSubscreen *btlSubscreen, FontOAMEntry *fontOAMEntry, const String *str, enum Font font, TextColor textColor, int plttOffset, int plttResID, int x, int y, int centerX, TextWindowLayout *precomputedLayout);

void DrawMoveTypeIcons(BattleSubscreen *btlSubscreen);

void FreeMoveTypeIcons(BattleSubscreen *btlSubscreen);

void FreeCategoryIcons(BattleSubscreen *btlSubscreen);

void LoadEmptyMoveSlotBg(BattleSubscreen *btlSubscreen, int startSlot);

void GetBattlerTargetFlags(BattleSubscreen *btlSubscreen, int selectedTarget, u8 *outFlags, int checkPresence);

void ApplyMoveSlotTilemap(BattleSubscreen *btlSubscreen, const s16 *tileOffsets, const SubscreenTilemapRect *tilemapRect, int srcBufIndex, int offsetIndex);

void SysTask_SlideInPanel(SysTask *task, void *panelState);

void SysTask_ConfigureBgLayers(SysTask *task, void *subscreen);

void SysTask_PulseCursorHighlight(SysTask *unused, void *subscreen);

int BattleSystem_Cursor_Menu(BattleSubscreen *btlSubscreen, BOOL cursorHidden);

int BattleSystem_Cursor_PalPark(BattleSubscreen *btlSubscreen, BOOL isCursorHidden)
{
    u32 button;
    int buttonIndex;

    MenuCursor *cursor = &btlSubscreen->cursor;
    const BattleMenuConfig *battleMenuConfig = &sBattleMenuConfigs[btlSubscreen->activeMenuConfigIndex];

    if (isCursorHidden == TRUE) {
        cursor->x = 0;
        cursor->y = 0;
        buttonIndex = palParkMenuButtonLayout[cursor->y][cursor->x];
        BattleSystem_DrawCursor(btlSubscreen->cursorRenderer, battleMenuConfig->touchScreenRects[buttonIndex].rect.left + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.right - 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.top + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.bottom - 8, (192 + 80) << FX32_SHIFT);
        return 0xffffffff;
    }

    button = BattleSystem_MoveCursor(cursor, 1, 2, palParkMenuButtonLayout[0]);

    switch (button) {
    case PAD_KEY_UP:
    case PAD_KEY_DOWN:
    case PAD_KEY_LEFT:
    case PAD_KEY_RIGHT:
        buttonIndex = palParkMenuButtonLayout[cursor->y][cursor->x];
        BattleSystem_DrawCursor(btlSubscreen->cursorRenderer, battleMenuConfig->touchScreenRects[buttonIndex].rect.left + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.right - 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.top + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.bottom - 8, (192 + 80) << FX32_SHIFT);
        break;
    case PAD_BUTTON_A:
        return palParkMenuButtonLayout[cursor->y][cursor->x];
    case PAD_BUTTON_B:
        break;
    }

    return 0xffffffff;
}

int BattleSystem_Cursor_Moves(BattleSubscreen *btlSubscreen, BOOL cursorHidden)
{
    u32 button;
    int buttonIndex, i;
    u8 buttonLayout[3][2];
    SavedCursorPosition *savedCursorPos = BattlerData_GetSavedCursorPosition(BattleSystem_GetBattlerData(btlSubscreen->battleSys, BattleSystem_GetBattlerOfType(btlSubscreen->battleSys, btlSubscreen->battlerType)));
    MenuCursor *cursor = &btlSubscreen->cursor;
    const BattleMenuConfig *battleMenuConfig = &sBattleMenuConfigs[btlSubscreen->activeMenuConfigIndex];
    MoveSelectData *moveData = &btlSubscreen->activeMenuData.moveData;

    if (cursorHidden == TRUE) {
        cursor->x = savedCursorPos->moveMenuX;
        cursor->y = savedCursorPos->moveMenuY;
        buttonIndex = sMoveMenuButtonLayout[cursor->y][cursor->x];

        if (buttonIndex && !moveData->moveIDs[buttonIndex - 1]) {
            savedCursorPos->moveMenuX = 0;
            savedCursorPos->moveMenuY = 0;
            cursor->x = 0;
            cursor->y = 0;
            buttonIndex = sMoveMenuButtonLayout[cursor->y][cursor->x];
        }

        BattleSystem_DrawCursor(btlSubscreen->cursorRenderer, battleMenuConfig->touchScreenRects[buttonIndex].rect.left + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.right - 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.top + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.bottom - 8, (192 + 80) << FX32_SHIFT);
        return 0xffffffff;
    }

    MI_CpuCopy8(sMoveMenuButtonLayout, buttonLayout, 3 * 2);
    button = BattleSystem_MoveCursor(cursor, 2, 3, buttonLayout[0]);

    switch (button) {
    case PAD_KEY_UP:
    case PAD_KEY_DOWN:
    case PAD_KEY_LEFT:
    case PAD_KEY_RIGHT:
        buttonIndex = sMoveMenuButtonLayout[cursor->y][cursor->x];
        BattleSystem_DrawCursor(btlSubscreen->cursorRenderer, battleMenuConfig->touchScreenRects[buttonIndex].rect.left + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.right - 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.top + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.bottom - 8, (192 + 80) << FX32_SHIFT);
        break;
    case PAD_BUTTON_A:
        return sMoveMenuButtonLayout[cursor->y][cursor->x];
    case PAD_BUTTON_B:
        for (i = 0; i < battleMenuConfig->touchScreenRects[i].rect.top != 0xff; i++) {
            if (0xff == battleMenuConfig->buttonResults[i]) {
                return i;
            }
        }

        break;
    }

    return 0xffffffff;
}

void SaveMoveSelectMenuCursorPos(BattleSubscreen *btlSubscreen, int selectedMove)
{
    if (!selectedMove) {
        return;
    }

    int battlerType = BattleSystem_GetBattlerOfType(btlSubscreen->battleSys, btlSubscreen->battlerType);
    SavedCursorPosition *savedCursorPos = BattlerData_GetSavedCursorPosition(BattleSystem_GetBattlerData(btlSubscreen->battleSys, battlerType));
    int j;

    for (int i = 0; i < SNELEMS(sMoveMenuButtonLayout); i++) {
        for (j = 0; j < SNELEMS(sMoveMenuButtonLayout[0]); j++) {
            if (selectedMove == sMoveMenuButtonLayout[i][j]) {
                savedCursorPos->moveMenuX = j;
                savedCursorPos->moveMenuY = i;
                return;
            }
        }
    }
}

int BattleSystem_Cursor_Battler(BattleSubscreen *btlSubscreen, BOOL isCursorHidden)
{
    MenuCursor *cursor;
    u32 button;
    const BattleMenuConfig *battleMenuConfig;
    int isSingleTarget = 0;
    u8 targetSlotFlagsPresent[4], targetSlotFlags[4], buttonLayout[3][2];
    int slotIndex, buttonIndex, i, j, cursorCols, cursorRows;
    int cursorLeft, cursorRight, cursorTop, cursorBottom, splitCursorLeft;
    int splitCursorBottom, topRowTop, topRowBottom, topRowLeft;
    int topRowRight, bottomRowTop, bottomRowBottom, bottomRowLeft;
    int bottomRowRight, topBotVal1, topBotVal2, splitAnchor;
    SavedCursorPosition *savedCursorPos = BattlerData_GetSavedCursorPosition(BattleSystem_GetBattlerData(btlSubscreen->battleSys, BattleSystem_GetBattlerOfType(btlSubscreen->battleSys, btlSubscreen->battlerType)));
    cursor = &btlSubscreen->cursor;
    battleMenuConfig = &sBattleMenuConfigs[btlSubscreen->activeMenuConfigIndex];

    MI_CpuCopy8(sSelectTargetMenuButtonLayout, buttonLayout, 3 * 2);

    GetTargetSlotFlags(btlSubscreen, targetSlotFlagsPresent, 1);
    GetTargetSlotFlags(btlSubscreen, targetSlotFlags, 0);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            if (!targetSlotFlags[buttonLayout[i][j]]) {
                buttonLayout[i][j] = 0xff;
            }
        }
    }

    switch (btlSubscreen->targetingLayout) {
    default:
    case 0:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
        cursorCols = 2;
        cursorRows = 3;
        break;
    case 1:
    case 2:
    case 3:
    case 5:
    case 7:
        isSingleTarget = 1;
        cursorCols = 1;
        cursorRows = 2;

        if (targetSlotFlags[5 - 2] == TRUE && targetSlotFlags[3 - 2] == TRUE) {
            topRowLeft = battleMenuConfig->touchScreenRects[3].rect.left + 8;
            topRowRight = battleMenuConfig->touchScreenRects[1].rect.right - 8;
            topRowTop = battleMenuConfig->touchScreenRects[3].rect.top + 8;
            topRowBottom = battleMenuConfig->touchScreenRects[3].rect.bottom - 8;
        } else if (targetSlotFlags[5 - 2] == TRUE && !targetSlotFlags[3 - 2]) {
            topRowLeft = battleMenuConfig->touchScreenRects[3].rect.left + 8;
            topRowRight = battleMenuConfig->touchScreenRects[3].rect.right - 8;
            topRowTop = battleMenuConfig->touchScreenRects[3].rect.top + 8;
            topRowBottom = battleMenuConfig->touchScreenRects[3].rect.bottom - 8;
        } else if (!targetSlotFlags[5 - 2] && targetSlotFlags[3 - 2] == TRUE) {
            topRowLeft = battleMenuConfig->touchScreenRects[1].rect.left + 8;
            topRowRight = battleMenuConfig->touchScreenRects[1].rect.right - 8;
            topRowTop = battleMenuConfig->touchScreenRects[1].rect.top + 8;
            topRowBottom = battleMenuConfig->touchScreenRects[1].rect.bottom - 8;
        } else {
            topRowLeft = -1;
            topRowRight = -1;
            topRowTop = -1;
            topRowBottom = -1;
        }

        if (targetSlotFlags[2 - 2] == TRUE && targetSlotFlags[4 - 2] == TRUE) {
            bottomRowLeft = battleMenuConfig->touchScreenRects[0].rect.left + 8;
            bottomRowRight = battleMenuConfig->touchScreenRects[2].rect.right - 8;
            bottomRowTop = battleMenuConfig->touchScreenRects[0].rect.top + 8;
            bottomRowBottom = battleMenuConfig->touchScreenRects[0].rect.bottom - 8;
        } else if (targetSlotFlags[2 - 2] == TRUE && !targetSlotFlags[4 - 2]) {
            bottomRowLeft = battleMenuConfig->touchScreenRects[0].rect.left + 8;
            bottomRowRight = battleMenuConfig->touchScreenRects[0].rect.right - 8;
            bottomRowTop = battleMenuConfig->touchScreenRects[0].rect.top + 8;
            bottomRowBottom = battleMenuConfig->touchScreenRects[0].rect.bottom - 8;
        } else if (!targetSlotFlags[2 - 2] && targetSlotFlags[4 - 2] == TRUE) {
            bottomRowLeft = battleMenuConfig->touchScreenRects[2].rect.left + 8;
            bottomRowRight = battleMenuConfig->touchScreenRects[2].rect.right - 8;
            bottomRowTop = battleMenuConfig->touchScreenRects[2].rect.top + 8;
            bottomRowBottom = battleMenuConfig->touchScreenRects[2].rect.bottom - 8;
        } else {
            bottomRowLeft = -1;
            bottomRowRight = -1;
            bottomRowTop = -1;
            bottomRowBottom = -1;
        }

        splitCursorLeft = -1;
        splitCursorBottom = -1;
        topBotVal1 = -1;
        topBotVal2 = -1;

        if (topRowLeft == bottomRowLeft) {
            cursorLeft = topRowLeft;
        } else if (topRowLeft != -1 && bottomRowLeft == -1) {
            cursorLeft = topRowLeft;
        } else if (topRowLeft == -1 && bottomRowLeft != -1) {
            cursorLeft = bottomRowLeft;
        } else {
            cursorLeft = topRowLeft;
            splitCursorLeft = bottomRowLeft;
            splitAnchor = 2;
        }

        if (topRowRight == bottomRowRight) {
            cursorRight = topRowRight;
        } else if (topRowRight != -1 && bottomRowRight == -1) {
            cursorRight = topRowRight;
        } else if (topRowRight == -1 && bottomRowRight != -1) {
            cursorRight = bottomRowRight;
        } else {
            cursorRight = topRowRight;
            splitCursorLeft = bottomRowRight;
            splitAnchor = 3;
        }

        if (topRowTop != -1 && bottomRowTop == -1) {
            cursorTop = topRowTop;
        } else if (topRowTop == -1 && bottomRowTop != -1) {
            cursorTop = bottomRowTop;
        } else {
            cursorTop = topRowTop;
            splitCursorBottom = topRowBottom;
        }

        if (topRowBottom != -1 && bottomRowBottom == -1) {
            cursorBottom = topRowBottom;
        } else if (topRowBottom == -1 && bottomRowBottom != -1) {
            cursorBottom = bottomRowBottom;
        } else {
            cursorBottom = bottomRowBottom;
            splitCursorBottom = bottomRowBottom;

            if (splitAnchor == 2) {
                topBotVal2 = topRowBottom;
            } else {
                topBotVal1 = topRowBottom;
            }
        }

        break;
    }

    if (isCursorHidden == TRUE) {
        if (isSingleTarget == 0) {
            if (savedCursorPos->targetingLayout == btlSubscreen->targetingLayout) {
                cursor->x = savedCursorPos->targetSelectX;
                cursor->y = savedCursorPos->targetSelectY;
            } else if (targetSlotFlagsPresent[5 - 2] == 1) {
                cursor->x = 0;
                cursor->y = 0;
            } else if (targetSlotFlagsPresent[3 - 2] == 1) {
                cursor->x = 1;
                cursor->y = 0;
            } else if (targetSlotFlagsPresent[2 - 2] == 1) {
                cursor->x = 0;
                cursor->y = 1;
            } else {
                cursor->x = 1;
                cursor->y = 1;
            }

            buttonIndex = sSelectTargetMenuButtonLayout[cursor->y][cursor->x];
            BattleSystem_DrawCursor(btlSubscreen->cursorRenderer, battleMenuConfig->touchScreenRects[buttonIndex].rect.left + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.right - 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.top + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.bottom - 8, (192 + 80) << FX32_SHIFT);
        } else {
            cursor->x = 0;
            cursor->y = 0;

            if (topBotVal2 == -1 && topBotVal1 == -1 || splitCursorLeft == -1) {
                BattleSystem_DrawCursor(btlSubscreen->cursorRenderer, cursorLeft, cursorRight, cursorTop, cursorBottom, (192 + 80) << FX32_SHIFT);
            } else if (topBotVal2 != -1 && topBotVal1 == -1) {
                BattleSystem_DrawCursorSprites(btlSubscreen->cursorRenderer, cursorLeft, cursorTop, cursorRight, cursorTop, cursorLeft, topBotVal2, cursorRight, cursorBottom, (192 + 80) << FX32_SHIFT);
            } else {
                BattleSystem_DrawCursorSprites(btlSubscreen->cursorRenderer, cursorLeft, cursorTop, cursorRight, cursorTop, cursorLeft, cursorBottom, cursorRight, topBotVal1, (192 + 80) << FX32_SHIFT);
            }

            if (splitCursorLeft != -1) {
                CursorRenderer_DrawSplitAnchor(btlSubscreen->cursorRenderer, splitCursorLeft, splitCursorBottom, splitAnchor, (192 + 80) << FX32_SHIFT);
            }
        }

        return 0xffffffff;
    }

    if (isSingleTarget == 0) {
        button = BattleSystem_MoveCursor(cursor, cursorCols, cursorRows, buttonLayout[0]);
    } else {
        button = BattleSystem_MoveCursor(cursor, cursorCols, cursorRows, NULL);
    }

    switch (button) {
    case PAD_KEY_UP:
    case PAD_KEY_DOWN:
    case PAD_KEY_LEFT:
    case PAD_KEY_RIGHT:
        if (!isSingleTarget) {
            buttonIndex = sSelectTargetMenuButtonLayout[cursor->y][cursor->x];
            BattleSystem_DrawCursor(btlSubscreen->cursorRenderer, battleMenuConfig->touchScreenRects[buttonIndex].rect.left + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.right - 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.top + 8, battleMenuConfig->touchScreenRects[buttonIndex].rect.bottom - 8, (192 + 80) << FX32_SHIFT);
        } else {
            if (cursor->y == 0) {
                if (topBotVal1 == -1 && topBotVal2 == -1 || splitCursorLeft == -1) {
                    BattleSystem_DrawCursor(btlSubscreen->cursorRenderer, cursorLeft, cursorRight, cursorTop, cursorBottom, (192 + 80) << FX32_SHIFT);
                } else if (topBotVal2 != -1 && topBotVal1 == -1) {
                    BattleSystem_DrawCursorSprites(btlSubscreen->cursorRenderer, cursorLeft, cursorTop, cursorRight, cursorTop, cursorLeft, topBotVal2, cursorRight, cursorBottom, (192 + 80) << FX32_SHIFT);
                } else {
                    BattleSystem_DrawCursorSprites(btlSubscreen->cursorRenderer, cursorLeft, cursorTop, cursorRight, cursorTop, cursorLeft, cursorBottom, cursorRight, topBotVal1, (192 + 80) << FX32_SHIFT);
                }

                if (splitCursorLeft != -1) {
                    CursorRenderer_DrawSplitAnchor(btlSubscreen->cursorRenderer, splitCursorLeft, splitCursorBottom, splitAnchor, (192 + 80) << FX32_SHIFT);
                } else {
                    CursorRenderer_HideSplitAnchor(btlSubscreen->cursorRenderer);
                }
            } else {
                BattleSystem_DrawCursor(btlSubscreen->cursorRenderer, battleMenuConfig->touchScreenRects[4].rect.left + 8, battleMenuConfig->touchScreenRects[4].rect.right - 8, battleMenuConfig->touchScreenRects[4].rect.top + 8, battleMenuConfig->touchScreenRects[4].rect.bottom - 8, (192 + 80) << FX32_SHIFT);
                CursorRenderer_HideSplitAnchor(btlSubscreen->cursorRenderer);
            }
        }
        break;
    case PAD_BUTTON_A:
        if (isSingleTarget == 1) {
            if (cursor->y > 0) {
                return 4;
            }

            for (slotIndex = 0; slotIndex < SNELEMS(targetSlotFlagsPresent); slotIndex++) {
                if (targetSlotFlagsPresent[slotIndex] == 1) {
                    return 0 + slotIndex;
                }
            }
        } else {
            buttonIndex = sSelectTargetMenuButtonLayout[cursor->y][cursor->x];

            if ((buttonIndex == 4) || (targetSlotFlagsPresent[buttonIndex - 0] == 1)) {
                return buttonIndex;
            }
        }
        break;
    case PAD_BUTTON_B:
        return 4;
    }

    return 0xffffffff;
}

int BattleSystem_Cursor_YesNo(BattleSubscreen *btlSubscreen, BOOL isCursorHidden);

int GetCatchTutorialInput(BattleSubscreen *btlSubscreen);

int GetCatchTutorialInputStep0(BattleSubscreen *btlSubscreen);

int GetCatchTutorialInputStep1(BattleSubscreen *btlSubscreen);

int GetCatchTutorialLowHPInput(BattleSubscreen *btlSubscreen);

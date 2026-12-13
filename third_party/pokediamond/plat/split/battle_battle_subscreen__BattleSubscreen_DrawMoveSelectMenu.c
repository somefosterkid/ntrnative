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
void SysTask_AnimateMoveButtonPress(SysTask *unused, void *subscreen);
void SysTask_AnimateTargetButtonPress(SysTask *unused, void *subscreen);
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
int BattleSystem_MenuKeys(BattleSubscreen *btlSubscreen);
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

void BattleSubscreen_SetBallStatus(BattleSubscreen *btlSubscreen, u8 playerBallStatuses[], u8 opponentBallStatuses[]);

void BattleSubscreen_ShowBallSprites(BattleSubscreen *btlSubscreen);


void BattleSubscreen_Free(BattleSubscreen *btlSubscreen);

void BattleSubscreen_LoadGraphics(BattleSubscreen *btlSubscreen);

void BattleSubscreen_SetupBackground(BattleSubscreen *btlSubscreen, int menuConfigIndex, int forceRedraw, void *battleDisplayData);

void BattleSubscreen_LoadSprites(BattleSubscreen *btlSubscreen);

void BattleSubscreen_FreeSprites(BattleSubscreen *btlSubscreen);

void SysTask_SlidePanel(SysTask *task, void *subscreen);

void BattleSubscreen_DrawActionMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2);

void BattleSubscreen_DrawMoveSelectMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2)
{
    int i;
    TextColor textColor;

    MoveSelectData *moveData = &btlSubscreen->activeMenuData.moveData;
    GF_ASSERT(moveData);

    btlSubscreen->battlerType = moveData->battlerType;

    MessageLoader *msgLoader = BattleSystem_GetMessageLoader(btlSubscreen->battleSys);
    MoveDisplayData *moveDisplayData = GetMoveDisplayData(btlSubscreen, moveData->battlerType);

    DrawMoveTypeIcons(btlSubscreen);

    BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[0], NULL, FONT_SUBSCREEN, TEXT_COLOR(7, 8, 9), 3, 20019, 64, 46, 1, &moveDisplayData->moveNameWindows[0]);
    BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[1], NULL, FONT_SUBSCREEN, TEXT_COLOR(7, 8, 9), 3, 20019, 192, 46, 1, &moveDisplayData->moveNameWindows[1]);
    BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[2], NULL, FONT_SUBSCREEN, TEXT_COLOR(7, 8, 9), 3, 20019, 64, 110, 1, &moveDisplayData->moveNameWindows[2]);
    BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[3], NULL, FONT_SUBSCREEN, TEXT_COLOR(7, 8, 9), 3, 20019, 192, 110, 1, &moveDisplayData->moveNameWindows[3]);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        textColor = GetPPTextColor(moveData->currPP[i], moveData->maxPP[i]);
        BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[9 + i], NULL, FONT_SYSTEM, textColor, 4, 20019, sMoveSlotPPCountPositions[i][0], sMoveSlotPPCountPositions[i][1], 0, &moveDisplayData->ppCountWindows[i]);
        BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[5 + i], NULL, FONT_SYSTEM, textColor, 4, 20019, sMoveSlotPPLabelPositions[i][0], sMoveSlotPPLabelPositions[i][1], 0, &moveDisplayData->ppLabelWindows[i]);
    }

    String *cancelMsg = MessageLoader_GetNewString(msgLoader, BattleStrings_Text_Cancel2);
    BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[4], cancelMsg, FONT_SUBSCREEN, TEXT_COLOR(10, 11, 12), 2, 20019, 128, 178, 1, NULL);
    String_Free(cancelMsg);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (moveData->moveIDs[i] != 0) {
            int moveType = MoveTable_LoadParam(moveData->moveIDs[i], MOVEATTRIBUTE_TYPE);
            LoadMoveSelectPlttSlot(btlSubscreen, moveType, i);
        } else {
            LoadEmptyMoveSlotBg(btlSubscreen, i);
            break;
        }
    }

    BgConfig *bgConfig = BattleSystem_GetBgConfig(btlSubscreen->battleSys);

    if (!moveData->moveIDs[0]) {
        sub_020129D0(btlSubscreen->fontOAMEntry[0].fontOAM, 0);
        sub_020129D0(btlSubscreen->fontOAMEntry[5].fontOAM, 0);
        sub_020129D0(btlSubscreen->fontOAMEntry[9].fontOAM, 0);
    }

    if (!moveData->moveIDs[1]) {
        sub_020129D0(btlSubscreen->fontOAMEntry[1].fontOAM, 0);
        sub_020129D0(btlSubscreen->fontOAMEntry[6].fontOAM, 0);
        sub_020129D0(btlSubscreen->fontOAMEntry[10].fontOAM, 0);
    }

    if (!moveData->moveIDs[2]) {
        sub_020129D0(btlSubscreen->fontOAMEntry[2].fontOAM, 0);
        sub_020129D0(btlSubscreen->fontOAMEntry[7].fontOAM, 0);
        sub_020129D0(btlSubscreen->fontOAMEntry[11].fontOAM, 0);
    }

    if (!moveData->moveIDs[3]) {
        sub_020129D0(btlSubscreen->fontOAMEntry[3].fontOAM, 0);
        sub_020129D0(btlSubscreen->fontOAMEntry[8].fontOAM, 0);
        sub_020129D0(btlSubscreen->fontOAMEntry[12].fontOAM, 0);
    }
}

void BattleSubscreen_DrawYesNoMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2)
{
    MessageLoader *msgLoader = BattleSystem_GetMessageLoader(btlSubscreen->battleSys);
    String *yesMsg = MessageLoader_GetNewString(msgLoader, BattleStrings_Text_Yes);
    String *noMsg = MessageLoader_GetNewString(msgLoader, BattleStrings_Text_No);

    BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[0], yesMsg, FONT_SUBSCREEN, TEXT_COLOR(1, 2, 3), 2, 20019, 128, 68, 1, NULL);
    BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[1], noMsg, FONT_SUBSCREEN, TEXT_COLOR(10, 11, 12), 2, 20019, 128, 140, 1, NULL);

    String_Free(yesMsg);
    String_Free(noMsg);
}

void BattleSubscreen_DrawForgetMoveMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2)
{
    MessageLoader *msgLoader = BattleSystem_GetMessageLoader(btlSubscreen->battleSys);
    String *forgetMoveMsg = MessageLoader_GetNewString(msgLoader, BattleStrings_Text_ForgetAMove);
    String *keepMovesMsg = MessageLoader_GetNewString(msgLoader, BattleStrings_Text_KeepOldMoves);

    BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[0], forgetMoveMsg, FONT_SUBSCREEN, TEXT_COLOR(1, 2, 3), 2, 20019, 128, 68, 1, NULL);
    BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[1], keepMovesMsg, FONT_SUBSCREEN, TEXT_COLOR(10, 11, 12), 2, 20019, 128, 140, 1, NULL);

    String_Free(forgetMoveMsg);
    String_Free(keepMovesMsg);
}

int BattleSubscreen_ProcessActionInput(BattleSubscreen *btlSubscreen, int selectedAction, int unused);

int BattleSubscreen_ProcessMoveInput(BattleSubscreen *btlSubscreen, int selectedMove, int unused);

int BattleSubscreen_ProcessYesNoInput(BattleSubscreen *btlSubscreen, int selectedButton, int unused);

int BattleSubscreen_ProcessTargetInput(BattleSubscreen *btlSubscreen, int selectedTarget, int unused);

void BattleSubscreen_FreeFontOAMs(BattleSubscreen *btlSubscreen);

void FreeMoveDisplayData(BattleSubscreen *btlSubscreen);

void ClearMenuSlotBg(BattleSubscreen *btlSubscreen, int slotIndex);

void GetTargetSlotFlags(BattleSubscreen *btlSubscreen, u8 *outFlags, BOOL checkPresence);

void SysTask_AnimateMenuButtonPress(SysTask *unused, void *subscreen);

void SysTask_AnimateMoveButtonPress(SysTask *unused, void *subscreen);

void SysTask_AnimateTargetButtonPress(SysTask *unused, void *subscreen);

int BattleSystem_MenuKeys(BattleSubscreen *btlSubscreen);

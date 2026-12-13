// From pokebw2 (GPL-3.0, https://github.com/fuddlesworth/pokebw2), src/ov185/pms_input_view.c, ported by tools/port_file.py.
// The names are Black's; pokebw2's own guesses are in the comments.
#include "app/pms_input_view.h"
#include "types.h"
#include "app/pms_input.h"
#include "app/pmsiv_category.h"
#include "app/pmsiv_edit.h"
#include "app/pmsiv_menu.h"
#include "app/pmsiv_wordwin.h"
#include "constants/arc.h"
#include "constants/text_banks.h"
#include "gfl/arc.h"
#include "gfl/arc_util.h"
#include "gfl/bg_sys.h"
#include "gfl/bmp.h"
#include "gfl/bmpwin.h"
#include "gfl/clact.h"
#include "gfl/graphics.h"
#include "gfl/gx_layers.h"
#include "gfl/heap.h"
#include "gfl/msg.h"
#include "gfl/str.h"
#include "gfl/tcb.h"
#include "nitro/gx.h"
#include "nitro/ioreg.h"
#include "nitro/os.h"
#include "system/gf_font.h"
#include "system/pmsi_param.h"
#include "system/printsys.h"
#include "system/wipe.h"
#include "nnsys/gfd.h"

// The phrase input's screens: the input sends commands, each of which runs as a task until the screens' parts have
// finished moving, and the parts share the graphics and the message window set up here. The names are ours, guessed

// How many commands can run at once
#define PMSIV_COMMAND_MAX 4

// The message file of the phrase input's texts
#define PMSIV_MSG_FILE TEXT_BANK_PMS_INPUT

struct PMSInputView {
    TCB *mainTask;
    TCB *vintrTask;
    TCB *cmdTask[PMSIV_COMMAND_MAX];
    const PMSInputWork *mwk;
    const PMSInputData *dwk;
    ClActUnit *actUnit;
    // The OBJ graphics, for each screen
    PMSIVObjRes objRes[2];
    PMSIVObjRes objRes2[2];
    PMSIVEdit *edit;
    PMSIVCategory *category;
    PMSIVWordWin *wordWin;
    void *unk60;
    PMSIVMenu *menu;
    // The two colors of the edit area's text
    GXRgb colors[2];
    BmpWin *msgWin;
    BOOL msgPrinting;
    // 1 while the cursor is on the buttons
    u8 status;
    int *keyMode;
    PrintQueue *printQueue;
    Font *font;
    BOOL lowerScreenChanged;
    BOOL lowerScreenCategories;
    ArcTool *arc;
};

typedef struct {
    PMSInputView *vwk;
    const PMSInputWork *mwk;
    const PMSInputData *dwk;
    u32 cmd;
    int storePos;
    int seq;
} PMSIVCommandWork;

static void func_ov110_021b9bac(TCB *tcb, void *data);
void func_ov110_021b9bd0(TCB *tcb, void *data);
void func_ov110_021b9cbc(PMSIVCommandWork *cwk);
static void func_ov110_021b9ce4(TCB *tcb, void *data);
static void func_ov110_021b9f34(PMSIVCommandWork *cwk, ArcTool *arc);
static void func_ov110_021b9fb4(TCB *tcb, void *data);
static void func_ov110_021ba070(PMSIVCommandWork *cwk);
static void func_ov110_021ba150(TCB *tcb, void *data);
static void func_ov110_021ba1a0(TCB *tcb, void *data);
static void func_ov110_021ba1d8(TCB *tcb, void *data);
static void func_ov110_021ba1f0(TCB *tcb, void *data);
static void func_ov110_021ba208(TCB *tcb, void *data);
static void func_ov110_021ba220(TCB *tcb, void *data);
static void func_ov110_021ba258(TCB *tcb, void *data);
static void func_ov110_021ba290(TCB *tcb, void *data);
static void func_ov110_021ba2d8(TCB *tcb, void *data);
void func_ov110_021ba4cc(TCB *tcb, void *data);
static void func_ov110_021ba5c4(TCB *tcb, void *data);
static void func_ov110_021ba6bc(TCB *tcb, void *data);
static void func_ov110_021ba7cc(TCB *tcb, void *data);
static void func_ov110_021ba8c4(TCB *tcb, void *data);
static void func_ov110_021ba958(TCB *tcb, void *data);
static void func_ov110_021ba974(TCB *tcb, void *data);
static void func_ov110_021ba998(TCB *tcb, void *data);
static void func_ov110_021ba9b4(TCB *tcb, void *data);
static void func_ov110_021ba9d0(TCB *tcb, void *data);
static void func_ov110_021baa0c(TCB *tcb, void *data);
static void func_ov110_021baa30(TCB *tcb, void *data);
static void func_ov110_021baa3c(TCB *tcb, void *data);
static void func_ov110_021baa5c(TCB *tcb, void *data);
static void func_ov110_021baa68(TCB *tcb, void *data);
static void func_ov110_021baa74(TCB *tcb, void *data);
static void func_ov110_021baa80(TCB *tcb, void *data);
static void func_ov110_021baa8c(TCB *tcb, void *data);
static void func_ov110_021baaf0(TCB *tcb, void *data);
static void func_ov110_021bab0c(TCB *tcb, void *data);
static void func_ov110_021bab70(TCB *tcb, void *data);
static void func_ov110_021babac(TCB *tcb, void *data);
static void func_ov110_021ba398(TCB *tcb, void *data);
static void func_ov110_021ba3f0(TCB *tcb, void *data);
static void func_ov110_021bad68(PMSIVCommandWork *cwk, u32 msg);
static void func_ov110_021bade8(PMSInputView *vwk);

// pokebw2's sPMSIViewVRAMConfig
extern const BGSysVRAMConfig data_ov110_021c3714;

// pokebw2's PMSIView_Create
PMSInputView *func_ov110_021b9a50(const PMSInputWork *mwk, const PMSInputData *dwk);

// pokebw2's PMSIView_Delete
void func_ov110_021b9b20(PMSInputView *vwk);

// pokebw2's PMSIView_AddVTask
TCB *func_ov110_021b9ba4(TCBFunc func, void *wk, u32 priority);

// pokebw2's PMSIView_MainTask
void func_ov110_021b9bac(TCB *tcb, void *data);

// pokebw2's PMSIView_VintrTask
void func_ov110_021b9bd0(TCB *tcb, void *data);

// pokebw2's PMSIView_SetCommand
void func_ov110_021b9bec(PMSInputView *vwk, int cmd);

// pokebw2's PMSIView_WaitCommandAll
BOOL func_ov110_021b9c74(PMSInputView *vwk);

// pokebw2's PMSIView_WaitCommand
BOOL func_ov110_021b9c90(PMSInputView *vwk, int cmd);

// pokebw2's PMSIView_DeleteCommand
void func_ov110_021b9cbc(PMSIVCommandWork *cwk) {
    GFL_TCBRemove(cwk->vwk->cmdTask[cwk->storePos]);
    cwk->vwk->cmdTask[cwk->storePos] = NULL;
    GFL_HeapFree(cwk);
}

// pokebw2's PMSIView_CmdInit
void func_ov110_021b9ce4(TCB *tcb, void *data);

// pokebw2's PMSIView_SetupObjGraphic
void func_ov110_021b9f34(PMSIVCommandWork *cwk, ArcTool *arc);

// pokebw2's PMSIView_CmdQuit
void func_ov110_021b9fb4(TCB *tcb, void *data);

// pokebw2's sPMSIViewLCDConfig
extern const BGSysLCDConfig data_ov110_021c3604;

// pokebw2's sPMSIViewBG0Setup
extern const BGSetup data_ov110_021c3694;
// pokebw2's sPMSIViewBG1Setup
extern const BGSetup data_ov110_021c36b4;
// pokebw2's sPMSIViewBG2Setup
extern const BGSetup data_ov110_021c3674;
// pokebw2's sPMSIViewBG3Setup
extern const BGSetup data_ov110_021c3614;
// pokebw2's sPMSIViewBG4Setup
extern const BGSetup data_ov110_021c36f4;
// pokebw2's sPMSIViewBG5Setup
extern const BGSetup data_ov110_021c36d4;
// pokebw2's sPMSIViewBG6Setup
extern const BGSetup data_ov110_021c3654;
// pokebw2's sPMSIViewBG7Setup
extern const BGSetup data_ov110_021c3634;

// pokebw2's PMSIView_SetupBG
void func_ov110_021ba070(PMSIVCommandWork *cwk);

// pokebw2's PMSIView_CmdFadeIn
void func_ov110_021ba150(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdUpdateEditArea
void func_ov110_021ba1a0(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdChangeKTEditArea
void func_ov110_021ba1d8(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdChangeKTCategory
void func_ov110_021ba1f0(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdChangeKTWordWin
void func_ov110_021ba208(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdEditAreaToButton
void func_ov110_021ba220(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdButtonToEditArea
void func_ov110_021ba258(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdButtonToEditAreaSelect
void func_ov110_021ba290(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdEditAreaToCategory
void func_ov110_021ba2d8(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdChangeCategoryModeDisable
void func_ov110_021ba398(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdChangeCategoryModeEnable
void func_ov110_021ba3f0(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdCategoryToEditArea
void func_ov110_021ba4cc(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdCategoryToWordWin
void func_ov110_021ba5c4(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdWordWinToCategory
void func_ov110_021ba6bc(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdWordWinToEditArea
void func_ov110_021ba7cc(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdWordWinToButton
void func_ov110_021ba8c4(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdMoveEditAreaCursor
void func_ov110_021ba958(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdMoveButtonCursor
void func_ov110_021ba974(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdMoveCategoryCursor
void func_ov110_021ba998(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdMoveWordWinCursor
void func_ov110_021ba9b4(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdScrollWordWin
void func_ov110_021ba9d0(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdPushButton
void func_ov110_021baa0c(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdNop22
void func_ov110_021baa30(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdUpdateEditAreaCursor
void func_ov110_021baa3c(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdNop26
void func_ov110_021baa5c(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdNop27
void func_ov110_021baa68(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdNop28
void func_ov110_021baa74(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdNop29
void func_ov110_021baa80(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdChangeCategoryMode
void func_ov110_021baa8c(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdSetWordWinArrows
void func_ov110_021baaf0(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdShowMenu
void func_ov110_021bab0c(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdMoveCategory
void func_ov110_021bab70(TCB *tcb, void *data);

// pokebw2's PMSIView_CmdMoveWordWin
void func_ov110_021babac(TCB *tcb, void *data);

// pokebw2's PMSIView_GetSentenceEditPosMax
u32 func_ov110_021babe8(PMSInputView *vwk);

// pokebw2's PMSIView_GetSentenceWord
u16 func_ov110_021babf4(PMSInputView *vwk, u32 index);

// pokebw2's PMSIView_GetSentenceWordArea
void func_ov110_021bac00(PMSInputView *vwk, TouchRect *rect, u8 index);

// pokebw2's PMSIView_GetMenuButton
int func_ov110_021bac0c(PMSInputView *vwk);

// pokebw2's PMSIView_SetMenuButton
void func_ov110_021bac30(PMSInputView *vwk, u32 which);

// pokebw2's PMSIView_GetMenu
PMSIVMenu *func_ov110_021bac3c(PMSInputView *vwk);

// pokebw2's PMSIView_GetActUnit
ClActUnit *func_ov110_021bac40(PMSInputView *vwk);

// pokebw2's PMSIView_GetFont
Font *func_ov110_021bac44(PMSInputView *vwk);

// pokebw2's PMSIView_GetPrintQueue
PrintQueue *func_ov110_021bac4c(PMSInputView *vwk);

// pokebw2's PMSIView_GetObjRes2
void func_ov110_021bac50(PMSInputView *vwk, PMSIVObjRes *res, u32 lcd);

// pokebw2's PMSIView_GetObjRes
void func_ov110_021bac64(PMSInputView *vwk, PMSIVObjRes *res, u32 lcd, u32 bgPriority);

// pokebw2's PMSIView_AddActor
ClActor *func_ov110_021bac78(PMSInputView *vwk, const PMSIVObjRes *res, u32 x, u32 y, u32 priority, int drawArea);

// pokebw2's PMSIView_GetWordWinScrollDir
int func_ov110_021bacdc(PMSInputView *vwk, u32 unused, u32 pos);

// pokebw2's PMSIView_SetWordWinScrollBarY
void func_ov110_021bad14(PMSInputView *vwk, u32 y);

// pokebw2's PMSIView_GetWordWinScrollBarPos
u32 func_ov110_021bad20(PMSInputView *vwk, u32 count);

// pokebw2's PMSIView_SetLowerScreen
void func_ov110_021bad2c(PMSInputView *vwk, BOOL categories);

// pokebw2's PMSIView_PrintMessage
void func_ov110_021bad68(PMSIVCommandWork *cwk, u32 msg);

// pokebw2's PMSIView_FlushMessage
void func_ov110_021bade8(PMSInputView *vwk);

// pokebw2's PMSIView_ChangeKTEditArea
void func_ov110_021bae24(PMSInputView *vwk, const PMSInputWork *mwk, const PMSInputData *dwk);

// pokebw2's PMSIView_ChangeKTCategory
void func_ov110_021bae94(PMSInputView *vwk, const PMSInputWork *mwk, const PMSInputData *dwk);

// pokebw2's PMSIView_ChangeKTWordWin
void func_ov110_021baed0(PMSInputView *vwk, const PMSInputWork *mwk, const PMSInputData *dwk);

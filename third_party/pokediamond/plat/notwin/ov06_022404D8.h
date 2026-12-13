/* CommClubManager (Communication Club, Platinum overlay007 layout; identical field offsets in D/P) shared by the D/P-only pieces of ov06 */
#ifndef DP_NOTWIN_OV06_022404D8_H
#define DP_NOTWIN_OV06_022404D8_H

#include <nitro.h>

#include "bg_window.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "trainer_info.h"

#include "field/field_system.h"

typedef struct CommClubManager CommClubManager;
typedef void (*CommClubManTaskFunc)(SysTask *, void *);
typedef void (*UnkFuncPtr_ov7_02249C2C_1)(CommClubManager *);

typedef struct CommClubManager {
    String *stringBuffer[8];
    Window unk_20;
    Window unk_30;
    Window msgWindow;
    StringTemplate *unk_50;
    StringTemplate *unk_54;
    StringTemplate *strTempMsg;
    ListMenu *unk_5C;
    Menu *unk_60;
    StringList *unk_64;
    FieldSystem *fieldSystem;
    CommClubManTaskFunc commClubTask;
    UnkFuncPtr_ov7_02249C2C_1 unk_70;
    MessageLoader *msgLoader;
    TrainerInfo *trainerInfoPersonal;
    TrainerInfo *unk_7C;
    u8 unk_80[8];
    u32 retCode;
    u16 unk_8C;
    u16 connectIndex;
    u8 connectedCnt;
    u8 commType;
    u8 unk_92;
    u8 unk_93;
    u8 printMsgIndex;
    u8 unk_95;
    u8 msgDelay;
    u8 unk_97;
    u8 unk_98;
} CommClubManager;

#endif /* DP_NOTWIN_OV06_022404D8_H */

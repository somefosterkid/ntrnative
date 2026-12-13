#include "overlay007/communication_club.h"

#include <nitro.h>
#include <string.h>

#include "constants/communication/comm_type.h"
#include "generated/comm_club_ret_codes.h"

#include "field/field_system.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "field_comm_manager.h"
#include "field_message.h"
#include "field_system.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "render_text.h"
#include "render_window.h"
#include "save_player.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "unk_02033200.h"
#include "unk_020363E8.h"

#include "res/text/bank/unk_0353.h"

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

static void CommClubMan_Run(SysTask *task, void *param1);
void CommClubMan_SetTask(CommClubManTaskFunc param0);
void CommClubMan_PrintMessage(int param0, BOOL param1);
static void CommClubMan_StartBattleClient(CommClubManager *param0);
static void CommClubMan_StartBattleServer(CommClubManager *param0);
static void ov7_02249C44(ListMenu *param0, u32 param1, u8 param2);
static void ov7_02249C64(ListMenu *param0, u32 param1, u8 param2);
static void ov7_02249C94(ListMenu *param0, u32 param1, u8 param2);
static void CommClubMan_PrintChooseJoinMsg(CommClubManager *param0);
static void CommClubMan_DisplayPersonalTrainerInfo(CommClubManager *param0);
static void ov7_02249F54(SysTask *param0, void *param1);
static void ov7_02249FFC(SysTask *param0, void *param1);
static void ov7_0224A0C8(CommClubManager *param0);
static void CommClubTask_SelectServerList(SysTask *param0, void *param1);
static void ov7_0224A34C(SysTask *param0, void *param1);
static void CommClubTask_WaitConfirmLeaveGroup(SysTask *param0, void *param1);
static void CommClubTask_LeaveGroup(SysTask *param0, void *param1);
static void CommClubMan_Disconnect(void);
static void ov7_0224A53C(CommClubManager *param0);
void ov7_0224A5D0(void);
void ov7_0224A64C(CommClubManager *param0);
static void ov7_0224A438(ListMenu *param0, u32 param1, u8 param2);
void ov7_0224A72C(SysTask *param0, void *param1);
void ov7_0224A7D0(SysTask *param0, void *param1);
void ov7_0224A97C(SysTask *param0, void *param1);
void ov7_0224ABA4(SysTask *param0, void *param1);
void ov7_0224ABE0(SysTask *param0, void *param1);
void ov7_0224AC08(SysTask *param0, void *param1);
static void ov7_0224AC48(SysTask *param0, void *param1);
static void ov7_0224ACA4(SysTask *param0, void *param1);
static void ov7_0224AE10(SysTask *param0, void *param1);
static void ov7_0224AD68(SysTask *param0, void *param1);
static void ov7_0224ADD8(SysTask *param0, void *param1);
static void ov7_0224AECC(SysTask *param0, void *param1);
static void ov7_0224AE78(SysTask *param0, void *param1);
static void ov7_0224AF2C(SysTask *param0, void *param1);
static void ov7_0224AF84(SysTask *param0, void *param1);
void CommClubTask_DifferentRegulation(SysTask *param0, void *param1);
void CommClubMan_DestroyList(SysTask *param0, CommClubManager *param1);
static void CommClubMan_PrintPlayerContactMsg(int param0, CommClubManager *param1);
void ov7_0224B054(CommClubManager *param0);
static void ov7_0224B08C(CommClubManager *param0);
static void ov7_0224B0E8(SysTask *param0, void *param1);
static void CommClubTask_WaitForGroup(SysTask *param0, void *param1);
static void CommClubTask_ExitGuestRoom(SysTask *param0, void *param1);
static void CommClubTask_ExitGuestRoomEnd(SysTask *param0, void *param1);
static void CommClubMan_PlayerRefused(CommClubManager *param0);
static void ov7_0224B31C(SysTask *param0, void *param1);
static void ov7_0224B348(CommClubManager *param0);
static void ov7_0224B370(SysTask *param0, void *param1);
static void ov7_0224B3A8(CommClubManager *param0);
int CommClubMan_MaxPlayers(void);
static int CommClubMan_MinPlayers(void);
static int CommClubMan_Regulation(void);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern CommClubManager *sCommClubMan __asm__("dp_plat_overlay007_communication_club_sCommClubMan");
#else
extern CommClubManager *sCommClubMan;
#endif

extern const WindowTemplate Unk_ov7_0224ED0C;

void CommClubMan_PrintMessage(int msgId, BOOL format);

static inline void CommClubMan_PrintMessageFastSpeed(int msgId, BOOL format)
{
    if (!FieldMessage_FinishedPrinting(sCommClubMan->printMsgIndex)) {
        Text_RemovePrinter(sCommClubMan->printMsgIndex);
    }

    if (format) {
        MessageLoader_GetString(sCommClubMan->msgLoader, msgId, sCommClubMan->stringBuffer[4]);
        StringTemplate_Format(sCommClubMan->strTempMsg, sCommClubMan->stringBuffer[5], sCommClubMan->stringBuffer[4]);
    } else {
        MessageLoader_GetString(sCommClubMan->msgLoader, msgId, sCommClubMan->stringBuffer[5]);
    }

    if (!Window_IsInUse(&sCommClubMan->msgWindow)) {
        FieldMessage_AddWindow(sCommClubMan->fieldSystem->bgConfig, &sCommClubMan->msgWindow, 3);
    }

    FieldMessage_DrawWindow(&sCommClubMan->msgWindow, SaveData_GetOptions(sCommClubMan->fieldSystem->saveData));
    RenderControlFlags_SetCanABSpeedUpPrint(TRUE);
    RenderControlFlags_SetAutoScrollFlags(AUTO_SCROLL_DISABLED);
    RenderControlFlags_SetSpeedUpOnTouch(FALSE);
    sCommClubMan->printMsgIndex = Text_AddPrinterWithParams(&sCommClubMan->msgWindow, FONT_MESSAGE, sCommClubMan->stringBuffer[5], 0, 0, TEXT_SPEED_FAST, NULL);
}

void CommClubMan_CreateList(ListMenuTemplate param0, u8 param1, u8 param2, u8 param3, u8 param4, u16 param5);

void CommClubMan_Init(FieldSystem *fieldSystem);

void CommClubMan_Delete(void);

void CommClubMan_StartBattleClient(CommClubManager *man);

extern const ListMenuTemplate Unk_ov7_0224ED34;

void ov7_02249C44(ListMenu *param0, u32 param1, u8 param2);

void ov7_02249C64(ListMenu *param0, u32 param1, u8 param2);

void ov7_02249C94(ListMenu *param0, u32 param1, u8 param2);

void CommClubMan_PrintChooseJoinMsg(CommClubManager *param0);

void CommClubMan_DisplayPersonalTrainerInfo(CommClubManager *param0);

void ov7_02249F54(SysTask *task, void *data);

void ov7_02249FFC(SysTask *task, void *param1);

void ov7_0224A0C8(CommClubManager *commClubMan);

void CommClubTask_SelectServerList(SysTask *task, void *param1);

BOOL ov7_0224A244(SysTask *task, void *data);

void ov7_0224A34C(SysTask *task, void *param1);

void CommClubTask_WaitConfirmLeaveGroup(SysTask *task, void *data);

void CommClubTask_LeaveGroup(SysTask *task, void *data);

extern const ListMenuTemplate Unk_ov7_0224ED14;

void ov7_0224A438(ListMenu *param0, u32 param1, u8 param2);

void CommClubMan_StartBattleServer(CommClubManager *commClubMan);

void CommClubMan_Disconnect(void);

void CommClubMan_SetTask(CommClubManTaskFunc stateFunc);

void ov7_0224A53C(CommClubManager *man);

void ov7_0224A5D0(void);

void ov7_0224A64C(CommClubManager *commClubMan);

void CommClubMan_PrintPlayerContactMsg(int netId, CommClubManager *commClubMan);

void CommClubMan_Run(SysTask *task, void *param1);

void ov7_0224A72C(SysTask *task, void *param1);

void ov7_0224A7D0(SysTask *task, void *param1);

void ov7_0224A97C(SysTask *task, void *param1)
{
    CommClubManager *commClubMan = (CommClubManager *)param1;
    u32 v1 = 0xffffffff;
    int v2;

    ov7_0224A64C(commClubMan);
    ListMenu_ProcessInput(commClubMan->unk_5C);

    v1 = Menu_ProcessInputAndHandleExit(commClubMan->unk_60, 4);

    if (!CommSys_IsPlayerConnected(commClubMan->unk_95)) {
        if (v1 == 0xffffffff) {
            Menu_DestroyForExit(commClubMan->unk_60, 4);
        }

        if (commClubMan->commType == COMM_TYPE_CONTEST) {
            for (v2 = 1; v2 < CommClubMan_MaxPlayers(); v2++) {
                if (CommSys_IsPlayerConnected(v2)) {
                    CommInfo_InitPlayer(v2);
                    sub_02036594(5, v2);
                }
            }

            CommClubMan_PrintMessage(0, FALSE);
            CommClubMan_SetTask(ov7_0224ABA4);
        } else {
            CommInfo_InitPlayer(commClubMan->unk_95);
            CommClubMan_PrintMessage(0, FALSE);
            CommClubMan_SetTask(ov7_0224ABA4);
        }
    } else if (CommSys_CheckError() || ov7_0224B4E4()) {
        if (v1 == 0xffffffff) {
            Menu_DestroyForExit(commClubMan->unk_60, 4);
        }

        CommInfo_InitPlayer(commClubMan->unk_95);
        CommClubMan_PrintMessage(0, FALSE);
        CommClubMan_SetTask(ov7_0224ABA4);
    } else if (v1 == 0) {
        if ((commClubMan->commType == COMM_TYPE_SINGLE_BATTLE) || (commClubMan->commType == COMM_TYPE_DOUBLE_BATTLE)) {
            if (!CommInfo_CheckBattleRegulation()) {
                CommClubMan_PrintMessage(83, FALSE);
                CommClubMan_SetTask(CommClubTask_DifferentRegulation);
                sub_02036594(4, commClubMan->unk_95);
                return;
            }
        }

        sub_02032E1C(commClubMan->unk_95);
        sub_02036594(2, commClubMan->unk_95);

        if (CommClubMan_MaxPlayers() == CommInfo_CountReceived()) {
            commClubMan->connectedCnt = CommInfo_CountReceived();

            if (CommClubMan_MaxPlayers() > 2) {
                CommClubMan_SetTask(ov7_0224AC08);
            } else {
                CommClubMan_DestroyList(task, commClubMan);
                ov7_0224B054(commClubMan);
            }
        } else {
            ov7_0224A5D0();
            CommClubMan_SetTask(ov7_0224ABE0);
        }
    } else if (v1 != 0xffffffff) {
        if (commClubMan->commType == COMM_TYPE_CONTEST) {
            for (v2 = 1; v2 < CommClubMan_MaxPlayers(); v2++) {
                if (CommSys_IsPlayerConnected(v2)) {
                    CommInfo_InitPlayer(v2);
                    sub_02036594(5, v2);
                }
            }

            ov7_0224A5D0();
            CommClubMan_SetTask(ov7_0224ABE0);
        } else {
            CommInfo_InitPlayer(commClubMan->unk_95);
            sub_02036594(3, commClubMan->unk_95);
            ov7_0224A5D0();
            CommClubMan_SetTask(ov7_0224ABE0);
        }
    }
}

void CommClubTask_DifferentRegulation(SysTask *task, void *param1);

void ov7_0224ABA4(SysTask *task, void *param1);

void ov7_0224ABE0(SysTask *task, void *param1);

void ov7_0224AC08(SysTask *task, void *param1);

void ov7_0224AC48(SysTask *task, void *param1);

void ov7_0224ACA4(SysTask *task, void *param1);

void ov7_0224AD68(SysTask *task, void *param1);

void ov7_0224ADD8(SysTask *task, void *param1);

void ov7_0224AE10(SysTask *task, void *param1);

void ov7_0224AE78(SysTask *task, void *param1);

void ov7_0224AECC(SysTask *task, void *param1);

void ov7_0224AF2C(SysTask *task, void *param1);

void ov7_0224AF84(SysTask *task, void *param1);

void CommClubMan_DestroyList(SysTask *task, CommClubManager *param1);

void ov7_0224B054(CommClubManager *commClubMan);

void ov7_0224B08C(CommClubManager *commClubMan);

void ov7_0224B0E8(SysTask *task, void *param1);

void CommClubTask_WaitForGroup(SysTask *task, void *param1);

void CommClubTask_ExitGuestRoom(SysTask *task, void *param1);

void CommClubTask_ExitGuestRoomEnd(SysTask *task, void *param1);

void CommClubMan_PlayerRefused(CommClubManager *commClubMan);

void ov7_0224B31C(SysTask *task, void *param1);

void ov7_0224B348(CommClubManager *commClubMan);

void ov7_0224B370(SysTask *task, void *param1);

void ov7_0224B3A8(CommClubManager *commClubMan);

int CommClubMan_MinPlayers(void);

int CommClubMan_MaxPlayers(void);

int CommClubMan_Regulation(void);

void CommClub_StartBattleClient(FieldSystem *fieldSystem, int commType, int param2, int param3);

void CommClub_PrintChooseJoinMsg(void);

u32 CommClub_CheckWindowOpenClient(void);

void CommClub_StartBattleServer(FieldSystem *fieldSystem, int commType, int param2, int param3);

void ov7_0224B4B8(void);

u32 CommClub_CheckWindowOpenServer(void);

BOOL ov7_0224B4E4(void);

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

void CommClubMan_Run(SysTask *task, void *param1);
void CommClubMan_SetTask(CommClubManTaskFunc param0);
void CommClubMan_PrintMessage(int param0, BOOL param1);
void CommClubMan_StartBattleClient(CommClubManager *param0);
void CommClubMan_StartBattleServer(CommClubManager *param0);
void ov7_02249C44(ListMenu *param0, u32 param1, u8 param2);
void ov7_02249C64(ListMenu *param0, u32 param1, u8 param2);
void ov7_02249C94(ListMenu *param0, u32 param1, u8 param2);
void CommClubMan_PrintChooseJoinMsg(CommClubManager *param0);
void CommClubMan_DisplayPersonalTrainerInfo(CommClubManager *param0);
void ov7_02249F54(SysTask *param0, void *param1);
void ov7_02249FFC(SysTask *param0, void *param1);
void ov7_0224A0C8(CommClubManager *param0);
void CommClubTask_SelectServerList(SysTask *param0, void *param1);
void ov7_0224A34C(SysTask *param0, void *param1);
void CommClubTask_WaitConfirmLeaveGroup(SysTask *param0, void *param1);
void CommClubTask_LeaveGroup(SysTask *param0, void *param1);
void CommClubMan_Disconnect(void);
void ov7_0224A53C(CommClubManager *param0);
void ov7_0224A5D0(void);
void ov7_0224A64C(CommClubManager *param0);
void ov7_0224A438(ListMenu *param0, u32 param1, u8 param2);
void ov7_0224A72C(SysTask *param0, void *param1);
void ov7_0224A7D0(SysTask *param0, void *param1);
void ov7_0224A97C(SysTask *param0, void *param1);
void ov7_0224ABA4(SysTask *param0, void *param1);
void ov7_0224ABE0(SysTask *param0, void *param1);
void ov7_0224AC08(SysTask *param0, void *param1);
void ov7_0224AC48(SysTask *param0, void *param1);

void ov06_0223FF94(SysTask *task, void *param1)
{
    CommClubManager *commClubMan = (CommClubManager *)param1;
    int sGroupConfirmMsg[] = {
        0,
        0,
        0,
        23,
        23,
        23,
        24,
        25,
        26,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0
    };

    ov7_0224A64C(commClubMan);
    CommClubMan_PrintMessage(sGroupConfirmMsg[commClubMan->commType], 0);
    CommClubMan_SetTask(ov7_0224AC48);
}

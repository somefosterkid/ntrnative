#include "global.h"

#include "comm_cmd_manager.h"

#include "battle/battle_system.h"

#include "heap.h"
#include "sys_task_api.h"
#include "unk_02033AE0.h"

typedef struct UnkStruct_sub_02074E5C_Heap_Alloc_2 {
    BattleSystem *unk_0;
    s8 unk_4;
    u8 unk_5[0x3];
} UnkStruct_sub_02074E5C_Heap_Alloc_2;

typedef struct UnkStruct_sub_02074E5C_Heap_Alloc {
    BattleSystem *unk_0;
    s8 unk_4;
    u8 unk_5[0x3];
} UnkStruct_sub_02074E5C_Heap_Alloc;

void sub_02075434(SysTask *task, void *data);

void sub_020754C0(SysTask *task, void *data);


#if defined(SDK_PORT) || defined(NONMATCHING)
#include "unk_02033AE0.h"
void sub_02075534(int, int, void *, void *);
void sub_02075028(int, int, void *, void *);
void sub_020750B4(int, int, void *, void *);
u32 sub_02074ED8(void);
void sub_0207513C(int, int, void *, void *);
u32 sub_02074EDC(void);
void *sub_02074EF8(int, void *, int);
void sub_020751A8(int, int, void *, void *);
u32 sub_02074EF4(void);
void *sub_02074F18(int, void *, int);
void sub_02075210(int, int, void *, void *);
u32 sub_02074EE4(void);
void *sub_02074F38(int, void *, int);
void sub_0207530C(int, int, void *, void *);
u32 sub_02074EEC(void);
void *sub_02074F54(int, void *, int);
void sub_02075398(int, int, void *, void *);
void *sub_02074F74(int, void *, int);
void *sub_02074F7C(int, void *, int);
void sub_02075424(int, int, void *, void *);
void *sub_02074F84(int, void *, int);
void *sub_02074F8C(int, void *, int);
void sub_020755B4(int, int, void *, void *);
u32 sub_020755E4(void);
void *sub_02074F94(int, void *, int);

const CommCmdTable _020FFE30[] = {
    { sub_02075534, sub_020342B8, NULL },
    { sub_02075028, sub_020342B8, NULL },
    { sub_020750B4, sub_02074ED8, NULL },
    { sub_0207513C, sub_02074EDC, sub_02074EF8 },
    { sub_020751A8, sub_02074EF4, sub_02074F18 },
    { sub_02075210, sub_02074EE4, sub_02074F38 },
    { sub_0207530C, sub_02074EEC, sub_02074F54 },
    { sub_02075398, sub_02074EF4, sub_02074F74 },
    { sub_02075398, sub_02074EF4, sub_02074F7C },
    { sub_02075424, sub_02074EE4, sub_02074F84 },
    { sub_02075424, sub_02074EE4, sub_02074F8C },
    { sub_020755B4, sub_020755E4, sub_02074F94 },
};
#else
extern const CommCmdTable _020FFE30[];
#endif

void sub_02074E5C(BattleSystem *arg0);

void sub_02074E5C(BattleSystem *battleSystem) {
    UnkStruct_sub_02074E5C_Heap_Alloc *v0;
    UnkStruct_sub_02074E5C_Heap_Alloc_2 *v1;

    if (!(BattleSystem_GetBattleSpecial(battleSystem) & 0x10)) {
        v0 = Heap_Alloc(HEAP_ID_BATTLE, sizeof(UnkStruct_sub_02074E5C_Heap_Alloc));
        v1 = Heap_Alloc(HEAP_ID_BATTLE, sizeof(UnkStruct_sub_02074E5C_Heap_Alloc_2));
        sub_0203410C(_020FFE30, 0xC, battleSystem);
        v0->unk_0 = battleSystem;
        v0->unk_4 = 0;
        v1->unk_0 = battleSystem;
        v1->unk_4 = 0;
        ov12_0223BBFC(battleSystem, (u8 *)&v0->unk_4);
        ov12_0223BC08(battleSystem, (u8 *)&v1->unk_4);
        SysTask_CreateOnMainQueue(sub_02075434, v0, 0U);
        SysTask_CreateOnMainQueue(sub_020754C0, v1, 0U);
    }
}

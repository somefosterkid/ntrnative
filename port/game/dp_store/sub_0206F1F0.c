// sub_0206F1F0: the field task behind the Nintendo WFC menu: it runs the menu's application and does what the player chose
// (a battle over Wi-Fi, the link's menu, the settings, the end). Stands for the function in arm9/asm/unk_0206F1F0.s.
// Written from the asm: Diamond and Pearl have 12 states and 10 answers, Platinum's (unk_0207DA28.c, which the decomp's
// export follows) has more of both and numbers the battles' answers another way.
#include "constants/heap.h"
#include "field/field_system.h"

#include "field_task.h"
#include "heap.h"
#include "overlay_manager.h"
#include "vars_flags.h"

// the menu's argument (0xC bytes) and the task's environment (0x10 bytes on the DS): sub_0206F38C allocates both by those
// literal sizes, which are too small for 64-bit pointers: it needs sizeof
typedef struct WFCMenuArgs {
    SaveData *saveData;
    int answer;
    void *battleData;
} WFCMenuArgs;

typedef struct WFCMenuTaskEnv {
    WFCMenuArgs *menu;
    int state;
    u16 *result;
    u8 battleLevel;
    u8 battleIsDouble;
} WFCMenuTaskEnv;

extern const ApplicationManagerTemplate UNK_020F943C; // the WFC menu's application

FieldSystem *TaskManager_GetFieldSystem(FieldTask *task);
void *TaskManager_GetEnvironment(FieldTask *task);
VarsFlags *Save_VarsFlags_Get(SaveData *saveData);
BOOL sub_0203384C(SaveData *saveData);                                       // the Wi-Fi list holds a valid login
void sub_0205F304(VarsFlags *varsFlags);                                     // the flag "has been connected to Wi-Fi"
void sub_020471C0(FieldTask *task, void *data, int level, int isDouble);     // starts the battle over Wi-Fi
void sub_020383D8(FieldTask *task);
void Overlay_LoadWFCSettingsOverlay(void);
void ov13_02211E60(int heapID);

static inline void SetBattle(WFCMenuTaskEnv *env, u8 level, u8 isDouble)
{
    env->battleLevel = level;
    env->battleIsDouble = isDouble;
    env->state = 4;
}

BOOL sub_0206F1F0(FieldTask *task)
{
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(task);
    WFCMenuTaskEnv *env = TaskManager_GetEnvironment(task);

    switch (env->state) {
    case 0:
        env->menu->saveData = fieldSystem->saveData;
        // fall through
    case 1:
        env->state++;

        if (env->menu->answer == 1 && sub_0203384C(fieldSystem->saveData)) {
            env->state = 10;
            *env->result = 0;
        }
        break;
    case 2:
        FieldTask_RunApplication(task, &UNK_020F943C, env->menu);
        env->state++;
        break;
    case 3:
        if (sub_0203384C(fieldSystem->saveData)) {
            sub_0205F304(Save_VarsFlags_Get(fieldSystem->saveData));
        }

        switch (env->menu->answer) {
        case 1: SetBattle(env, 50, 1); break;
        case 2: SetBattle(env, 100, 1); break;
        case 3: SetBattle(env, 0, 1); break;
        case 4: SetBattle(env, 50, 0); break;
        case 5: SetBattle(env, 100, 0); break;
        case 6: SetBattle(env, 0, 0); break;
        case 7: env->state = 6; break;
        case 8: env->state = 9; break;
        case 9: env->state = 8; break;
        case 10:
            *env->result = 1;
            env->state = 11;
            break;
        }
        break;
    case 4:
        sub_020471C0(task, env->menu->battleData, env->battleLevel, env->battleIsDouble);
        env->state++;
        break;
    case 5:
        env->state = 2;
        break;
    case 6:
        sub_020383D8(task);
        env->state++;
        break;
    case 7:
        env->state = 2;
        break;
    case 8:
        Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_54, 0x40100);
        Overlay_LoadWFCSettingsOverlay();
        ov13_02211E60(HEAP_ID_54);
        OS_ResetSystem(0);
        break;
    case 9:
    case 10:
    case 11:
        env->state++; // the ROM does this after the free
        Heap_Free(env->menu);
        Heap_Free(env);
        return TRUE;
    default:
        return TRUE;
    }

    return FALSE;
}

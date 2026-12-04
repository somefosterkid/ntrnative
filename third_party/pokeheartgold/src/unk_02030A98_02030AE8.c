#include "global.h"

#include "save.h"
#include "save_frontier.h"
#include "unk_02030A98.h"


void sub_02030AF8(BattleHallSave *challenge);

BattleFactoryStreakFlags *sub_02030AE8(SaveData *saveData) {
    FrontierSave *frontier = Save_Frontier_GetStatic(saveData);
    return &frontier->factory.streakFlags;
}

void sub_02030AF8(BattleHallSave *challenge) {
    MI_CpuFill8(challenge, 0, sizeof(BattleHallSave));
}

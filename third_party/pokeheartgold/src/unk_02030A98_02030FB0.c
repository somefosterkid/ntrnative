#include "global.h"
#include "overlay_80_frontier_opponent.h"
#include "mail_message_types.h"
#include "unk_0202D230.h"
#include "overlay_73_wifi_battle_tower_app_state.h"
#include "battle_castle_save.h"
#include "save_frontier.h"


void sub_02030FB0(BattleArcadeStreakFlags *flags, u8 field, u8 challengeType, u8 unused, const void *value);
u32 sub_02030FE4(BattleArcadeStreakFlags *flags, u8 field, u8 challengeType, u8 unused, void *unused2);
u32 Save_Frontier_sizeof(void);

void sub_02030A98(BattleFactoryStreakFlags *);
void sub_02030C50(BattleHallStreakFlags *);
s32 sub_02030DFC(void *);
void sub_02030F94(BattleArcadeStreakFlags *);
extern s32 _021D2AFC;
void Save_Frontier_Init(FrontierSave *save);

void sub_02030FB0(BattleArcadeStreakFlags *flags, u8 field, u8 challengeType, u8 unused, const void *value) {
    u8 *value_dupe = (u8 *)value;
    switch (field) {
    case 8:
        if (*value_dupe >= 1) {
            flags->streakActiveFlags |= 1 << challengeType;
        } else {
            flags->streakActiveFlags &= 0xff ^ (1 << challengeType);
        }
        break;
    default:
        ((0) ? (void)0 : GF_AssertFail());
        break;
    }
}

u32 sub_02030FE4(BattleArcadeStreakFlags *flags, u8 field, u8 challengeType, u8 unused, void *unused2) {
    switch (field) {
    case 8:
        return (flags->streakActiveFlags >> challengeType) & 0x1;
    default:
        ((0) ? (void)0 : GF_AssertFail());
        break;
    }

    return 0;
}

u32 Save_Frontier_sizeof(void) {
    return sizeof(FrontierSave);
}

void Save_Frontier_Init(FrontierSave *save) {
    MI_CpuFill8(save, 0U, sizeof(FrontierSave));
    sub_0202D240(&save->unk_950.wifiBattleTowerRecord);
    sub_0202D254(save->unk_950.easyChatMessages.sentences);
    sub_0202D274(&save->unk_950.wifiBattleTowerDownloadData);
    sub_02030A98(&save->factory.streakFlags);
    sub_02030C50(&save->hall.streakFlags);
    sub_02030DFC(&save->castle.persistentSave);
    sub_02030F94(&save->arcade.streakFlags);
    MI_CpuCopy8(save, &_021D2AFC, sizeof(FrontierSave));
}

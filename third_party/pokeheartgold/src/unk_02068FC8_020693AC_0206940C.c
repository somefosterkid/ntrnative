#include "global.h"

#include "player_data.h"
#include "save.h"
#include "trainer_case.h"
#include "save_trainer_card.h"
#include "field_system.h"

void sub_0206940C(PlayerProfile *param_1, FieldSystem *param_2, TrainerCase *param_3);

void sub_0206940C(PlayerProfile *param_1, FieldSystem *param_2, TrainerCase *param_3) {
    struct SaveTrainerCard *data;
    BOOL BVar2;
    u32 uVar4;
    u16 uVar5;

    data = Save_TrainerCard_Get(param_2->saveData);
    TrainerCard_GetBadgeShininessArr(data);
    uVar4 = 0;
    do {
        param_3->badges[uVar4].obtained = 0;
        param_3->badges[uVar4].polish = 0;
        uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 8);
    uVar5 = 1;
    uVar4 = 0;
    do {
        BVar2 = PlayerProfile_TestBadgeFlag(param_1, uVar4);
        if (BVar2 != 0) {
            param_3->badgeFlags = param_3->badgeFlags | uVar5;
        }
        uVar5 = uVar5 << 1;
        uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 0x10);
    return;
}

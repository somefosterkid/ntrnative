#include "global.h"

#include "save_trainer_house.h"

s32 ov112_021F35A4(TrainerHouse *house);

s32 ov112_021F35A4(TrainerHouse *house) {
    TrainerHouseSet *set;
    s32 i;
    s32 count;

    i = 0;
    set = house->sets;
    count = 0;
    do {
        if (TrainerHouseSet_CheckHasData(set) == 0) {
            break;
        }
        i++;
        set++;
        count++;
    } while (i < MAX_NUM_TRAINER_HOUSE_SETS);
    return count;
}

s32 ov112_021F35C8(TrainerHouse *house, TrainerHouseTrainer *trainer, s32 *found);

s32 ov112_021F35C8(TrainerHouse *house, TrainerHouseTrainer *trainer, s32 *found) {
    s32 i;

    for (i = 0; i < MAX_NUM_TRAINER_HOUSE_SETS; i++) {
        if (TrainerHouseSet_CheckHasData(&house->sets[i]) != 0 && TrainerHouseTrainer_Compare(&house->sets[i].trainer, trainer) != 0) {
            *found = 1;
            return i;
        }
    }
    *found = 0;
    return 0;
}

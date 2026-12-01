#include "global.h"

#include "save_local_field_data.h"
#include "overlay_112_pokewalker_app.h"

s32 ov112_021F328C(SaveData *, TrainerHouseSet *);

void ov112_021ED530(Ov112PokewalkerApp *arg0);

void ov112_021ED530(Ov112PokewalkerApp *arg0) {
    int i;
    if (LocalFieldData_GetCurrentPosition(Save_LocalFieldData_Get(arg0->saveData))->mapId != 0x1F3) {
        for (i = 9; i >= 0; i--) {
            u16 v = arg0->unk_B184[i + 1].state;
            if (v == 7 || v == 8) {
                ov112_021F328C(arg0->saveData, &arg0->unk_B184[i + 1].set);
            }
        }
    }
}

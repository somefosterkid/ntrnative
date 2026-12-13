/* Mining_GetWeightOfItem: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "field_system.h"
#include "pokedex.h"
#include "savedata.h"
#include "underground.h"

#include "../notwin/ov18_0223AE88.h"

extern MiningEnvHeadDP *sMiningEnv;
BOOL sub_02025C38(Underground *underground);

int Mining_GetWeightOfItem(MiningObjectDP *item)
{
    SaveData *saveData = FieldSystem_GetSaveData(sMiningEnv->fieldSystem);
    Underground *underground = SaveData_GetUnderground(saveData);
    BOOL unlocked = sub_02025C38(underground);
    BOOL isNationalDexObtained = Pokedex_IsNationalDexObtained(SaveData_GetPokedex(saveData));
    int weight = 0;

    if (isNationalDexObtained) {
#ifdef DIAMOND
        weight += item->diamondNatDexWeight;
#else
        weight += item->pearlNatDexWeight;
#endif
    } else {
#ifdef DIAMOND
        weight += item->diamondWeight;
#else
        weight += item->pearlWeight;
#endif
    }

    if (unlocked) {
#ifdef DIAMOND
        if (item->itemID == 6) {
#else
        if (item->itemID == 7) {
#endif
            weight += 0x21;
        }
#ifdef DIAMOND
        if (item->itemID == 1) {
#else
        if (item->itemID == 2) {
#endif
            weight += 0x42;
        }
    }

    return weight;
}

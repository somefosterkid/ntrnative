/* ov05_021F1D2C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "savedata.h"
#include "struct_decls/map_object_manager.h"

s32 ov05_021F1F58(void);
s32 ov05_021F379C(void);
s32 sub_020583A0(MapObjectManager *);
s32 sub_020583A4(MapObjectManager *, s32);
s32 sub_020583AC(MapObjectManager *);
void GF_AssertFail(void);
void MapObjectManager_ClearFlagsBits(MapObjectManager *mapObjMan, u32 flag);
void ov05_021F1D80(SaveData *saveData);
int sub_020587E0(const MapObjectManager *mapObjMan);

void ov05_021F1D2C(MapObjectManager *arg0) {
    if (sub_020587E0(arg0) != 1) {
        GF_AssertFail();
    }
    sub_020583A0(arg0);
    ov05_021F1F58();
    sub_020583AC(arg0);
    ov05_021F379C();
    sub_020583A4(arg0, 0);
    MapObjectManager_ClearFlagsBits(arg0, 1U);
    ov05_021F1D80((SaveData *) arg0);
}

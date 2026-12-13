#include "unk_02033778.h"

#include "global.h"

#include "player_data.h"
#include "unk_0202F150.h"

extern PlayerProfile *sub_0202DFA4(s32 param0);
extern u32 sub_0202E020(s32 param0);
extern u32 sub_0202E044(s32 param0);
extern u32 WiFiHistory_GetGeonetCommunicatedWith(struct WiFiHistory *param0, u32 param1, u32 param2, u32 language);
extern void WiFiHistory_SetGeonetCommunicatedWith(struct WiFiHistory *param0, u32 param1, u32 param2, u32 param3);

void sub_02033778(struct WiFiHistory *param0) {
    s32 unk = CommSys_ConnectedCount();
    if (sub_0202DFA4(0) != NULL) {
        for (s32 i = 0; i < unk; i++) {
            if (CommSys_CurNetId() != i) {
                WiFiHistory_FlagGeonetCommunicatedWith(param0, sub_0202E020(i), sub_0202E044(i), PlayerProfile_GetLanguage(sub_0202DFA4(i)));
            }
        }
    }
}

void WiFiHistory_FlagGeonetCommunicatedWith(struct WiFiHistory *param0, u32 param1, u32 param2, u32 language) {
    if (WiFiHistory_GetGeonetCommunicatedWith(param0, param1, param2, language) == 0) {
        WiFiHistory_SetGeonetCommunicatedWith(param0, param1, param2, 1);
    }
}

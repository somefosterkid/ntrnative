/* BattleSubscreen_DrawTargetSelectMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum battle_subscreen.c + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/easy_chat/defs.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "font.h"
#include "generated/genders.h"
#include "message.h"
#include "nitro/fs/archive.h"
#include "pokemon.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/daycare.h"
#include "struct_defs/pokemon.h"
#include "text.h"

void BattleSubscreen_NewFontOAM(BattleSubscreen *btlSubscreen, FontOAMEntry *fontOAMEntry, const String *str, enum Font font, TextColor textColor, int plttOffset, int plttResID, int x, int y, int centerX, TextWindowLayout *precomputedLayout);
void BattleSubscreen_DrawTargetSelectBg(BattleSubscreen *btlSubscreen);
void ClearMenuSlotBg(BattleSubscreen *btlSubscreen, int slotIndex);
void GetTargetSlotFlags(BattleSubscreen *btlSubscreen, u8 *outFlags, BOOL checkPresence);
void BattleSubscreen_LoadPokeIconResources(BattleSubscreen *btlSubscreen);
ManagedSprite *BattleSubscreen_NewPokeIconSprite(BattleSubscreen *btlSubscreen, Pokemon *mon, int iconSlot, int curHP, int maxHP, int monStatus);

/* D/P: the cancel label is the 16 bytes before the name table (ov11_0225F7C4: u32 2,3,4,0xFF); the code reads +0x20 of it (= name table [4]) */
extern __attribute__((aligned(4))) const u16 sTargetSelectCancelPosition[4][2];

extern __attribute__((aligned(4))) const u16 sTargetSelectNamePositions[5][2];

void BattleSubscreen_DrawTargetSelectMenu(BattleSubscreen *btlSubscreen, int unused1, int unused2)
{
    TargetSelectData *targetSelectData = &btlSubscreen->activeMenuData.targetSelectData;

    btlSubscreen->targetingLayout = targetSelectData->targetingLayout;
    btlSubscreen->battlerType = targetSelectData->battlerType;

    MessageLoader *msgLoader = BattleSystem_GetMessageLoader(btlSubscreen->battleSys);

    u8 targetSlotFlags[4];
    String *message, *formatMsg;
    Pokemon *partyMon;
    BoxPokemon *boxMon;
    StringTemplate *template = BattleSystem_GetStringTemplate(btlSubscreen->battleSys);
    TextColor textColor;
    u8 unreadBattlerTypes[6];
    u8 battlersByType[6];

    GetTargetSlotFlags(btlSubscreen, targetSlotFlags, 0);
    BattleSubscreen_LoadPokeIconResources(btlSubscreen);
    BattleSubscreen_DrawTargetSelectBg(btlSubscreen);
    BattleSystem_SetBattlerTypes(btlSubscreen->battleSys, unreadBattlerTypes);
    BattleSystem_SetBattlersByType(btlSubscreen->battleSys, battlersByType);

    message = String_Init(12 + 2 + 5 * 2, HEAP_ID_BATTLE);

    for (int i = 0; i < MAX_BATTLERS; i++) {
        int battlerIndex = battlersByType[2 + i];

        if (targetSelectData->targetMonData[battlerIndex].isPresent == TRUE && targetSlotFlags[i] == TRUE) {
            if (targetSelectData->targetMonData[battlerIndex].gender == GENDER_MALE) {
                formatMsg = MessageLoader_GetNewString(msgLoader, 962);
            } else if (targetSelectData->targetMonData[battlerIndex].gender == GENDER_FEMALE) {
                formatMsg = MessageLoader_GetNewString(msgLoader, 963);
            } else {
                formatMsg = MessageLoader_GetNewString(msgLoader, 964);
            }

            partyMon = BattleSystem_GetPartyPokemon(btlSubscreen->battleSys, battlerIndex, targetSelectData->targetMonData[battlerIndex].partySlot);

            boxMon = Pokemon_GetBoxPokemon(partyMon);

            StringTemplate_SetNickname(template, 0, boxMon);
            StringTemplate_Format(template, message, formatMsg);

            textColor = i & 1 ? TEXT_COLOR(1, 2, 3) : TEXT_COLOR(4, 5, 6);

            BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[0 + i], message, FONT_SUBSCREEN, textColor, 6, 0x4E33, sTargetSelectNamePositions[i][0], sTargetSelectNamePositions[i][1], 1, NULL);
            String_Free(formatMsg);

            switch (i) {
            case 1:
                BattleSubscreen_NewPokeIconSprite(btlSubscreen, partyMon, 3, targetSelectData->targetMonData[battlerIndex].curHP, targetSelectData->targetMonData[battlerIndex].maxHP, targetSelectData->targetMonData[battlerIndex].stockStatus);
                break;
            case 3:
                BattleSubscreen_NewPokeIconSprite(btlSubscreen, partyMon, 5, targetSelectData->targetMonData[battlerIndex].curHP, targetSelectData->targetMonData[battlerIndex].maxHP, targetSelectData->targetMonData[battlerIndex].stockStatus);
                break;
            }
        } else {
            if (!targetSlotFlags[i]) {
                ClearMenuSlotBg(btlSubscreen, i);
            }
        }
    }

    String_Free(message);

    String *cancelMsg = MessageLoader_GetNewString(msgLoader, 930);
    BattleSubscreen_NewFontOAM(btlSubscreen, &btlSubscreen->fontOAMEntry[4], cancelMsg, FONT_SUBSCREEN, TEXT_COLOR(10, 11, 12), 2, 0x4E33, sTargetSelectCancelPosition[8][0], sTargetSelectCancelPosition[8][1], 1, NULL);
    String_Free(cancelMsg);
}

/* BattleMessage_PrintTrainerMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "bg_window.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "easy_chat_sentence.h"
#include "font.h"
#include "generated/trainer_message_types.h"
#include "message.h"
#include "render_text.h"
#include "string_gf.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/species.h"
#include "text.h"
#include "trainer_data.h"

BOOL BattleMessage_Callback(TextPrinterTemplate *unused, u16 soundCommand);

u8 BattleMessage_PrintTrainerMessage(BattleSystem *battleSys, int trainerID, int battler, enum TrainerMessageType msgType, int renderDelay)
{
    Window *window = BattleSystem_GetWindow(battleSys, 0);
    int printerID;

    if (battleSys->battleType & BATTLE_TYPE_FRONTIER) {
        if (trainerID == 10000) {
            String *string;

            if (msgType == TRMSG_WIN) {
                string = EasyChatSentence_ToString(&battleSys->trainers[battler].winMsg, HEAP_ID_BATTLE);
            } else {
                string = EasyChatSentence_ToString(&battleSys->trainers[battler].loseMsg, HEAP_ID_BATTLE);
            }

            Window_FillTilemap(window, 0xFF);
            printerID = Text_AddPrinterWithParams(window, FONT_MESSAGE, string, 0, 0, renderDelay, BattleMessage_Callback);
            String_Free(string);
        } else {
            String *string;
            int entryID;

            if (msgType == TRMSG_WIN) {
                entryID = trainerID * 3 + 1;
            } else {
                entryID = trainerID * 3 + 2;
            }

            MessageLoader *loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 555, HEAP_ID_BATTLE);
            string = MessageLoader_GetNewString(loader, entryID);

            Window_FillTilemap(window, 0xFF);

            printerID = Text_AddPrinterWithParams(window, FONT_MESSAGE, string, 0, 0, renderDelay, BattleMessage_Callback);
            String_Free(string);
            MessageLoader_Free(loader);
        }
    } else {
        Trainer_LoadMessage(trainerID, msgType, battleSys->msgBuffer, HEAP_ID_BATTLE);
        Window_FillTilemap(window, 0xFF);
        printerID = Text_AddPrinterWithParams(window, FONT_MESSAGE, battleSys->msgBuffer, 0, 0, renderDelay, BattleMessage_Callback);
    }

    return printerID;
}

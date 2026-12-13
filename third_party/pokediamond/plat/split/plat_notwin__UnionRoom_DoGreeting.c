/* UnionRoom_DoGreeting: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_information.h"
#include "communication_system.h"
#include "constants/narc.h"
#include "easy_chat_words.h"
#include "heap.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"
#include "trainer_info.h"

extern TrainerInfo *sub_0202EF84(int index);
extern const int UNK_020F5948[7];

void UnionRoom_DoGreeting(StringTemplate *strTemplate, BOOL useConnectedPlayer, int localID, TrainerInfo *playerTrainerInfo, UnlockedEasyChatWords *unlockedWords)
{
    TrainerInfo *commTrainerInfo;
    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x240, 4);
    int entryID;
    int language;
    String *string;

    if (useConnectedPlayer == 0) {
        commTrainerInfo = sub_0202EF84(localID - 1);
    } else {
        commTrainerInfo = CommInfo_TrainerInfo(CommSys_CurNetId() ^ 1);
    }

    if (commTrainerInfo == NULL) {
        return;
    }

    StringTemplate_SetPlayerName(strTemplate, 0, commTrainerInfo);
    StringTemplate_SetPlayerName(strTemplate, 1, playerTrainerInfo);

    language = TrainerInfo_Language(commTrainerInfo);

    if (language >= 1 && language <= 7) {
        u16 index = language - 1;

        if (index < 7 && UNK_020F5948[index] >= 0) {
            Save_EasyChat_SetGreetingFlag(unlockedWords, UNK_020F5948[index]);
        }
    }

    switch (language) {
    case 1:
        entryID = 0xd1;
        break;
    case 2:
        entryID = 0xd2;
        break;
    case 3:
        entryID = 0xd3;
        break;
    case 4:
        entryID = 0xd4;
        break;
    case 5:
        entryID = 0xd5;
        break;
    case 7:
        entryID = 0xd6;
        break;
    default:
        entryID = 0xd7;
    }

    string = MessageLoader_GetNewString(msgLoader, entryID);
    StringTemplate_SetString(strTemplate, 2, string, 0, 1, language);
    Heap_Free(string);
    MessageLoader_Free(msgLoader);
}

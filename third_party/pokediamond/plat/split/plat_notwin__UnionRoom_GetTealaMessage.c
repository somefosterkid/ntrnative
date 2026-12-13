/* UnionRoom_GetTealaMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "appearance.h"
#include "mail.h"
#include "string_template.h"
#include "trainer_info.h"
#include "union_room.h"

u8 PlayerProfile_GetAvatar(const TrainerInfo *info);
BOOL MailMsg_IsInit(const EasyChatSentence *sentence);
u32 MailMsg_GetMsgBank(const EasyChatSentence *sentence);
u32 MailMsg_GetMsgNo(const EasyChatSentence *sentence);
u16 MailMsg_GetFieldI(const EasyChatSentence *sentence, int slot);
extern const int UNK_020F5A74[20];

int UnionRoom_GetTealaMessage(UnionRoomManager *manager, StringTemplate *strTemplate)
{
    int i;
    int count = 0;
    int msgNo;
    int avatar;
    u16 word;

    for (i = 0; i < 10; i++) {
        if (manager->bssDesc[i] != NULL) {
            count++;
        }
    }
    if (count != 0) {
        return 164;
    }
    if (MailMsg_IsInit(&manager->pendingSentence) == 0) {
        return 165;
    }
    if (MailMsg_GetMsgBank(&manager->pendingSentence) != 4) {
        avatar = PlayerProfile_GetAvatar(manager->trainerInfo);
        StringTemplate_SetPokemonTypeName(strTemplate, 0, Appearance_GetData(TrainerInfo_Gender(manager->trainerInfo), avatar, 2));
        return 166;
    }
    msgNo = MailMsg_GetMsgNo(&manager->pendingSentence);
    if (msgNo >= 20) {
        msgNo = 0;
    }
    word = MailMsg_GetFieldI(&manager->pendingSentence, 0);
    if (word != 0xFFFF) {
        StringTemplate_SetEasyChatWord(strTemplate, 0, word);
    }
    return UNK_020F5A74[msgNo];
}

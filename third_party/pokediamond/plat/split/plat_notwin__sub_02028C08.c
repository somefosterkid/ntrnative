/* JournalEntry_SaveOnlineEvent: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "journal.h"

u8 *JournalEntry_GetEmptyOnlineEvent(JournalEntry *journalEntry);
s32 JournalEntry_SaveOnlineEventBattle(u8 *, u8 *);
s32 JournalEntry_SaveOnlineEventInteraction(u8 *, u8 *);
s32 JournalEntry_SaveOnlineEventTrade(u8 *, u8 *);
s32 JournalEntry_SaveOnlineEventMisc(JournalEntry *, u8 *);
s32 JournalEntry_SaveOnlineEventMinigame(u8 *, u8 *);

void JournalEntry_SaveOnlineEvent(JournalEntry *arg0, u8 *arg1) {
    u8 *temp_r0;
    u8 temp_r1;

    temp_r0 = JournalEntry_GetEmptyOnlineEvent(arg0);
    temp_r1 = *arg1;
    switch (temp_r1) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 11:
        JournalEntry_SaveOnlineEventBattle(temp_r0, arg1);
        return;
    case 6:
        JournalEntry_SaveOnlineEventInteraction(temp_r0, arg1);
        return;
    case 7:
    case 9:
    case 15:
        JournalEntry_SaveOnlineEventTrade(temp_r0, arg1);
        return;
    case 8:
    case 10:
    case 12:
    case 14:
    case 16:
        JournalEntry_SaveOnlineEventMisc(arg0, arg1);
        return;
    case 13:
        JournalEntry_SaveOnlineEventMinigame(temp_r0, arg1);
        /* fallthrough */
    default:
        return;
    }
}

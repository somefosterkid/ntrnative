/* Contest_GetActingCompetitionMessageIntroAnnouncement: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov12_02235A98.h"

extern const ActingCompetitionMessages ov12_022451D4[3];

u16 Contest_GetActingCompetitionMessageIntroAnnouncement(int idx) {
    ActingCompetitionMessages messages = ov12_022451D4[2];

    return messages.v[idx];
}

/* ov11_0223128C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "game_records.h"
#include "struct_defs/battle_system.h"

void ov11_0223128C(BattleSystem *battleSys, int id)
{
    GameRecords_IncrementRecordValue(battleSys->records, id);
}

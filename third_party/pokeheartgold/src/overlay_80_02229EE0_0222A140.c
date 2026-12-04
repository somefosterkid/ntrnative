#include "global.h"

#include "frontier_pokemon.h"
#include "msgdata.h"
#include "pm_string.h"
#include "pokemon.h"

void ov80_0222A140(const FrontierPokemon *frontierMon, Pokemon *mon, s32 setLevel);

void ov80_0222A140(const FrontierPokemon *frontierMon, Pokemon *mon, s32 setLevel) {
    s32 ivs;
    s32 ppUps;
    u8 buf[4];
    MsgData *msgData;
    String *str;
    s32 level;
    s32 i;

    level = setLevel;
    ZeroMonData(mon);
    if (level == 0x78) {
        level = 0x32;
    } else if (level == 0x79) {
        level = 0x64;
    }
    ivs = 0x3FFFFFFF & frontierMon->combinedIVs;
    CreateMon(mon, frontierMon->species, level, ivs, 1, frontierMon->personality, 2, 0);
    SetMonData(mon, 0xAF, &ivs);
    CalcMonLevelAndStats(mon);
    buf[1] = frontierMon->form;
    SetMonData(mon, 0x70, &buf[1]);
    SetMonData(mon, 6, &frontierMon->item);
    i = 0;
    do {
        *(u16 *)&buf[2] = frontierMon->moves[i];
        SetMonData(mon, i + 0x36, &buf[2]);
        buf[1] = (frontierMon->combinedPPUps >> (i * 2)) & 3;
        SetMonData(mon, i + 0x3E, &buf[1]);
        buf[0] = GetMonData(mon, i + 0x42, NULL);
        SetMonData(mon, i + 0x3A, buf);
        i += 1;
    } while (i < 4);
    ppUps = frontierMon->otID;
    SetMonData(mon, 7, &ppUps);
    buf[1] = frontierMon->hpEV;
    SetMonData(mon, 0xD, &buf[1]);
    buf[1] = frontierMon->atkEV;
    SetMonData(mon, 0xE, &buf[1]);
    buf[1] = frontierMon->defEV;
    SetMonData(mon, 0xF, &buf[1]);
    buf[1] = frontierMon->speedEV;
    SetMonData(mon, 0x10, &buf[1]);
    buf[1] = frontierMon->spAtkEV;
    SetMonData(mon, 0x11, &buf[1]);
    buf[1] = frontierMon->spDefEV;
    SetMonData(mon, 0x12, &buf[1]);
    SetMonData(mon, 0xA, &frontierMon->ability);
    SetMonData(mon, 9, &frontierMon->friendship);
    if (frontierMon->setSpeciesAsNickname != 0) {
        msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_msgdata_msg, 0xED, HEAP_ID_FIELD1);
        str = NewString_ReadMsgData(msgData, frontierMon->species);
        SetMonData(mon, 0x77, str);
        String_Delete(str);
        DestroyMsgData(msgData);
    } else {
        SetMonData(mon, 0x75, frontierMon->nickname);
    }
    SetMonData(mon, 0xC, &frontierMon->language);
    CalcMonLevelAndStats(mon);
}

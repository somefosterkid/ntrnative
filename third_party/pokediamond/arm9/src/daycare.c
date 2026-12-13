#include "daycare.h"

#include "global.h"

#include "mail.h"
#include "pokemon.h"
#include "save.h"

u32 Save_Daycare_sizeof(void) {
    return sizeof(Daycare);
}

void Save_Daycare_Init(Daycare *daycare) {
    memset(daycare, 0, sizeof(Daycare));
    ZeroBoxMonData(&daycare->mons[0].boxMon);
    ZeroBoxMonData(&daycare->mons[1].boxMon);
    daycare->offspringPersonality = 0;
    daycare->stepCounter = 0;
}

DaycareMon *Save_Daycare_GetMonX(Daycare *daycare, s32 i) {
    return &daycare->mons[i];
}

BoxPokemon *DaycareMon_GetBoxMon(DaycareMon *dcmon) {
    return &dcmon->boxMon;
}

DaycareMail *DaycareMon_GetExtras(DaycareMon *dcmon) {
    return &dcmon->daycareMail;
}

u32 DaycareMon_GetSteps(DaycareMon *dcmon) {
    return dcmon->steps;
}

Mail *DayCareMail_GetMailPtr(DaycareMail *dcmail) {
    return &dcmail->mail;
}

u32 Save_Daycare_GetEggPID(Daycare *daycare) {
    return daycare->offspringPersonality;
}

u8 Save_Daycare_GetEggCycleCounter(Daycare *daycare) {
    return daycare->stepCounter;
}

void DaycareMon_SetSteps(DaycareMon *dcmon, u32 steps) {
    dcmon->steps = steps;
}

void DaycareMon_AddSteps(DaycareMon *dcmon, u32 steps) {
    dcmon->steps += steps;
}

void Save_Daycare_SetEggPID(Daycare *daycare, u32 pid) {
    daycare->offspringPersonality = pid;
}

void Save_Daycare_SetEggCycleCounter(Daycare *daycare, u8 count) {
    daycare->stepCounter = count;
}

BOOL Save_Daycare_MasudaCheck(Daycare *daycare) {
    // Checks if the pokemon come from different countries.
    // Uses language as a proxy for country, even though it
    // only accounts for European languages and Japanese.
    // If true, shiny odds are increased.
    return GetBoxMonData(&daycare->mons[0].boxMon, MON_DATA_LANGUAGE, NULL) != GetBoxMonData(&daycare->mons[1].boxMon, MON_DATA_LANGUAGE, NULL);
}

void DaycareMon_Copy(DaycareMon *dest, const DaycareMon *src) {
    *dest = *src;
}

void DaycareMon_Extras_Init(DaycareMail *mail) {
    int i;

    for (i = 0; i < PLAYER_NAME_LENGTH + 1; i++) {
        mail->otName[i] = 0;
    }

    for (i = 0; i < POKEMON_NAME_LENGTH + 1; i++) {
        mail->monName[i] = 0;
    }

    mail->otName[0] = EOS;
    mail->monName[0] = EOS;
}

void DaycareMon_Init(DaycareMon *mon) {
    ZeroBoxMonData(&mon->boxMon);
    mon->steps = 0;
    DaycareMon_Extras_Init(&mon->daycareMail);
}

Daycare *Save_Daycare_Get(SaveData *savedata) {
    return SaveArray_Get(savedata, SAVE_DAYCARE);
}

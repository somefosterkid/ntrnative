#include "../notwin/naming_screen_dp.h"
#include "applications/naming_screen.h"
#include "genders.h"
#include "math_util.h"
#include "message.h"
#include "string_gf.h"

#ifdef DIAMOND
#define DEFAULT_NAME_MALE_FIRST   0
#define DEFAULT_NAME_FEMALE_FIRST 0x12
#define DEFAULT_NAME_RIVAL        0x58
#else
#define DEFAULT_NAME_MALE_FIRST   0x2C
#define DEFAULT_NAME_FEMALE_FIRST 0x3E
#define DEFAULT_NAME_RIVAL        0x59
#endif

void NamingScreen_UseDefaultName(NamingScreen *namingScreen, NamingScreenArgs *args)
{
    if (namingScreen->type == NAMING_SCREEN_TYPE_PLAYER) {
        String *string;

        if (namingScreen->playerGenderOrMonSpecies == GENDER_MALE) {
            string = MessageLoader_GetNewString(namingScreen->genericNamesMsgLoader, DEFAULT_NAME_MALE_FIRST + LCRNG_Next() % 18);
        } else if (namingScreen->playerGenderOrMonSpecies == GENDER_FEMALE) {
            string = MessageLoader_GetNewString(namingScreen->genericNamesMsgLoader, DEFAULT_NAME_FEMALE_FIRST + LCRNG_Next() % 18);
        }

        String_Copy(args->textInputStr, string);
        String_Free(string);
        String_ToChars(args->textInputStr, args->nameInputRaw, 10);
    } else if (namingScreen->type == NAMING_SCREEN_TYPE_RIVAL) {
        String *string;

        string = MessageLoader_GetNewString(namingScreen->genericNamesMsgLoader, DEFAULT_NAME_RIVAL);

        String_Copy(args->textInputStr, string);
        String_Free(string);
        String_ToChars(args->textInputStr, args->nameInputRaw, 10);
    } else {
        args->returnCode = NAMING_SCREEN_CODE_NO_INPUT;
    }
}

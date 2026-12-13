/* TVSegment_LoadMessage_PokemonPhotoRating: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "field/field_system.h"
#include "math_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/dress_up_photo.h"
#include "struct_defs/image_clips.h"
#include "unk_020298BC.h"

int TVSegment_LoadMessage_PokemonPhotoRating(FieldSystem *fieldSystem, StringTemplate *template)
{
    DressUpPhoto *photo;
    int i, count, rand, slot;
    ImageClips *imageClips = SaveData_GetImageClips(fieldSystem->saveData);

    count = ImageClips_CountDressUpPhotosWithData(imageClips);

    if (count > 1) {
        rand = MTRNG_Next() % count;
    } else {
        rand = 0;
    }

    for (i = 0; i < 11; i++) {
        if (CheckPortraitSlotFull(imageClips, i) == TRUE) {
            if (rand == 0) {
                slot = i;
                break;
            } else {
                rand--;
            }
        }
    }

    if (i >= 11) {
        ErrorHandling_AssertFail();
    }
    photo = sub_02027008(imageClips, slot);

    u16 word;
    String *trainerName = String_Init(8, 4);
    int gender = DressUpPhoto_GetTrainerGender(photo);

    DressUpPhoto_SetTrainerName(photo, trainerName);
    BufferString(template, 0, trainerName, gender, 1, sub_020276A8(photo));
    String_Free(trainerName);

    word = DressUpPhoto_GetTitleWord(photo);
    StringTemplate_SetEasyChatWord(template, 1, word);

    return 50;
}

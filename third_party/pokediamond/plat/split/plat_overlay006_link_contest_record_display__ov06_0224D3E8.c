#include "overlay006/link_contest_record_display.h"

#include <nitro.h>
#include <string.h>

#include "constants/contests.h"

#include "field/field_system.h"

#include "bg_window.h"
#include "field_system.h"
#include "field_task.h"
#include "font.h"
#include "heap.h"
#include "link_contest_records.h"
#include "message.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/link_contest_records.h"

typedef struct LinkContestRecordMessage {
    u32 messageID;
    s16 offsetX;
    s16 offsetY;
} LinkContestRecordMessage;

typedef struct LinkContestRecordEnv {
    LinkContestRecord *linkContestRecord;
    int state;
} LinkContestRecordEnv;

int CalcAlignedTextX(const String *string, enum Font font, enum TextAlignment textAlignment, int textX);
BOOL FieldTask_ShowLinkContestRecords(FieldTask *fieldTask);

#define HEADER_X       120
#define HEADER_NAME_Y  0
#define HEADER_TITLE_Y 16

#define CONTEST_TYPES_X    8
#define FIRST_PLACE_COL_X  112
#define SECOND_PLACE_COL_X 152
#define THIRD_PLACE_COL_X  192
#define FOURTH_PLACE_COL_X 232

#define CONTEST_PLACES_Y 40
#define COOL_ROW_Y       56
#define BEAUTY_ROW_Y     72
#define CUTE_ROW_Y       88
#define SMART_ROW_Y      104
#define TOUGH_ROW_Y      120

extern const LinkContestRecordMessage sRecordMessageContestTypes[CONTEST_TYPE_MAX];

extern const LinkContestRecordMessage sRecordMessagePlaces[CONTEST_NUM_PARTICIPANTS];

extern const LinkContestRecordMessage sRecordMessageRecords[CONTEST_TYPE_MAX][CONTEST_NUM_PARTICIPANTS];

void FieldTask_LinkContestRecordDisplayInit(FieldTask *fieldTask)
{
    LinkContestRecordEnv *recordWindowEnv = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(LinkContestRecordEnv));
    MI_CpuClear8(recordWindowEnv, sizeof(LinkContestRecordEnv));

    FieldTask_InitCall(fieldTask, FieldTask_ShowLinkContestRecords, recordWindowEnv);
}

BOOL FieldTask_ShowLinkContestRecords(FieldTask *fieldTask)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);
    LinkContestRecordEnv *recordWindowEnv = FieldTask_GetEnv(fieldTask);

    switch (recordWindowEnv->state) {
    case 0:
        recordWindowEnv->linkContestRecord = LinkContestRecordDisplay_Show(fieldSystem);
        recordWindowEnv->state++;
        break;
    case 1:
        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
            LinkContestRecordDisplay_Free(recordWindowEnv->linkContestRecord);
            recordWindowEnv->state++;
        }
        break;
    case 2:
        Heap_Free(recordWindowEnv);
        return TRUE;
    }

    return FALSE;
}

void *LinkContestRecordDisplay_Show(void *fieldSystem);

void LinkContestRecordDisplay_Free(LinkContestRecord *linkContestRecord);

int CalcAlignedTextX(const String *string, enum Font font, enum TextAlignment textAlignment, int textX);

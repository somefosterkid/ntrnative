#ifndef UNK_0206015C_H_GUARD
#define UNK_0206015C_H_GUARD

#include "global.h"

#include "script.h"
#include "task.h"

struct GreatMarshLookoutSpriteManager;
struct GreatMarshBinoculars;
struct Location;

struct UnkStruct_0206015C {
    struct GreatMarshLookoutSpriteManager *unk0;
    struct GreatMarshBinoculars *unk4;
    struct Location *unk8;
    u8 unkC;
    u8 unkD;
};

struct UnkStruct_0204652C {
    struct GreatMarshLookoutSpriteManager *unk0;
    struct GreatMarshBinoculars *unk4;
    struct Location *unk8;
    u8 action;
    u8 unkD; // some kind of counter?
    u8 unkE; // some kind of counter?
};

void CallTask_UseGreatMarshBinoculars(struct FieldSystem *fieldSystem);
BOOL Task_UseGreatMarshBinoculars(struct FieldTask *taskManager);

#endif // UNK_0206015C_H_GUARD

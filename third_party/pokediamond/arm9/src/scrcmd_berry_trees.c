#include "global.h"

#include "scrcmd.h"
#include "unk_02029FB0.h"

extern void *FieldSysGetAttrAddr(struct FieldSystem *, int idx);

extern u8 BerryPatches_GetGrowthStage(struct FieldSystem *, LocalMapObject *berryTree);
extern void BerryPatches_SetMulchType(struct FieldSystem *, LocalMapObject *berryTree, u32 mulchVal);
extern u16 BerryPatches_GetItemID(struct FieldSystem *, LocalMapObject *berryTree);
extern u16 BerryPatches_GetMulchItemID(struct FieldSystem *, LocalMapObject *berryTree);
extern u16 BerryPatches_GetMoisture(struct FieldSystem *, LocalMapObject *berryTree);
extern u16 BerryPatches_GetYield(struct FieldSystem *, LocalMapObject *berryTree);
extern void BerryPatches_EndWatering(struct FieldSystem *);
extern void BerryPatches_PlantBerry(struct FieldSystem *, LocalMapObject *berryTree, u16);
extern void BerryPatches_StartWatering(struct FieldSystem *);
extern void BerryPatches_HarvestBerry(struct FieldSystem *, LocalMapObject *berryTree);

BOOL ScrCmd_GetBerryTreeGrowth(struct ScriptContext *ctx) { // 017D
    u16 *ret_ptr = ScriptGetVarPointer(ctx);
    LocalMapObject **berryTree = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);

    *ret_ptr = BerryPatches_GetGrowthStage(ctx->fieldSystem, *berryTree);

    return FALSE;
}

BOOL ScrCmd_GetBerryTreeType(struct ScriptContext *ctx) { // 017E
    LocalMapObject **berryTree = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u16 *ret_ptr = ScriptGetVarPointer(ctx);

    *ret_ptr = BerryPatches_GetItemID(ctx->fieldSystem, *berryTree);

    return FALSE;
}

BOOL ScrCmd_GetBerryTreeMulch(struct ScriptContext *ctx) { // 017F
    LocalMapObject **berryTree = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u16 *ret_ptr = ScriptGetVarPointer(ctx);

    *ret_ptr = BerryPatches_GetMulchItemID(ctx->fieldSystem, *berryTree);

    return FALSE;
}

BOOL ScrCmd_GetBerryTreeWater(struct ScriptContext *ctx) { // 0180
    LocalMapObject **berryTree = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u16 *ret_ptr = ScriptGetVarPointer(ctx);

    *ret_ptr = BerryPatches_GetMoisture(ctx->fieldSystem, *berryTree);

    return FALSE;
}

BOOL ScrCmd_GetBerryTreeAmount(struct ScriptContext *ctx) { // 0181
    LocalMapObject **berryTree = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u16 *ret_ptr = ScriptGetVarPointer(ctx);

    *ret_ptr = BerryPatches_GetYield(ctx->fieldSystem, *berryTree);

    return FALSE;
}

BOOL ScrCmd_SetBerryTreeMulch(struct ScriptContext *ctx) { // 0182
    LocalMapObject **berryTree = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u16 mulchVal = ScriptGetVar(ctx);

    BerryPatches_SetMulchType(ctx->fieldSystem, *berryTree, mulchVal);

    return FALSE;
}

BOOL ScrCmd_SetBerryTreeType(struct ScriptContext *ctx) // 0183 - todo: PlantBerryTree?
{
    LocalMapObject **berryTree = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    struct GameStats *gameStats = Save_GameStats_Get(ctx->fieldSystem->saveData);
    u16 treeType = ScriptGetVar(ctx);

    BerryPatches_PlantBerry(ctx->fieldSystem, *berryTree, treeType);
    GameStats_Inc(gameStats, 3);

    return FALSE;
}

BOOL ScrCmd_Unk0184(struct ScriptContext *ctx) // 0184 - todo: SetBerryTreeWater/WaterBerryTree, or just the animation?
{
    u16 unk = ScriptReadHalfword(ctx);

    switch (unk) {
    case 0:
        BerryPatches_StartWatering(ctx->fieldSystem);
        break;
    case 1:
        BerryPatches_EndWatering(ctx->fieldSystem);
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return TRUE;
}

BOOL ScrCmd_TakeBerryTreeBerries(struct ScriptContext *ctx) // 0185
{
    struct GameStats *gameStats = Save_GameStats_Get(ctx->fieldSystem->saveData);
    LocalMapObject **berryTree = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);

    BerryPatches_HarvestBerry(ctx->fieldSystem, *berryTree);
    GameStats_AddSpecial(gameStats, 0);

    return FALSE;
}

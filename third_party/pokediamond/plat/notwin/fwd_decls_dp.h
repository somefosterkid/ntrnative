/* fwdport (fp3): prototypes of callees a forward-ported piece called undeclared; a piece #defines FWD_NEED_<name> for each one it needs, then includes this file (no include guard). */

#ifdef FWD_NEED_LCRandom
/* from dp:plat/hg/include/math_util.h */
u16 LCRandom(void);
#endif

#ifdef FWD_NEED_GF_AssertFail
/* from dp:plat/hg/include/error_handling.h */
void GF_AssertFail(void);
#endif

#ifdef FWD_NEED_BattleControllerPlayer_InitAI
/* from b17:plat/ly_dp/battle/trainer_ai.h */
void BattleControllerPlayer_InitAI(BattleSystem *battleSys, BattleContext *battleCtx, u8 battler, u8 initScore);
#endif

#ifdef FWD_NEED_CapsuleGraphics_Dummy
/* from dp:plat/hg/include/application/capsule_menu/defs.h */
void CapsuleGraphics_Dummy(CapsuleAppManager *appMan);
#endif

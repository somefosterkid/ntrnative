	.include "asm/macros.inc"
	.include "global.inc"

	.section .rodata

	.global UNK_020F7200
UNK_020F7200: ; 0x020F7200
	.word 0x00000000, 0x00000000, 0x00000000, CanalaveGym_DynamicMapFeaturesFree
	.word Villa_DynamicMapFeaturesFree, SunyshoreGym_DynamicMapFeaturesFree, 0x00000000, 0x00000000

	.global UNK_020F7220
UNK_020F7220: ; 0x020F7220
	.word 0x00000000, PastoriaGym_DynamicMapFeaturesInit, GymDummy, CanalaveGym_DynamicMapFeaturesInit
	.word Villa_DynamicMapFeaturesInit, SunyshoreGym_DynamicMapFeaturesInit, GreatMarshTram_DynamicMapFeaturesInit, PlatformLift_DynamicMapFeaturesInit

	.global sCheckCollisionFuncs
sCheckCollisionFuncs: ; 0x020F7240
	.word 0x00000000, PastoriaGym_DynamicMapFeaturesCheckCollision, 0x00000000, CanalaveGym_DynamicMapFeaturesCheckCollision
	.word FieldSystem_TrySetVillaFurnitureScript, SunyshoreGym_DynamicMapFeaturesCheckCollision, 0x00000000, 0x00000000


// SPDX-License-Identifier: AGPL-3.0-or-later
#include "te2.h"

void EntityBreakable(Entity* self);
void EntityExplosion(Entity* self);
void EntityPrizeDrop(Entity* self);
void EntityDamageDisplay(Entity* self);
void EntityRedDoor(Entity* self);
void EntityIntenseExplosion(Entity* self);
void EntitySoulStealOrb(Entity* self);
void EntityRoomForeground(Entity* self);
void EntityStageNamePopup(Entity* self);
void EntityEquipItemDrop(Entity* self);
void EntityRelicOrb(Entity* self);
void EntityPersistentItemDrop(Entity* self);
void EntityEnemyBlood(Entity* self);
void EntityDummy(Entity* self);
void EntityBackgroundBlock(Entity* self);
void EntityLockCamera(Entity* self);
void EntityUnkId13(Entity* self);
void EntityExplosionVariants(Entity* self);
void EntityGreyPuff(Entity* self);
void EntityParanthropus(Entity* self);
void EntityParanthropusBoneHitbox(Entity* self);
void EntityParanthropusSkull(Entity* self);
void EntityParanthropusThrownBone(Entity* self);
void EntityFleaRider(Entity* self);
void EntitySpittleBone(Entity* self);
void EntityRotateSpittlebone(Entity* self);
void EntitySpittleBoneSpit(Entity* self);
void EntityBlackPanther(Entity* self);
void EntityFleaArmor(Entity* self);
void EntityFleaArmorAttackHitbox(Entity* self);
void EntityFleaMan(Entity* self);
void EntityMudman(Entity* self);
void func_us_801D1298(Entity* self);
void func_us_801D511C(Entity* self);
void func_us_801D58FC(Entity* self);
void func_us_801D5BA4(Entity* self);
void func_us_801D5E90(Entity* self);
void func_us_801D68E0(Entity* self);
void func_us_801D6B8C(Entity* self);
void EntityGhostDancer(Entity* self);
void EntityLossoth(Entity* self);
void EntityLossothEffects(Entity* self);
void EntityLossothFireball(Entity* self);
void EntityLossothNapalmFlare(Entity* self);
void EntityLossothFlames(Entity* self);
void EntityBitterfly(Entity* self);
void EntityHammer(Entity* self);
void EntityGurkhaBodyParts(Entity* self);
void EntityHammerWeapon(Entity* self);
void EntityGurkha(Entity* self);
void EntityGurkhaWeapon(Entity* self);
void EntityBlade(Entity* self);
void EntityBladeWeapon(Entity* self);
void EntityOuijaTable(Entity* self);
void EntityOuijaTableComponent(Entity* self);
void EntitySniperOfGoth(Entity* self);
void EntitySniperOfGothArrow(Entity* self);
void EntityMinotaur(Entity* self);
void EntityMinotaurAttackHitbox(Entity* self);
void EntityMinotaurFireball(Entity* self);
void EntityMinotaurSpitLiquid(Entity* self);
void EntityWerewolf(Entity* self);
void EntityWerewolfAttackHitbox(Entity* self);
void EntityWerewolfEnergyWave(Entity* self);
void EntityWerewolfSpinAttackAfterImage(Entity* self);
void EntityWerewolfDeathFlames(Entity* self);
void EntityMinotaurDeathPuff(Entity* self);

PfnEntityUpdate EntityUpdates[] = {
    /* 0x01 */ EntityBreakable,
    /* 0x02 */ EntityExplosion,
    /* 0x03 */ EntityPrizeDrop,
    /* 0x04 */ EntityDamageDisplay,
    /* 0x05 */ EntityRedDoor,
    /* 0x06 */ EntityIntenseExplosion,
    /* 0x07 */ EntitySoulStealOrb,
    /* 0x08 */ EntityRoomForeground,
    /* 0x09 */ EntityStageNamePopup,
    /* 0x0A */ EntityEquipItemDrop,
    /* 0x0B */ EntityRelicOrb,
    /* 0x0C */ EntityPersistentItemDrop,
    /* 0x0D */ EntityEnemyBlood,
    /* 0x0E */ EntityDummy,
    /* 0x0F */ EntityDummy,
    /* 0x10 */ EntityDummy,
    /* 0x11 */ EntityBackgroundBlock,
    /* 0x12 */ EntityLockCamera,
    /* 0x13 */ EntityUnkId13,
    /* 0x14 */ EntityExplosionVariants,
    /* 0x15 */ EntityGreyPuff,
    /* 0x16 */ EntityParanthropus,
    /* 0x17 */ EntityParanthropusBoneHitbox,
    /* 0x18 */ EntityParanthropusSkull,
    /* 0x19 */ EntityParanthropusThrownBone,
    /* 0x1A */ EntityFleaRider,
    /* 0x1B */ EntitySpittleBone,
    /* 0x1C */ EntityRotateSpittlebone,
    /* 0x1D */ EntitySpittleBoneSpit,
    /* 0x1E */ EntityBlackPanther,
    /* 0x1F */ EntityFleaArmor,
    /* 0x20 */ EntityFleaArmorAttackHitbox,
    /* 0x21 */ EntityFleaMan,
    /* 0x22 */ EntityMudman,
    /* 0x23 */ func_us_801D1298,
    /* 0x24 */ func_us_801D511C,
    /* 0x25 */ func_us_801D58FC,
    /* 0x26 */ func_us_801D5BA4,
    /* 0x27 */ func_us_801D5E90,
    /* 0x28 */ func_us_801D68E0,
    /* 0x29 */ func_us_801D6B8C,
    /* 0x2A */ EntityGhostDancer,
    /* 0x2B */ EntityLossoth,
    /* 0x2C */ EntityLossothEffects,
    /* 0x2D */ EntityLossothFireball,
    /* 0x2E */ EntityLossothNapalmFlare,
    /* 0x2F */ EntityLossothFlames,
    /* 0x30 */ EntityBitterfly,
    /* 0x31 */ EntityHammer,
    /* 0x32 */ EntityGurkhaBodyParts,
    /* 0x33 */ EntityHammerWeapon,
    /* 0x34 */ EntityGurkha,
    /* 0x35 */ EntityGurkhaWeapon,
    /* 0x36 */ EntityBlade,
    /* 0x37 */ EntityBladeWeapon,
    /* 0x38 */ EntityOuijaTable,
    /* 0x39 */ EntityOuijaTableComponent,
    /* 0x3A */ EntitySniperOfGoth,
    /* 0x3B */ EntitySniperOfGothArrow,
    /* 0x3C */ EntityMinotaur,
    /* 0x3D */ EntityMinotaurAttackHitbox,
    /* 0x3E */ EntityMinotaurFireball,
    /* 0x3F */ EntityMinotaurSpitLiquid,
    /* 0x40 */ EntityWerewolf,
    /* 0x41 */ EntityWerewolfAttackHitbox,
    /* 0x42 */ EntityWerewolfEnergyWave,
    /* 0x43 */ EntityWerewolfSpinAttackAfterImage,
    /* 0x44 */ EntityWerewolfDeathFlames,
    /* 0x45 */ EntityMinotaurDeathPuff,
};

// clang-format off
EInit g_EInitBreakable = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_BREAKABLE};
EInit g_EInitObtainable = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_OBTAINABLE};
EInit g_EInitParticle = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_PARTICLE};
EInit g_EInitSpawner = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_SPAWNER};
EInit g_EInitInteractable = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_INTERACTABLE};
EInit g_EInitWhiteDragonFlameBreath = {ANIMSET_DRA(2), 0x00, 0x00, PAL_NONE, ENEMY_WHITE_DRAGON_FLAME_BREATH};
EInit g_EInitUnused8018091C = {ANIMSET_OVL(5), 0x00, 0x24, PAL_NONE, ENEMY_COMMON};
EInit g_EInitUnused80180928 = {ANIMSET_DRA(2), 0x00, 0x48, PAL_NONE, ENEMY_LOCK_CAMERA_VARIANT};
EInit g_EInitUnused80180934 = {ANIMSET_DRA(3), 0x00, 0x48, PAL_NONE, ENEMY_UNK_5C};
EInit g_EInitUnkId13 = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_PARTICLE};
EInit g_EInitLockCamera = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitCommon = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitDamageNum = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitParanthropus = {ANIMSET_OVL(1), 0x01, 0x48, PAL_PARANTHROPUS, ENEMY_PARANTHROPUS};
EInit g_EInitParanthropusBoneHitbox = {ANIMSET_OVL(0), 0x00, 0x00, PAL_NONE, ENEMY_PARANTHROPUS_BONE_HITBOX};
EInit g_EInitParanthropusThrownBone = {ANIMSET_OVL(1), 0x36, 0x48, PAL_PARANTHROPUS, ENEMY_PARANTHROPUS_THROWN_BONE};
EInit g_EInitFleaRider = {ANIMSET_OVL(2), 0x00, 0x4B, PAL_FLEA_RIDER, ENEMY_FLEA_RIDER};
EInit g_EInitSpittleBone = {ANIMSET_OVL(3), 0x34, 0x4C, PAL_SPITTLE_BONE, ENEMY_SPITTLE_BONE};
EInit g_EInitSpittleBoneSpit = {ANIMSET_OVL(3), 0x40, 0x4C, PAL_SPITTLE_BONE, ENEMY_SPITTLE_BONE_SPIT};
EInit g_EInitFleaArmor = {ANIMSET_OVL(5), 0x01, 0x48, PAL_FLEA_MAN_ARMOR, ENEMY_FLEA_ARMOR};
EInit g_EInitFleaArmorAttackHitbox = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_FLEA_ARMOR_ATTACK_HITBOX};
EInit g_EInitFleaMan = {ANIMSET_OVL(5), 0x00, 0x48, PAL_FLEA_MAN_ARMOR, ENEMY_FLEA_MAN};
EInit g_EInitBlackPanther = {ANIMSET_OVL(4), 0x00, 0x4A, PAL_BLACK_PANTHER, ENEMY_BLACK_PANTHER};
EInit g_EInitMudman = {ANIMSET_OVL(6), 0x00, 0x4B, PAL_MUDMAN, ENEMY_MUDMAN};
EInit g_EInitMudmanAttackHitbox = {ANIMSET_OVL(0), 0x00, 0x00, PAL_NONE, ENEMY_MUDMAN_UNK_D7};
EInit g_EInitDarkOctopus = {ANIMSET_OVL(7), 0x01, 0x4C, PAL_DARK_OCTOPUS, ENEMY_DARK_OCTOPUS};
EInit g_EInitDarkOctopusUnk = {ANIMSET_OVL(7), 0x11, 0x4C, PAL_DARK_OCTOPUS, ENEMY_DARK_OCTOPUS_UNK_27};
EInit g_EInitCaveTroll = {ANIMSET_OVL(8), 0x00, 0x48, PAL_CAVE_TROLL, ENEMY_CAVE_TROLL};
EInit g_EInitCaveTrollUnk1 = {ANIMSET_OVL(8), 0x00, 0x48, PAL_CAVE_TROLL, ENEMY_CAVE_TROLL_UNK_9A};
EInit g_EInitCaveTrollUnk2 = {ANIMSET_OVL(8), 0x00, 0x48, PAL_CAVE_TROLL, ENEMY_CAVE_TROLL_UNK_9A};
EInit g_EInitGhostDancer = {ANIMSET_OVL(9), 0x00, 0x4C, PAL_GHOST_DANCER, ENEMY_GHOST_DANCER};
EInit g_EInitLossoth = {ANIMSET_OVL(10), 0x00, 0x50, PAL_LOSSOTH, ENEMY_LOSSOTH};
EInit g_EInitLossothEffects = {ANIMSET_OVL(10), 0x00, 0x50, PAL_LOSSOTH, ENEMY_INTERACTABLE};
EInit g_EInitLossothAttack = {ANIMSET_OVL(10), 0x00, 0x50, PAL_LOSSOTH, ENEMY_LOSSOTH_ATTACK};
EInit g_EInitBitterfly = {ANIMSET_OVL(11), 0x01, 0x48, PAL_BITTERFLY, ENEMY_BITTERFLY};
EInit g_EInitHammer = {ANIMSET_OVL(12), 0x02, 0x4C, PAL_HAMMER, ENEMY_HAMMER};
EInit g_EInitHammerWeapon = {ANIMSET_OVL(12), 0x12, 0x4C, PAL_HAMMER, ENEMY_HAMMER_WEAPON};
EInit g_EInitGurkha = {ANIMSET_OVL(12), 0x02, 0x4C, PAL_GURKHA, ENEMY_GURKHA};
EInit g_EInitGurkhaWeapon = {ANIMSET_OVL(12), 0x14, 0x4C, PAL_GURKHA, ENEMY_GURKHA_WEAPON};
EInit g_EInitBlade = {ANIMSET_OVL(12), 0x02, 0x4C, PAL_BLADE, ENEMY_BLADE};
EInit g_EInitBladeWeapon = {ANIMSET_OVL(12), 0x13, 0x4C, PAL_BLADE, ENEMY_BLADE_WEAPON};
EInit g_EInitOuijaTable = {ANIMSET_OVL(13), 0x00, 0x4B, PAL_OUIJA_TABLE, ENEMY_OUIJA_TABLE};
EInit g_EInitOuijaTableComponent = {ANIMSET_OVL(13), 0x00, 0x4B, PAL_OUIJA_TABLE, ENEMY_OUIJA_TABLE_COMPONENT};
EInit g_EInitSniperOfGoth = {ANIMSET_OVL(14), 0x00, 0x4C, PAL_SNIPER_OF_GOTH, ENEMY_SNIPER_OF_GOTH};
EInit g_EInitSniperOfGothArrowSingle = {ANIMSET_OVL(14), 0x11, 0x4C, PAL_SNIPER_OF_GOTH, ENEMY_SNIPER_OF_GOTH_ARROW_SINGLE};
EInit g_EInitSniperOfGothArrowFlurry = {ANIMSET_OVL(14), 0x3A, 0x4C, PAL_SNIPER_OF_GOTH, ENEMY_SNIPER_OF_GOTH_ARROW_FLURRY};
EInit g_EInitMinotaur = {ANIMSET_OVL(15), 0x01, 0x48, PAL_MINOTAUR, ENEMY_MINOTAURUS};
EInit g_EInitMinotaurAttackHitbox = {ANIMSET_OVL(15), 0x00, 0x48, PAL_MINOTAUR, ENEMY_MINOTAURUS_ATTACK_HITBOX};
EInit g_EInitMinotaurFireball = {ANIMSET_DRA(2), 0x01, 0x00, PAL_NONE, ENEMY_PARTICLE};
EInit g_EInitMinotaurSpitLiquid = {ANIMSET_DRA(2), 0x01, 0x00, PAL_NONE, ENEMY_MINOTAURUS_SPIT_LIQUID};
EInit g_EInitWerewolf = {ANIMSET_OVL(24), 0x01, 0x48, PAL_WEREWOLF, ENEMY_WEREWOLF_ARE};
EInit g_EInitWerewolfAttackHitbox = {ANIMSET_OVL(24), 0x00, 0x48, PAL_WEREWOLF, ENEMY_WEREWOLF_ARE_ATTACK_HITBOX};
EInit g_EInitWerewolfEnergyWave = {ANIMSET_OVL(24), 0x36, 0x48, PAL_WEREWOLF, ENEMY_WEREWOLF_ARE_UNK_D0};

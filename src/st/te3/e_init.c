// SPDX-License-Identifier: AGPL-3.0-or-later
#include "te3.h"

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
void EntityFrozenHalf(Entity* self);
void EntityFrozenHalfOrbitIcicle(Entity* self);
void EntityFrozenHalfThrownChunk(Entity* self);
void EntityFrozenHalfBlizzard(Entity* self);
void EntityFrozenHalfFallingIce(Entity* self);
void EntityFrozenHalfFrostMist(Entity* self);
void EntitySalemWitch(Entity* self);
void EntitySalemWitchGlow(Entity* self);
void EntitySalemWitchCurse(Entity* self);
void EntitySalemWitchTriboltLaunch(Entity* self);
void EntitySalemWitchTriboltProjectile(Entity* self);
void EntityAzaghal(Entity* self);
void EntityAzaghalSwordHitbox(Entity* self);
void EntityGremlin(Entity* self);
void EntityGremlinEffect(Entity* self);
void EntityGremlinFire(Entity* self);
void EntityHuntingGirl(Entity* self);
void EntityHuntingGirlAttack(Entity* self);
void EntitySwordLord(Entity* self);
void EntitySwordLordAttack(Entity* self);
void EntityVandalSword(Entity* self);
void EntityVandalSwordDeath(Entity* self);
void EntityVandalSwordHitbox(Entity* self);
void EntitySalome(Entity* self);
void EntitySalomeEffects(Entity* self);
void EntitySalomeMagicOrb(Entity* self);
void EntitySalomeSkull(Entity* self);
void EntitySalomeCat(Entity* self);
void EntityCtulhu(Entity* self);
void EntityCtulhuFireball(Entity* self);
void EntityCtulhuIceShockwave(Entity* self);
void EntityCtulhuDeath(Entity* self);
void EntitySpellbook(Entity* self);
void func_us_801D2CE0(Entity* self);
void EntityMalachi(Entity* self);
void EnittyMalachiShooter(Entity* self);
void EntityMalachiBall(Entity* self);
void EntityMalachiBallWisp(Entity* self);
void func_us_801D35B8(Entity* self);
void EntityStoneSkull(Entity* self);
void EntityStoneSkull2(Entity* self);
void EntityHarpy(Entity* self);
void EntityHarpyDagger(Entity* self);
void EntityHarpyFlame(Entity* self);
void EntityHarpyKick(Entity* self);
void EntityHarpyFeather(Entity* self);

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
    /* 0x16 */ EntityFrozenHalf,
    /* 0x17 */ EntityFrozenHalfOrbitIcicle,
    /* 0x18 */ EntityFrozenHalfThrownChunk,
    /* 0x19 */ EntityFrozenHalfBlizzard,
    /* 0x1A */ EntityFrozenHalfFallingIce,
    /* 0x1B */ EntityFrozenHalfFrostMist,
    /* 0x1C */ EntitySalemWitch,
    /* 0x1D */ EntitySalemWitchGlow,
    /* 0x1E */ EntitySalemWitchCurse,
    /* 0x1F */ EntitySalemWitchTriboltLaunch,
    /* 0x20 */ EntitySalemWitchTriboltProjectile,
    /* 0x21 */ EntityAzaghal,
    /* 0x22 */ EntityAzaghalSwordHitbox,
    /* 0x23 */ EntityGremlin,
    /* 0x24 */ EntityGremlinEffect,
    /* 0x25 */ EntityGremlinFire,
    /* 0x26 */ EntityHuntingGirl,
    /* 0x27 */ EntityHuntingGirlAttack,
    /* 0x28 */ EntitySwordLord,
    /* 0x29 */ EntitySwordLordAttack,
    /* 0x2A */ EntityVandalSword,
    /* 0x2B */ EntityVandalSwordDeath,
    /* 0x2C */ EntityVandalSwordHitbox,
    /* 0x2D */ EntitySalome,
    /* 0x2E */ EntitySalomeEffects,
    /* 0x2F */ EntitySalomeMagicOrb,
    /* 0x30 */ EntitySalomeSkull,
    /* 0x31 */ EntitySalomeCat,
    /* 0x32 */ EntityCtulhu,
    /* 0x33 */ EntityCtulhuFireball,
    /* 0x34 */ EntityCtulhuIceShockwave,
    /* 0x35 */ EntityCtulhuDeath,
    /* 0x36 */ EntitySpellbook,
    /* 0x37 */ func_us_801D2CE0,
    /* 0x38 */ EntityMalachi,
    /* 0x39 */ EnittyMalachiShooter,
    /* 0x3A */ EntityMalachiBall,
    /* 0x3B */ EntityMalachiBallWisp,
    /* 0x3C */ func_us_801D35B8,
    /* 0x3D */ EntityStoneSkull,
    /* 0x3E */ EntityStoneSkull2,
    /* 0x3F */ EntityHarpy,
    /* 0x40 */ EntityHarpyDagger,
    /* 0x41 */ EntityHarpyFlame,
    /* 0x42 */ EntityHarpyKick,
    /* 0x43 */ EntityHarpyFeather,
};

// clang-format off
EInit g_EInitBreakable = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_BREAKABLE};
EInit g_EInitObtainable = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_OBTAINABLE};
EInit g_EInitParticle = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_PARTICLE};
EInit g_EInitSpawner = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_SPAWNER};
EInit g_EInitInteractable = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_INTERACTABLE};
EInit g_EInitWhiteDragonFlameBreath = {ANIMSET_DRA(2), 0x00, 0x00, PAL_NONE, ENEMY_WHITE_DRAGON_FLAME_BREATH};
EInit g_EInitUnused8018086C = {ANIMSET_OVL(5), 0x00, 0x24, PAL_NONE, ENEMY_COMMON};
EInit g_EInitUnused80180878 = {ANIMSET_DRA(2), 0x00, 0x48, PAL_NONE, ENEMY_LOCK_CAMERA_VARIANT};
EInit g_EInitUnused80180884 = {ANIMSET_DRA(3), 0x00, 0x48, PAL_NONE, ENEMY_UNK_5C};
EInit g_EInitUnkId13 = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_PARTICLE};
EInit g_EInitLockCamera = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitCommon = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitDamageNum = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitFrozenHalf = {ANIMSET_OVL(1), 0x01, 0x48, PAL_FROZEN_HALF, ENEMY_FROZEN_HALF};
EInit g_EInitFrozenHalfOrbitIcicle = {ANIMSET_OVL(1), 0x18, 0x48, PAL_FROZEN_HALF, ENEMY_FROZEN_HALF_ORBIT_ICICLE};
EInit g_EInitFrozenHalfThrownChunk = {ANIMSET_OVL(1), 0x1E, 0x48, PAL_FROZEN_HALF, ENEMY_FROZEN_HALF_THROWN_CHUNK};
EInit g_EInitFrozenHalfBlizzard = {ANIMSET_OVL(1), 0x17, 0x48, PAL_FROZEN_HALF, ENEMY_INTERACTABLE};
EInit g_EInitFrozenHalfFallingIce = {ANIMSET_OVL(1), 0x1C, 0x48, PAL_FROZEN_HALF, ENEMY_FROZEN_HALF_FALLING_ICE};
EInit g_EInitSalemWitch = {ANIMSET_OVL(3), 0x01, 0x48, PAL_SALEM_WITCH, ENEMY_SALEM_WITCH};
EInit g_EInitSalemWitchCurse = {ANIMSET_OVL(3), 0x00, 0x48, PAL_SALEM_WITCH, ENEMY_SALEM_WITCH_CURSE};
EInit g_EInitSalemWitchTribolt = {ANIMSET_OVL(2), 0x00, 0x5C, PAL_SALEM_TRIBOLT, ENEMY_SALEM_WITCH_TRIBOLT};
EInit g_EInitAzaghal = {ANIMSET_OVL(0), 0x00, 0x00, PAL_NONE, ENEMY_AZAGHAL};
EInit g_EInitGremlin = {ANIMSET_OVL(6), 0x00, 0x48, PAL_GREMLIN, ENEMY_GREMLIN};
EInit g_EInitGremlinUnused = {ANIMSET_OVL(6), 0x00, 0x48, PAL_GREMLIN, ENEMY_INTERACTABLE};
EInit g_EInitGremlinFire = {ANIMSET_OVL(6), 0x00, 0x48, PAL_GREMLIN, ENEMY_GREMLIN_FIRE};
EInit g_EInitHuntingGirl = {ANIMSET_OVL(7), 0x00, 0x54, PAL_HUNTING_GIRL_INIT, ENEMY_HUNTING_GIRL};
EInit g_EInitSwordLord = {ANIMSET_OVL(8), 0x01, 0x50, PAL_SWORD_LORD, ENEMY_SWORD_LORD};
EInit g_EInitSwordLordAttack = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_SWORD_LORD_ATTACK};
EInit g_EInitVandalSword = {ANIMSET_OVL(8), 0x28, 0x50, PAL_SWORD_LORD, ENEMY_VANDAL_SWORD};
EInit g_EInitVandSwordDeath = {ANIMSET_OVL(8), 0x28, 0x50, PAL_SWORD_LORD, ENEMY_PARTICLE};
EInit g_EInitSalome = {ANIMSET_OVL(9), 0x00, 0x4C, PAL_SALOME, ENEMY_SALOME};
EInit g_EInitSalomeEffects = {ANIMSET_OVL(9), 0x00, 0x4C, PAL_SALOME, ENEMY_INTERACTABLE};
EInit g_EInitSalomeMagicOrb = {ANIMSET_OVL(9), 0x00, 0x4C, PAL_SALOME, ENEMY_SALOME_MAGIC_ORB};
EInit g_EInitSalomeSkull = {ANIMSET_OVL(9), 0x00, 0x4C, PAL_SALOME, ENEMY_SALOME_SKULL};
EInit g_EInitSalomeCat = {ANIMSET_OVL(9), 0x00, 0x4C, PAL_SALOME, ENEMY_SALOME_CAT};
EInit g_EInitCtulhu = {ANIMSET_OVL(10), 0x00, 0x48, PAL_CTULHU, ENEMY_CTULHU};
EInit g_EInitCtulhuFireball = {ANIMSET_OVL(10), 0x00, 0x48, PAL_CTULHU, ENEMY_CTULHU_FIREBALL};
EInit g_EInitCtulhuIceShockwave = {ANIMSET_OVL(10), 0x2C, 0x48, PAL_CTULHU, ENEMY_CTULHU_ICE_SHOCKWAVE};
EInit D_us_80180908 = {ANIMSET_OVL(2), 0x00, 0x54, PAL_SPELLBOOK_ATTACK, ENEMY_PARTICLE};
EInit g_EInitSpellbook = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_SPELLBOOK};
EInit D_us_80180920 = {ANIMSET_OVL(2), 0x00, 0x54, PAL_SPELLBOOK_ATTACK, ENEMY_SPELLBOOK_ATTACK};
EInit D_us_8018092C = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_MAGIC_TOME_LV8};
EInit D_us_80180938 = {ANIMSET_OVL(2), 0x00, 0x54, PAL_SPELLBOOK_ATTACK, ENEMY_MAGIC_TOME_LV8_ATTACK};
EInit g_EInitMagicTome = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_MAGIC_TOME};
EInit D_us_80180950 = {ANIMSET_OVL(2), 0x00, 0x54, PAL_SPELLBOOK_ATTACK, ENEMY_MAGIC_TOME_ATTACK};
EInit g_EInitMalachi = {ANIMSET_OVL(12), 0x00, 0x50, PAL_MALACHI, ENEMY_MALACHI};
EInit D_us_80180904 = {ANIMSET_OVL(12), 0x00, 0x50, PAL_MALACHI, ENEMY_MALACHI_SHOOTER};
EInit D_us_80180910 = {ANIMSET_OVL(12), 0x00, 0x50, PAL_MALACHI, ENEMY_MALACHI_BALL};
EInit g_EInitStoneSkull = {ANIMSET_OVL(13), 0x00, 0x48, PAL_STONE_SKULL, ENEMY_INTERACTABLE};
EInit g_EInitStoneSkull2 = {ANIMSET_OVL(14), 0x00, 0x49, PAL_STONE_SKULL_2, ENEMY_INTERACTABLE};
EInit g_EInitHarpy = {ANIMSET_OVL(15), 0x00, 0x4C, PAL_HARPY, ENEMY_HARPY};
EInit g_EInitHarpyDagger = {ANIMSET_OVL(15), 0x12, 0x4C, PAL_HARPY, ENEMY_HARPY_DAGGER};
EInit g_EInitHarpyFlame = {ANIMSET_OVL(15), 0x13, 0x4C, PAL_HARPY, ENEMY_HARPY_FLAME};
EInit g_EInitHarpyKick = {ANIMSET_OVL(15), 0x00, 0x4C, PAL_HARPY, ENEMY_HARPY_KICK};
EInit g_EInitHarpyFeather = {ANIMSET_OVL(15), 0x18, 0x4C, PAL_HARPY, ENEMY_PARTICLE};

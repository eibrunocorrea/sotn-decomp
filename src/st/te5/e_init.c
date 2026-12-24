// SPDX-License-Identifier: AGPL-3.0-or-later
#include "te5.h"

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
void EntityGorgon(Entity* self);
void EntityGorgonFront(Entity* self);
void EntityGorgonRear(Entity* self);
void EntityGorgonFoot(Entity* self);
void EntityGorgonHead(Entity* self);
void EntityGorgonSaddle(Entity* self);
void EntityGorgonTail(Entity* self);
void EntityGorgonAttack(Entity* self);
void EntityGorgonSnort(Entity* self);
void EntityPhantomSkull(Entity* self);
void EntityPhantomSkullTrail(Entity* self);
void EntityFlailGuard(Entity* self);
void EntityFlailGuardFlail(Entity* self);
void EntityWereskeleton(Entity* self);
void func_us_801CEA2C(Entity* self);
void func_us_801CE958(Entity* self);
void EntityFireDemon(Entity* self);
void EntityFireDemonPopoutEffect(Entity* self);
void EntityFireDemonFireball(Entity* self);
void EntityFireDemonFlames(Entity* self);
void func_us_801CD110(Entity* self);
void EntityFlyingZombie(Entity* self);
void EntityFlyingZombieTorso(Entity* self);
void EntityBloodDrips(Entity* self);
void EntityBloodSplatter(Entity* self);
void EntityLesserDemon(Entity* self);
void EntityLesserDemonSpit(Entity* self);
void EntityLesserDemonFireball(Entity* self);
void EntityLesserDemonDummy(Entity* self);
void EntityFireWarg(Entity* self);
void EntityFireWargWaveAttack(Entity* self);
void EntityUnkId2F(Entity* self);
void EntityUnkId30(Entity* self);
void EntityUnkId31(Entity* self);
void EntityExplosion3(Entity* self);
void EntityFireWargDeathBeams(Entity* self);
void EntityFrozenShade(Entity* self);
void EntityFrozenShadeCrystal(Entity* self);
void EntityFrozenShadeIcicle(Entity* self);
void EntityFrozenShadeIcicleUnk(Entity* self);
void EntityHippogryph(Entity* self);
void EntityHippogryphHitbox(Entity* self);
void EntityFireDamageHitbox(Entity* self);
void EntityHippogryphEgg(Entity* self);
void func_us_801A3E78(Entity* self);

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
    /* 0x16 */ EntityGorgon,
    /* 0x17 */ EntityGorgonFront,
    /* 0x18 */ EntityGorgonRear,
    /* 0x19 */ EntityGorgonFoot,
    /* 0x1A */ EntityGorgonHead,
    /* 0x1B */ EntityGorgonSaddle,
    /* 0x1C */ EntityGorgonTail,
    /* 0x1D */ EntityGorgonAttack,
    /* 0x1E */ EntityGorgonSnort,
    /* 0x1F */ EntityPhantomSkull,
    /* 0x20 */ EntityPhantomSkullTrail,
    /* 0x21 */ EntityFlailGuard,
    /* 0x22 */ EntityFlailGuardFlail,
    /* 0x23 */ EntityWereskeleton,
    /* 0x24 */ func_us_801CEA2C,
    /* 0x25 */ func_us_801CE958,
    /* 0x26 */ EntityFireDemon,
    /* 0x27 */ EntityFireDemonPopoutEffect,
    /* 0x28 */ EntityFireDemonFireball,
    /* 0x29 */ EntityFireDemonFlames,
    /* 0x2A */ func_us_801CD110,
    /* 0x2B */ EntityFlyingZombie,
    /* 0x2C */ EntityFlyingZombieTorso,
    /* 0x2D */ EntityBloodDrips,
    /* 0x2E */ EntityBloodSplatter,
    /* 0x2F */ EntityLesserDemon,
    /* 0x30 */ EntityLesserDemonSpit,
    /* 0x31 */ EntityLesserDemonFireball,
    /* 0x32 */ EntityLesserDemonDummy,
    /* 0x33 */ EntityFireWarg,
    /* 0x34 */ EntityFireWargWaveAttack,
    /* 0x35 */ EntityUnkId2F,
    /* 0x36 */ EntityUnkId30,
    /* 0x37 */ EntityUnkId31,
    /* 0x38 */ EntityExplosion3,
    /* 0x39 */ EntityFireWargDeathBeams,
    /* 0x3A */ EntityFrozenShade,
    /* 0x3B */ EntityFrozenShadeCrystal,
    /* 0x3C */ EntityFrozenShadeIcicle,
    /* 0x3D */ EntityFrozenShadeIcicleUnk,
    /* 0x3E */ EntityHippogryph,
    /* 0x3F */ EntityHippogryphHitbox,
    /* 0x40 */ EntityFireDamageHitbox,
    /* 0x41 */ EntityHippogryphEgg,
    /* 0x42 */ func_us_801A3E78,
};

// clang-format off
EInit g_EInitBreakable = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_BREAKABLE};
EInit g_EInitObtainable = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_OBTAINABLE};
EInit g_EInitParticle = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_PARTICLE};
EInit g_EInitSpawner = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_SPAWNER};
EInit g_EInitInteractable = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_INTERACTABLE};
EInit g_EInitWhiteDragonFlameBreath = {ANIMSET_DRA(2), 0x00, 0x00, PAL_NONE, ENEMY_WHITE_DRAGON_FLAME_BREATH};
EInit g_EInitUnused801807AC = {ANIMSET_OVL(5), 0x00, 0x24, PAL_NONE, ENEMY_COMMON};
EInit g_EInitUnused801807B8 = {ANIMSET_DRA(2), 0x00, 0x48, PAL_NONE, ENEMY_LOCK_CAMERA_VARIANT};
EInit g_EInitUnused801807C4 = {ANIMSET_DRA(3), 0x00, 0x48, PAL_NONE, ENEMY_UNK_5C};
EInit g_EInitUnkId13 = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_PARTICLE};
EInit g_EInitLockCamera = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitCommon = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitDamageNum = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitGorgon = {ANIMSET_OVL(1), 0x00, 0x48, PAL_GORGON, ENEMY_GORGON};
EInit g_EInitGorgonHead = {ANIMSET_OVL(1), 0x00, 0x48, PAL_GORGON, ENEMY_GORGON_HEAD};
EInit g_EInitGorgonAttack = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_GORGON_ATTACK};
EInit g_EInitPhantomSkull = {ANIMSET_OVL(2), 0x12, 0x4A, PAL_FLAIL_GUARD, ENEMY_PHANTOM_SKULL};
EInit g_EInitPhantomSkullTrail = {ANIMSET_OVL(2), 0x12, 0x4A, PAL_FLAIL_GUARD, ENEMY_PARTICLE};
EInit g_EInitFlailGuard = {ANIMSET_OVL(2), 0x01, 0x4A, PAL_FLAIL_GUARD, ENEMY_FLAIL_GUARD};
EInit g_EInitFlailGuardFlail = {ANIMSET_OVL(2), 0x11, 0x4A, PAL_FLAIL_GUARD, ENEMY_FLAIL_GUARD_FLAIL};
EInit g_EInitWereskeleton = {ANIMSET_OVL(3), 0x01, 0x49, PAL_WERESKELETON, ENEMY_WERESKELETON};
EInit D_us_80180A88 = {ANIMSET_OVL(3), 0x00, 0x49, PAL_WERESKELETON, ENEMY_WERESKELETON_BONE};
EInit D_us_8018086C = {ANIMSET_OVL(4), 0x09, 0x50, PAL_BAT, ENEMY_BAT};
EInit g_EInitFireDemon = {ANIMSET_OVL(5), 0x01, 0x4C, PAL_FIRE_DEMON, ENEMY_FIRE_DEMON};
EInit g_EInitFireDemonFireball = {ANIMSET_DRA(2), 0x01, 0x00, PAL_NONE, ENEMY_FIRE_DEMON_FIREBALL};
EInit g_EInitFlyingZombie = {ANIMSET_OVL(6), 0x01, 0x49, PAL_FLYING_ZOMBIE, ENEMY_FLYING_ZOMBIE_2};
EInit g_EInitFlyingZombieTorso = {ANIMSET_OVL(6), 0x00, 0x49, PAL_FLYING_ZOMBIE, ENEMY_FLYING_ZOMBIE_1};
EInit g_EInitBloodyZombie = {ANIMSET_OVL(9), 0x01, 0x4A, PAL_BLOODY_ZOMBIE, ENEMY_BLOODY_ZOMBIE};
EInit g_EInitLesserDemon = {ANIMSET_OVL(7), 0x01, 0x4C, PAL_LESSER_DEMON, ENEMY_LESSER_DEMON};
EInit g_EInitLesserDemonSpit = {ANIMSET_OVL(7), 0x19, 0x4C, PAL_LESSER_DEMON, ENEMY_LESSER_DEMON_SPIT};
EInit g_EInitLesserDemonFireball = {ANIMSET_DRA(9), 0x01, 0x00, PAL_FLAG(PAL_UNK_1B0), ENEMY_LESSER_DEMON_FIREBALL};
EInit g_EInitLesserDemonDummy = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_LESSER_DEMON_DUMMY};
EInit g_EInitFireWarg1 = {ANIMSET_OVL(8), 0x01, 0x50, PAL_FIRE_WARG, ENEMY_FIRE_WARG};
EInit g_EInitFireWarg2 = {ANIMSET_OVL(8), 0x01, 0x50, PAL_FIRE_WARG, ENEMY_WARG_RIDER};
EInit g_EInitFireWarg3 = {ANIMSET_DRA(0), 0x00, 0x50, PAL_FIRE_WARG, ENEMY_FIRE_WARG_UNK_96};
EInit g_EInitFrozenShade = {ANIMSET_OVL(9), 0x01, 0x4A, PAL_FROZEN_SHADE, ENEMY_FROZEN_SHADE};
EInit g_EInitFrozenShadeCrystal = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_INTERACTABLE};
EInit g_EInitFrozenShadeIcicle = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_FROZEN_SHADE_ICICLE};
EInit g_EInitHippogryph = {ANIMSET_OVL(10), 0x00, 0x54, PAL_HIPPOGRYPH, ENEMY_INTERACTABLE};
EInit g_EInitHippogryphEgg = {ANIMSET_OVL(10), 0x68, 0x54, PAL_HIPPOGRYPH, ENEMY_PARTICLE};

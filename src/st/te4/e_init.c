// SPDX-License-Identifier: AGPL-3.0-or-later
#include "te4.h"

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
void EntitySlogra(Entity* self);
void EntitySlograSpear(Entity* self);
void EntitySlograSpearProjectile(Entity* self);
void EntityGaibon(Entity* self);
void EntityGaibonLeg(Entity* self);
void EntitySmallGaibonProjectile(Entity* self);
void EntityLargeGaibonProjectile(Entity* self);
void func_us_801CD318(Entity* self);
void func_us_801CD9EC(Entity* self);
void func_us_801CCF6C(Entity* self);
void EntitySubWeaponContainer(Entity* self);
void EntitySubWpnContGlass(Entity* self);
void EntityFallingLiquid(Entity* self);
void EntityBubbles(Entity* self);
void EntitySubwpnInContainer(Entity* self);
void EntitySkullLord(Entity* self);
void EntitySkullLordOutline(Entity* self);
void EntitySkullLordEye(Entity* self);
void EntitySkullLordPieces(Entity* self);
void EntityLion(Entity* self);
void EntityLionAttack(Entity* self);
void EntityLionDeathParts(Entity* self);
void EntityTinMan(Entity* self);
void EntityTinManArm(Entity* self);
void EntityTinManProjectile(Entity* self);
void EntityTinManSmoke(Entity* self);
void EntityTinManDeathParts(Entity* self);
void EntityCrusherHead(Entity* self);
void EntityCrusherSpinningTeeth(Entity* self);
void EntityCrusher(Entity* self);
void EntityAkmodanII(Entity* self);
void func_us_801957C0(Entity* self);
void EntityAkmodanaAttackHitbox(Entity* self);
void func_us_80195A8C(Entity* self);
void func_us_80195D04(Entity* self);
void EntityAkmodanDeathEffect(Entity* self);
void EntityCloakedKnight(Entity* self);
void EntityCloakedKnightCloak(Entity* self);
void EntityCloakedKnightSword(Entity* self);
void EntityCloakedKnightAura(Entity* self);
void EntityDarkwingBat(Entity* self);
void EntityDarkwingBatPerch(Entity* self);
void EntityDarkwingBatWings(Entity* self);
void EntityDarkwingWindDust(Entity* self);
void EntityFadingFireball(Entity* self);
void EntityFishhead(Entity* self);
void EntityFishheadSpawner(Entity* self);
void EntityFishheadFireball(Entity* self);
void EntityFishheadParticles(Entity* self);
void EntityFishheadDeathParts(Entity* self);
void EntityFishheadFireBreath(Entity* self);
void EntityKarasuman(Entity* self);
void EntityKarasumanFeatherAttack(Entity* self);
void EntityKarasumanOrbAttack(Entity* self);
void EntityKarasumanRavenAttack(Entity* self);
void EntityKarasumanFeather(Entity* self);
void EntityImp(Entity* self);
void EntityImpSmoke(Entity* self);
void EntityBalloonPod(Entity* self);
void EntityBalloonPodSeed(Entity* self);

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
    /* 0x16 */ EntitySlogra,
    /* 0x17 */ EntitySlograSpear,
    /* 0x18 */ EntitySlograSpearProjectile,
    /* 0x19 */ EntityGaibon,
    /* 0x1A */ EntityGaibonLeg,
    /* 0x1B */ EntitySmallGaibonProjectile,
    /* 0x1C */ EntityLargeGaibonProjectile,
    /* 0x1D */ func_us_801CD318,
    /* 0x1E */ func_us_801CD9EC,
    /* 0x1F */ func_us_801CCF6C,
    /* 0x20 */ EntitySubWeaponContainer,
    /* 0x21 */ EntitySubWpnContGlass,
    /* 0x22 */ EntityFallingLiquid,
    /* 0x23 */ EntityBubbles,
    /* 0x24 */ EntitySubwpnInContainer,
    /* 0x25 */ EntitySkullLord,
    /* 0x26 */ EntitySkullLordOutline,
    /* 0x27 */ EntitySkullLordEye,
    /* 0x28 */ EntitySkullLordPieces,
    /* 0x29 */ EntityLion,
    /* 0x2A */ EntityLionAttack,
    /* 0x2B */ EntityLionDeathParts,
    /* 0x2C */ EntityTinMan,
    /* 0x2D */ EntityTinManArm,
    /* 0x2E */ EntityTinManProjectile,
    /* 0x2F */ EntityTinManSmoke,
    /* 0x30 */ EntityTinManDeathParts,
    /* 0x31 */ EntityCrusherHead,
    /* 0x32 */ EntityCrusherSpinningTeeth,
    /* 0x33 */ EntityCrusher,
    /* 0x34 */ EntityAkmodanII,
    /* 0x35 */ func_us_801957C0,
    /* 0x36 */ EntityAkmodanaAttackHitbox,
    /* 0x37 */ func_us_80195A8C,
    /* 0x38 */ func_us_80195D04,
    /* 0x39 */ EntityAkmodanDeathEffect,
    /* 0x3A */ EntityCloakedKnight,
    /* 0x3B */ EntityCloakedKnightCloak,
    /* 0x3C */ EntityCloakedKnightSword,
    /* 0x3D */ EntityCloakedKnightAura,
    /* 0x3E */ EntityDarkwingBat,
    /* 0x3F */ EntityDarkwingBatPerch,
    /* 0x40 */ EntityDarkwingBatWings,
    /* 0x41 */ EntityDarkwingWindDust,
    /* 0x42 */ EntityFadingFireball,
    /* 0x43 */ EntityFishhead,
    /* 0x44 */ EntityFishheadSpawner,
    /* 0x45 */ EntityFishheadFireball,
    /* 0x46 */ EntityFishheadParticles,
    /* 0x47 */ EntityFishheadDeathParts,
    /* 0x48 */ EntityFishheadFireBreath,
    /* 0x49 */ EntityKarasuman,
    /* 0x4A */ EntityKarasumanFeatherAttack,
    /* 0x4B */ EntityKarasumanOrbAttack,
    /* 0x4C */ EntityKarasumanRavenAttack,
    /* 0x4D */ EntityKarasumanFeather,
    /* 0x4E */ EntityImp,
    /* 0x4F */ EntityImpSmoke,
    /* 0x50 */ EntityBalloonPod,
    /* 0x51 */ EntityBalloonPodSeed,
};

// clang-format off
EInit g_EInitBreakable = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_BREAKABLE};
EInit g_EInitObtainable = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_OBTAINABLE};
EInit g_EInitParticle = {ANIMSET_DRA(3), 0x00, 0x00, PAL_NONE, ENEMY_PARTICLE};
EInit g_EInitSpawner = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_SPAWNER};
EInit g_EInitInteractable = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_INTERACTABLE};
EInit g_EInitWhiteDragonFlameBreath = {ANIMSET_DRA(2), 0x00, 0x00, PAL_NONE, ENEMY_WHITE_DRAGON_FLAME_BREATH};
EInit g_EInitUnused80180998 = {ANIMSET_OVL(5), 0x00, 0x24, PAL_NONE, ENEMY_COMMON};
EInit g_EInitUnused801809A4 = {ANIMSET_DRA(2), 0x00, 0x48, PAL_NONE, ENEMY_LOCK_CAMERA_VARIANT};
EInit g_EInitUnused801809B0 = {ANIMSET_DRA(3), 0x00, 0x48, PAL_NONE, ENEMY_UNK_5C};
EInit g_EInitUnkId13 = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_PARTICLE};
EInit g_EInitLockCamera = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitCommon = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitDamageNum = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_COMMON};
EInit g_EInitSlogra = {ANIMSET_OVL(1), 0x00, 0x48, PAL_SLOGRA, ENEMY_SLOGRA};
EInit g_EInitSlograSpear = {ANIMSET_OVL(1), 0x00, 0x48, PAL_SLOGRA, ENEMY_SLOGRA_SPEAR};
EInit g_EInitSlograProjectile = {ANIMSET_OVL(1), 0x00, 0x48, PAL_SLOGRA, ENEMY_SLOGRA_PROJECTILE};
EInit g_EInitGaibon = {ANIMSET_OVL(2), 0x00, 0x4C, PAL_GAIBON, ENEMY_GAIBON};
EInit g_EInitGaibonProjectile = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_GAIBON_PROJECTILE};
EInit g_EInitGaibonLargeProjectile = {ANIMSET_DRA(0), 0x00, 0x00, PAL_NONE, ENEMY_GAIBON_LARGE_PROJECTILE};
EInit g_EInitEctoplasm = {ANIMSET_OVL(3), 0x00, 0x4A, PAL_ECTOPLASM, ENEMY_INTERACTABLE};
EInit g_EInitSubwpnCloche = {ANIMSET_OVL(4), 0x00, 0x48, PAL_SUBWPN_CONTAINER, ENEMY_INTERACTABLE};
EInit g_EInitSubwpnClochePieces = {ANIMSET_OVL(4), 0x00, 0x48, PAL_SUBWPN_CONTAINER, ENEMY_PARTICLE};
EInit g_EInitSkullLord = {ANIMSET_OVL(5), 0x01, 0x4C, PAL_SKULL_LORD, ENEMY_SKULL_LORD};
EInit g_EInitSkullLordEffects = {ANIMSET_OVL(5), 0x01, 0x4C, PAL_SKULL_LORD, ENEMY_INTERACTABLE};
EInit g_EInitLion = {ANIMSET_OVL(6), 0x01, 0x50, PAL_LION, ENEMY_LION};
EInit g_EInitLionAttack = {ANIMSET_OVL(0), 0x00, 0x00, PAL_NONE, ENEMY_LION_ATTACK};
EInit g_EInitLionDeathParts = {ANIMSET_OVL(6), 0x00, 0x50, PAL_LION, ENEMY_PARTICLE};
EInit g_EInitTinman = {ANIMSET_OVL(7), 0x01, 0x50, PAL_TINMAN, ENEMY_TIN_MAN};
EInit g_EInitTinManArm = {ANIMSET_OVL(7), 0x05, 0x50, PAL_TINMAN, ENEMY_TIN_MAN_ARM};
EInit g_EInitTinManProjectile = {ANIMSET_OVL(7), 0x00, 0x50, PAL_TINMAN, ENEMY_TIN_MAN_PROJECTILE};
EInit g_EInitTinManDecoration = {ANIMSET_OVL(7), 0x00, 0x50, PAL_TINMAN, ENEMY_PARTICLE};
EInit g_EInitCrusher = {ANIMSET_OVL(9), 0x01, 0x51, PAL_CRUSHER, ENEMY_INTERACTABLE};
EInit g_EInitAkmodanII = {ANIMSET_OVL(8), 0x01, 0x48, PAL_AKMODAN_II, ENEMY_AKMODAN_II};
EInit D_us_80180444 = {ANIMSET_OVL(8), 0x00, 0x48, PAL_AKMODAN_II, ENEMY_AKMODAN_II_UNK_10C};
EInit D_us_80180450 = {ANIMSET_OVL(10), 0x01, 0x4E, PAL_CC_YELLOW_EFFECT, ENEMY_AKMODAN_II_UNK_10D};
EInit g_EInitCloakedKnight = {ANIMSET_OVL(11), 0x01, 0x48, PAL_CLOAKED_KNIGHT, ENEMY_CLOAKED_KNIGHT};
EInit g_EInitCloakedKnightAura = {ANIMSET_OVL(11), 0x01, 0x48, PAL_CLOAKED_KNIGHT, ENEMY_PARTICLE};
EInit g_EInitCloakedKnightSword = {ANIMSET_OVL(11), 0x01, 0x48, PAL_CLOAKED_KNIGHT, ENEMY_CLOAKED_KNIGHT_SWORD};
EInit g_EInitDarkwingBat = {ANIMSET_OVL(12), 0x01, 0x48, PAL_DARKWING_BAT, ENEMY_DARKWING_BAT};
EInit g_EInitDarkwingBat2 = {ANIMSET_OVL(12), 0x00, 0x48, PAL_DARKWING_BAT, ENEMY_INTERACTABLE};
EInit g_EInitFishhead = {ANIMSET_OVL(13), 0x01, 0x4C, PAL_FISHHEAD, ENEMY_FISHHEAD};
EInit g_EInitFishheadSpawner = {ANIMSET_OVL(13), 0x13, 0x4C, PAL_FISHHEAD, ENEMY_INTERACTABLE};
EInit g_EInitFishheadFireball = {ANIMSET_OVL(13), 0x00, 0x4C, PAL_FISHHEAD, ENEMY_FISHHEAD_FIREBALL};
EInit g_EInitFishheadPieces = {ANIMSET_OVL(13), 0x00, 0x4C, PAL_FISHHEAD, ENEMY_PARTICLE};
EInit g_EInitFishheadFireBreath = {ANIMSET_OVL(13), 0x00, 0x4C, PAL_FISHHEAD, ENEMY_FISHHEAD_FIRE_BREATH};
EInit g_EInitKarasuman = {ANIMSET_OVL(15), 0x00, 0x50, PAL_KARASUMAN, ENEMY_KARASUMAN};
EInit g_EInitKarasumanFeatherAttack = {ANIMSET_OVL(15), 0x3B, 0x50, PAL_KARASUMAN, ENEMY_KARASUMAN_FEATHER_ATTACK};
EInit g_EInitKarasumanOrbAttack = {ANIMSET_OVL(15), 0x00, 0x50, PAL_KARASUMAN, ENEMY_KARASUMAN_ORB_ATTACK};
EInit g_EInitKarasumanRavenAttack = {ANIMSET_OVL(15), 0x00, 0x50, PAL_KARASUMAN, ENEMY_KARASUMAN_RAVEN_ATTACK};
EInit g_EInitKarasumanFeather = {ANIMSET_OVL(15), 0x3F, 0x50, PAL_KARASUMAN, ENEMY_PARTICLE};
EInit g_EInitImp = {ANIMSET_OVL(24), 0x01, 0x48, PAL_IMP, ENEMY_IMP};
EInit g_EInitImpSmoke = {ANIMSET_OVL(24), 0x01, 0x48, PAL_IMP, ENEMY_PARTICLE};
EInit g_EInitBalloonPod = {ANIMSET_OVL(24), 0x13, 0x48, PAL_IMP, ENEMY_IMP};
EInit g_EInitBalloonPodSeed = {ANIMSET_OVL(24), 0x2A, 0x48, PAL_IMP, ENEMY_BALLOON_POD_SEED};
// clang-format on

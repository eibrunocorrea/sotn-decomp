// SPDX-License-Identifier: AGPL-3.0-or-later
#ifndef TE4_H
#define TE4_H

// TE4 ships in the US disc but it was linked against the same early build of
// the game that MAD uses: same symbols, same struct layouts and same sfx IDs.
#include <version.h>
#define STAGE_IS_TE4
#undef VERSION
#define VERSION VER_BETA_MAD
#undef REGION
#define REGION REGION_JP
#include <stage.h>

// same hand item table as MAD, retail has 0xA9 entries
#define NUM_HAND_ITEMS 0xAD

// entity freeze flag, see st_update.h
extern s32 D_80096ED0_mad;

// state of the beta-style fade out in e_misc.h, defined in bss.c
extern s16 D_us_801D9480;
#define D_80199DE8 D_us_801D9480

extern EInit g_EInitBreakable;
extern EInit g_EInitObtainable;
extern EInit g_EInitParticle;
extern EInit g_EInitSpawner;
extern EInit g_EInitInteractable;
extern EInit g_EInitWhiteDragonFlameBreath;
extern EInit g_EInitUnused80180998;
extern EInit g_EInitUnused801809A4;
extern EInit g_EInitUnused801809B0;
extern EInit g_EInitUnkId13;
extern EInit g_EInitLockCamera;
extern EInit g_EInitCommon;
extern EInit g_EInitDamageNum;
extern EInit g_EInitSlogra;
extern EInit g_EInitSlograSpear;
extern EInit g_EInitSlograProjectile;
extern EInit g_EInitGaibon;
extern EInit g_EInitGaibonProjectile;
extern EInit g_EInitGaibonLargeProjectile;
extern EInit g_EInitEctoplasm;
extern EInit g_EInitSubwpnCloche;
extern EInit g_EInitSubwpnClochePieces;
extern EInit g_EInitSkullLord;
extern EInit g_EInitSkullLordEffects;
extern EInit g_EInitLion;
extern EInit g_EInitLionAttack;
extern EInit g_EInitLionDeathParts;
extern EInit g_EInitTinman;
extern EInit g_EInitTinManArm;
extern EInit g_EInitTinManProjectile;
extern EInit g_EInitTinManDecoration;
extern EInit g_EInitCrusher;
extern EInit g_EInitAkmodanII;
extern EInit D_us_80180444;
extern EInit D_us_80180450;
extern EInit g_EInitCloakedKnight;
extern EInit g_EInitCloakedKnightAura;
extern EInit g_EInitCloakedKnightSword;
extern EInit g_EInitDarkwingBat;
extern EInit g_EInitDarkwingBat2;
extern EInit g_EInitFishhead;
extern EInit g_EInitFishheadSpawner;
extern EInit g_EInitFishheadFireball;
extern EInit g_EInitFishheadPieces;
extern EInit g_EInitFishheadFireBreath;
extern EInit g_EInitKarasuman;
extern EInit g_EInitKarasumanFeatherAttack;
extern EInit g_EInitKarasumanOrbAttack;
extern EInit g_EInitKarasumanRavenAttack;
extern EInit g_EInitKarasumanFeather;
extern EInit g_EInitImp;
extern EInit g_EInitImpSmoke;
extern EInit g_EInitBalloonPod;
extern EInit g_EInitBalloonPodSeed;

enum Palettes {
    PAL_NONE = 0,
    PAL_SLOGRA = 0x200,
    PAL_GAIBON = 0x203,
    PAL_ECTOPLASM = 0x20B,
    PAL_SUBWPN_CONTAINER = 0x216,
    PAL_SKULL_LORD = 0x220,
    PAL_LION = 0x226,
    PAL_TINMAN = 0x22C,
    PAL_CRUSHER = 0x232,
    PAL_AKMODAN_II = 0x23A,
    PAL_CLOAKED_KNIGHT = 0x23B,
    PAL_DARKWING_BAT = 0x240,
    PAL_FISHHEAD = 0x248,
    PAL_KARASUMAN = 0x258,
    PAL_IMP = 0x25E,
    PAL_UNK_220 = 0x220,
    PAL_UNK_2E4 = 0x2E4,
    PAL_UNK_2EE = 0x2EE,
};

typedef enum EntityID {
    /* 0x00 */ E_NONE,
    /* 0x01 */ E_BREAKABLE,                // EntityBreakable
    /* 0x02 */ E_EXPLOSION,                // EntityExplosion
    /* 0x03 */ E_PRIZE_DROP,               // EntityPrizeDrop
    /* 0x04 */ E_DAMAGE_DISPLAY,           // EntityDamageDisplay
    /* 0x05 */ E_RED_DOOR,                 // EntityRedDoor
    /* 0x06 */ E_INTENSE_EXPLOSION,        // EntityIntenseExplosion
    /* 0x07 */ E_SOUL_STEAL_ORB,           // EntitySoulStealOrb
    /* 0x08 */ E_ROOM_FOREGROUND,          // EntityRoomForeground
    /* 0x09 */ E_STAGE_NAME_POPUP,         // EntityStageNamePopup
    /* 0x0A */ E_EQUIP_ITEM_DROP,          // EntityEquipItemDrop
    /* 0x0B */ E_RELIC_ORB,                // EntityRelicOrb
    /* 0x0C */ E_PERSISTENT_ITEM_DROP,     // EntityPersistentItemDrop
    /* 0x0D */ E_ENEMY_BLOOD,              // EntityEnemyBlood
    /* 0x0E */ E_DUMMY_0E,                 // EntityDummy
    /* 0x0F */ E_DUMMY_0F,                 // EntityDummy
    /* 0x10 */ E_DUMMY_10,                 // EntityDummy
    /* 0x11 */ E_BACKGROUND_BLOCK,         // EntityBackgroundBlock
    /* 0x12 */ E_LOCK_CAMERA,              // EntityLockCamera
    /* 0x13 */ E_UNK_ID13,                 // EntityUnkId13
    /* 0x14 */ E_EXPLOSION_VARIANTS,       // EntityExplosionVariants
    /* 0x15 */ E_GREY_PUFF,                // EntityGreyPuff
    /* 0x16 */ E_SLOGRA,                   // EntitySlogra
    /* 0x17 */ E_SLOGRA_SPEAR,             // EntitySlograSpear
    /* 0x18 */ E_SLOGRA_SPEAR_PROJECTILE,  // EntitySlograSpearProjectile
    /* 0x19 */ E_GAIBON,                   // EntityGaibon
    /* 0x1A */ E_GAIBON_LEG,               // EntityGaibonLeg
    /* 0x1B */ E_GAIBON_SMALL_FIREBALL,    // EntitySmallGaibonProjectile
    /* 0x1C */ E_GAIBON_BIG_FIREBALL,      // EntityLargeGaibonProjectile
    /* 0x1D */ E_ECTOPLASM,                // func_us_801CD318
    /* 0x1E */ E_ID_38,                    // func_us_801CD9EC
    /* 0x1F */ E_ID_39,                    // func_us_801CCF6C
    /* 0x20 */ E_SUBWPN_CONTAINER,         // EntitySubWeaponContainer
    /* 0x21 */ E_FALLING_GLASS,            // EntitySubWpnContGlass
    /* 0x22 */ E_FALLING_LIQUID,           // EntityFallingLiquid
    /* 0x23 */ E_LIQUID_BUBBLES,           // EntityBubbles
    /* 0x24 */ E_SUBWPN_IN_CONT,           // EntitySubwpnInContainer
    /* 0x25 */ E_SKULL_LORD,               // EntitySkullLord
    /* 0x26 */ E_SKULL_LORD_OUTLINE,       // EntitySkullLordOutline
    /* 0x27 */ E_SKULL_LORD_EYE,           // EntitySkullLordEye
    /* 0x28 */ E_SKULL_LORD_PIECES,        // EntitySkullLordPieces
    /* 0x29 */ E_LION,                     // EntityLion
    /* 0x2A */ E_LION_ATTACK,              // EntityLionAttack
    /* 0x2B */ E_LION_DEATH_PARTS,         // EntityLionDeathParts
    /* 0x2C */ E_TINMAN,                   // EntityTinMan
    /* 0x2D */ E_TINMAN_ARM,               // EntityTinManArm
    /* 0x2E */ E_TINMAN_PROJECTILE,        // EntityTinManProjectile
    /* 0x2F */ E_TINMAN_SMOKE,             // EntityTinManSmoke
    /* 0x30 */ E_TINMAN_DEATH_PARTS,       // EntityTinManDeathParts
    /* 0x31 */ E_CRUSHER_HEAD,             // EntityCrusherHead
    /* 0x32 */ E_CRUSHER_SPINNING_TEETH,   // EntityCrusherSpinningTeeth
    /* 0x33 */ E_CRUSHER,                  // EntityCrusher
    /* 0x34 */ E_AKMODAN_II,               // EntityAkmodanII
    /* 0x35 */ E_UNK_1A,                   // func_us_801957C0
    /* 0x36 */ E_AKMODAN_ATTACK_HITBOX,    // EntityAkmodanaAttackHitbox
    /* 0x37 */ E_UNK_1C,                   // func_us_80195A8C
    /* 0x38 */ E_UNK_1D,                   // func_us_80195D04
    /* 0x39 */ E_AKMODAN_DEATH_EFFECT,     // EntityAkmodanDeathEffect
    /* 0x3A */ E_CLOAKED_KNIGHT,           // EntityCloakedKnight
    /* 0x3B */ E_CLOAKED_KNIGHT_CLOAK,     // EntityCloakedKnightCloak
    /* 0x3C */ E_CLOAKED_KNIGHT_SWORD,     // EntityCloakedKnightSword
    /* 0x3D */ E_CLOAKED_KNIGHT_AURA,      // EntityCloakedKnightAura
    /* 0x3E */ E_DARKWING_BAT,             // EntityDarkwingBat
    /* 0x3F */ E_DARKWING_BAT_PERCH,       // EntityDarkwingBatPerch
    /* 0x40 */ E_BAT_WINGS,                // EntityDarkwingBatWings
    /* 0x41 */ E_DARKWING_WIND_DUST,       // EntityDarkwingWindDust
    /* 0x42 */ E_FADING_FIREBALL,          // EntityFadingFireball
    /* 0x43 */ E_FISHHEAD,                 // EntityFishhead
    /* 0x44 */ E_FISHHEAD_SPAWNER,         // EntityFishheadSpawner
    /* 0x45 */ E_FISHHEAD_FIREBALL,        // EntityFishheadFireball
    /* 0x46 */ E_FISHHEAD_PARTICLES,       // EntityFishheadParticles
    /* 0x47 */ E_FISHHEAD_DEATH_PARTS,     // EntityFishheadDeathParts
    /* 0x48 */ E_FISHHEAD_FIRE_BREATH,     // EntityFishheadFireBreath
    /* 0x49 */ E_KARASUMAN,                // EntityKarasuman
    /* 0x4A */ E_KARASUMAN_FEATHER_ATTACK, // EntityKarasumanFeatherAttack
    /* 0x4B */ E_KARASUMAN_ORB_ATTACK,     // EntityKarasumanOrbAttack
    /* 0x4C */ E_KARASUMAN_RAVEN_ATTACK,   // EntityKarasumanRavenAttack
    /* 0x4D */ E_KARASUMAN_FEATHER,        // EntityKarasumanFeather
    /* 0x4E */ E_IMP,                      // EntityImp
    /* 0x4F */ E_IMP_SMOKE,                // EntityImpSmoke
    /* 0x50 */ E_BALLOON_POD,              // EntityBalloonPod
    /* 0x51 */ E_BALLOON_POD_SEED,         // EntityBalloonPodSeed
    NUM_ENTITIES,
} EntityID;

#endif

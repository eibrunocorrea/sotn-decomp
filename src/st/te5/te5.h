// SPDX-License-Identifier: AGPL-3.0-or-later
#ifndef TE5_H
#define TE5_H

// TE5 ships in the US disc but it was linked against the same early build of
// the game that MAD uses: same symbols, same struct layouts and same sfx IDs.
#include <version.h>
#define STAGE_IS_TE5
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
extern s16 D_us_801DDCF8;
#define D_80199DE8 D_us_801DDCF8

extern EInit g_EInitInteractable;
extern EInit g_EInitWereskeleton;
extern EInit D_us_80180A88;
extern EInit g_EInitFrozenShade;
extern EInit g_EInitFrozenShadeCrystal;
extern EInit g_EInitFrozenShadeIcicle;
extern EInit g_EInitHippogryph;
extern EInit g_EInitHippogryphEgg;

enum Palettes {
    PAL_NONE = 0,
    PAL_FIREDEMON_15E = 0x15E,
    PAL_FIREDEMON_15F = 0x15F,
    PAL_GORGON = 0x200,
    PAL_FLAIL_GUARD = 0x20B,
    PAL_WERESKELETON = 0x20E,
    PAL_BAT = 0x210,
    PAL_FIRE_DEMON = 0x212,
    PAL_FLYING_ZOMBIE = 0x222,
    PAL_LESSER_DEMON = 0x224,
    PAL_FIRE_WARG = 0x22D,
    PAL_FROZEN_SHADE = 0x235,
    PAL_HIPPOGRYPH = 0x239,
    PAL_BLOODY_ZOMBIE = 0x2D6,
};

typedef enum EntityID {
    /* 0x00 */ E_NONE,
    /* 0x01 */ E_BREAKABLE,               // EntityBreakable
    /* 0x02 */ E_EXPLOSION,               // EntityExplosion
    /* 0x03 */ E_PRIZE_DROP,              // EntityPrizeDrop
    /* 0x04 */ E_DAMAGE_DISPLAY,          // EntityDamageDisplay
    /* 0x05 */ E_RED_DOOR,                // EntityRedDoor
    /* 0x06 */ E_INTENSE_EXPLOSION,       // EntityIntenseExplosion
    /* 0x07 */ E_SOUL_STEAL_ORB,          // EntitySoulStealOrb
    /* 0x08 */ E_ROOM_FOREGROUND,         // EntityRoomForeground
    /* 0x09 */ E_STAGE_NAME_POPUP,        // EntityStageNamePopup
    /* 0x0A */ E_EQUIP_ITEM_DROP,         // EntityEquipItemDrop
    /* 0x0B */ E_RELIC_ORB,               // EntityRelicOrb
    /* 0x0C */ E_PERSISTENT_ITEM_DROP,    // EntityPersistentItemDrop
    /* 0x0D */ E_ENEMY_BLOOD,             // EntityEnemyBlood
    /* 0x0E */ E_DUMMY_0E,                // EntityDummy
    /* 0x0F */ E_DUMMY_0F,                // EntityDummy
    /* 0x10 */ E_DUMMY_10,                // EntityDummy
    /* 0x11 */ E_BACKGROUND_BLOCK,        // EntityBackgroundBlock
    /* 0x12 */ E_LOCK_CAMERA,             // EntityLockCamera
    /* 0x13 */ E_UNK_ID13,                // EntityUnkId13
    /* 0x14 */ E_EXPLOSION_VARIANTS,      // EntityExplosionVariants
    /* 0x15 */ E_GREY_PUFF,               // EntityGreyPuff
    /* 0x16 */ E_GORGON,                  // EntityGorgon
    /* 0x17 */ E_GORGON_FRONT,            // EntityGorgonFront
    /* 0x18 */ E_GORGON_REAR,             // EntityGorgonRear
    /* 0x19 */ E_GORGON_FOOT,             // EntityGorgonFoot
    /* 0x1A */ E_GORGON_HEAD,             // EntityGorgonHead
    /* 0x1B */ E_GORGON_SADDLE,           // EntityGorgonSaddle
    /* 0x1C */ E_GORGON_TAIL,             // EntityGorgonTail
    /* 0x1D */ E_GORGON_ATTACK,           // EntityGorgonAttack
    /* 0x1E */ E_GORGON_SNORT,            // EntityGorgonSnort
    /* 0x1F */ E_PHANTOM_SKULL,           // EntityPhantomSkull
    /* 0x20 */ E_PHANTOM_SKULL_TRAIL,     // EntityPhantomSkullTrail
    /* 0x21 */ E_FLAIL_GUARD,             // EntityFlailGuard
    /* 0x22 */ E_FLAIL_GUARD_FLAIL,       // EntityFlailGuardFlail
    /* 0x23 */ E_WERESKELETON,            // EntityWereskeleton
    /* 0x24 */ E_ID_42,                   // func_us_801CEA2C
    /* 0x25 */ E_ID_43,                   // func_us_801CE958
    /* 0x26 */ E_FIRE_DEMON,              // EntityFireDemon
    /* 0x27 */ E_FD_POPOUT_EFFECT,        // EntityFireDemonPopoutEffect
    /* 0x28 */ E_FD_FIREBALL,             // EntityFireDemonFireball
    /* 0x29 */ E_FD_FLAMES,               // EntityFireDemonFlames
    /* 0x2A */ E_FD_BAT,                  // func_us_801CD110
    /* 0x2B */ E_FLYING_ZOMBIE,           // EntityFlyingZombie
    /* 0x2C */ E_FLYING_ZOMBIE_TORSO,     // EntityFlyingZombieTorso
    /* 0x2D */ E_BLOOD_DRIPS,             // EntityBloodDrips
    /* 0x2E */ E_BLOOD_SPLATTER,          // EntityBloodSplatter
    /* 0x2F */ E_LESSER_DEMON,            // EntityLesserDemon
    /* 0x30 */ E_LESSER_DEMON_SPIT,       // EntityLesserDemonSpit
    /* 0x31 */ E_LESSER_DEMON_FIREBALL,   // EntityLesserDemonFireball
    /* 0x32 */ E_LESSER_DEMON_DUMMY,      // EntityLesserDemonDummy
    /* 0x33 */ E_FIRE_WARG,               // EntityFireWarg
    /* 0x34 */ E_FIRE_WARG_ATTACK,        // EntityFireWargWaveAttack
    /* 0x35 */ E_ID_2F,                   // EntityUnkId2F
    /* 0x36 */ E_ID_30,                   // EntityUnkId30
    /* 0x37 */ E_ID_31,                   // EntityUnkId31
    /* 0x38 */ E_EXPLOSION_3,             // EntityExplosion3
    /* 0x39 */ E_FIRE_WARG_DEATH,         // EntityFireWargDeathBeams
    /* 0x3A */ E_FROZEN_SHADE,            // EntityFrozenShade
    /* 0x3B */ E_FROZEN_SHADE_CRYSTAL,    // EntityFrozenShadeCrystal
    /* 0x3C */ E_FROZEN_SHADE_ICICLE,     // EntityFrozenShadeIcicle
    /* 0x3D */ E_FROZEN_SHADE_ICICLE_UNK, // EntityFrozenShadeIcicleUnk
    /* 0x3E */ E_HIPPOGRYPH,              // EntityHippogryph
    /* 0x3F */ E_UNK_23,                  // EntityHippogryphHitbox
    /* 0x40 */ E_UNK_24,                  // EntityFireDamageHitbox
    /* 0x41 */ E_HIPPOGRYPH_EGG,          // EntityHippogryphEgg
    /* 0x42 */ E_UNK_26,                  // func_us_801A3E78
    NUM_ENTITIES,
} EntityID;

#endif

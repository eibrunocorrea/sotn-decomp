// SPDX-License-Identifier: AGPL-3.0-or-later
#ifndef TE3_H
#define TE3_H

// TE3 ships in the US disc but it was linked against the same early build of
// the game that MAD uses: same symbols, same struct layouts and same sfx IDs.
#include <version.h>
#define STAGE_IS_TE3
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
extern s16 D_us_801D5394;
#define D_80199DE8 D_us_801D5394

extern EInit g_EInitSpellbook;
extern EInit g_EInitMagicTome;
extern EInit D_us_80180908;
extern EInit D_us_80180920;
extern EInit D_us_80180938;
extern EInit D_us_80180950;

enum Palettes {
    PAL_NONE = 0,
    PAL_FROZEN_HALF = 0x200,
    PAL_SALEM_WITCH = 0x206,
    PAL_AZAGHAL_BODY_A = 0x208,
    PAL_AZAGHAL_BODY_B = 0x209,
    PAL_AZAGHAL_COMBO_A = 0x20A,
    PAL_AZAGHAL_COMBO_B = 0x20B,
    PAL_HUNTING_GIRL = 0x20E,
    PAL_HUNTING_GIRL_INIT = 0x20F,
    PAL_GREMLIN = 0x211,
    PAL_SWORD_LORD = 0x215,
    PAL_SALOME = 0x226,
    PAL_CTULHU = 0x231,
    PAL_MALACHI = 0x244,
    PAL_STONE_SKULL = 0x254,
    PAL_STONE_SKULL_2 = 0x255,
    PAL_HARPY = 0x256,
    PAL_SPELLBOOK = 0x25A,
    PAL_SPELLBOOK_ATTACK = 0x266,
    PAL_SALEM_TRIBOLT = 0x2EB,
    PAL_CTULHU_DEATH = 0x2EE,
};

typedef enum EntityID {
    /* 0x00 */ E_NONE,
    /* 0x01 */ E_BREAKABLE,                  // EntityBreakable
    /* 0x02 */ E_EXPLOSION,                  // EntityExplosion
    /* 0x03 */ E_PRIZE_DROP,                 // EntityPrizeDrop
    /* 0x04 */ E_DAMAGE_DISPLAY,             // EntityDamageDisplay
    /* 0x05 */ E_RED_DOOR,                   // EntityRedDoor
    /* 0x06 */ E_INTENSE_EXPLOSION,          // EntityIntenseExplosion
    /* 0x07 */ E_SOUL_STEAL_ORB,             // EntitySoulStealOrb
    /* 0x08 */ E_ROOM_FOREGROUND,            // EntityRoomForeground
    /* 0x09 */ E_STAGE_NAME_POPUP,           // EntityStageNamePopup
    /* 0x0A */ E_EQUIP_ITEM_DROP,            // EntityEquipItemDrop
    /* 0x0B */ E_RELIC_ORB,                  // EntityRelicOrb
    /* 0x0C */ E_PERSISTENT_ITEM_DROP,       // EntityPersistentItemDrop
    /* 0x0D */ E_ENEMY_BLOOD,                // EntityEnemyBlood
    /* 0x0E */ E_DUMMY_0E,                   // EntityDummy
    /* 0x0F */ E_DUMMY_0F,                   // EntityDummy
    /* 0x10 */ E_DUMMY_10,                   // EntityDummy
    /* 0x11 */ E_BACKGROUND_BLOCK,           // EntityBackgroundBlock
    /* 0x12 */ E_LOCK_CAMERA,                // EntityLockCamera
    /* 0x13 */ E_UNK_ID13,                   // EntityUnkId13
    /* 0x14 */ E_EXPLOSION_VARIANTS,         // EntityExplosionVariants
    /* 0x15 */ E_GREY_PUFF,                  // EntityGreyPuff
    /* 0x16 */ E_FROZEN_HALF,                // EntityFrozenHalf
    /* 0x17 */ E_FROZEN_HALF_ORBIT_ICICLE,   // EntityFrozenHalfOrbitIcicle
    /* 0x18 */ E_FROZEN_HALF_THROWN_CHUNK,   // EntityFrozenHalfThrownChunk
    /* 0x19 */ E_FROZEN_HALF_BLIZZARD,       // EntityFrozenHalfBlizzard
    /* 0x1A */ E_FROZEN_HALF_FALLING_ICE,    // EntityFrozenHalfFallingIce
    /* 0x1B */ E_FROZEN_HALF_FROST_MIST,     // EntityFrozenHalfFrostMist
    /* 0x1C */ E_SALEM_WITCH,                // EntitySalemWitch
    /* 0x1D */ E_SALEM_WITCH_GLOW,           // EntitySalemWitchGlow
    /* 0x1E */ E_SALEM_WITCH_CURSE,          // EntitySalemWitchCurse
    /* 0x1F */ E_SALEM_WITCH_TRIBOLT_LAUNCH, // EntitySalemWitchTriboltLaunch
                                             /* 0x20 */
    E_SALEM_WITCH_TRIBOLT_PROJECTILE,  // EntitySalemWitchTriboltProjectile
    /* 0x21 */ E_AZAGHAL,              // EntityAzaghal
    /* 0x22 */ E_AZAGHAL_SWORD_HITBOX, // EntityAzaghalSwordHitbox
    /* 0x23 */ E_GREMLIN,              // EntityGremlin
    /* 0x24 */ E_GREMLIN_EFFECT,       // EntityGremlinEffect
    /* 0x25 */ E_GREMLIN_FIRE,         // EntityGremlinFire
    /* 0x26 */ E_HUNTING_GIRL,         // EntityHuntingGirl
    /* 0x27 */ E_HUNTING_GIRL_ATTACK,  // EntityHuntingGirlAttack
    /* 0x28 */ E_SWORD_LORD,           // EntitySwordLord
    /* 0x29 */ E_SWORD_LORD_ATTACK,    // EntitySwordLordAttack
    /* 0x2A */ E_VANDAL_SWORD,         // EntityVandalSword
    /* 0x2B */ E_VANDAL_SWORD_DEATH,   // EntityVandalSwordDeath
    /* 0x2C */ E_VANDAL_SWORD_HITBOX,  // EntityVandalSwordHitbox
    /* 0x2D */ E_SALOME,               // EntitySalome
    /* 0x2E */ E_SALOME_EFFECTS,       // EntitySalomeEffects
    /* 0x2F */ E_SALOME_MAGIC_ORB,     // EntitySalomeMagicOrb
    /* 0x30 */ E_SALOME_SKULL,         // EntitySalomeSkull
    /* 0x31 */ E_SALOME_CAT,           // EntitySalomeCat
    /* 0x32 */ E_CTULHU,               // EntityCtulhu
    /* 0x33 */ E_CTULHU_FIREBALL,      // EntityCtulhuFireball
    /* 0x34 */ E_CTULHU_ICE_SHOCKWAVE, // EntityCtulhuIceShockwave
    /* 0x35 */ E_CTULHU_DEATH,         // EntityCtulhuDeath
    /* 0x36 */ E_SPELLBOOK,            // EntitySpellbook
    /* 0x37 */ E_ID_31,                // func_us_801D2CE0
    /* 0x38 */ E_MALACHI,              // EntityMalachi
    /* 0x39 */ E_MALACHI_SHOOTER,      // EnittyMalachiShooter
    /* 0x3A */ E_MALACHI_BALL,         // EntityMalachiBall
    /* 0x3B */ E_MALACHI_BALL_WISP,    // EntityMalachiBallWisp
    /* 0x3C */ E_ID_3E,                // func_us_801D35B8
    /* 0x3D */ E_STONE_SKULL,          // EntityStoneSkull
    /* 0x3E */ E_STONE_SKULL_2,        // EntityStoneSkull2
    /* 0x3F */ E_HARPY,                // EntityHarpy
    /* 0x40 */ E_HARPY_DAGGER,         // EntityHarpyDagger
    /* 0x41 */ E_HARPY_FLAME,          // EntityHarpyFlame
    /* 0x42 */ E_HARPY_KICK,           // EntityHarpyKick
    /* 0x43 */ E_HARPY_FEATHER,        // EntityHarpyFeather
    NUM_ENTITIES,
} EntityID;

#endif

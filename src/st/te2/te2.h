// SPDX-License-Identifier: AGPL-3.0-or-later
#ifndef TE2_H
#define TE2_H

// TE2 ships in the US disc but it was linked against the same early build of
// the game that MAD uses: same symbols, same struct layouts and same sfx IDs.
#include <version.h>
#define STAGE_IS_TE2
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
extern s16 D_us_801DEF44;
#define D_80199DE8 D_us_801DEF44

enum Palettes {
    PAL_NONE = 0,
    PAL_PARANTHROPUS = 0x200,
    PAL_FLEA_RIDER = 0x203,
    PAL_SPITTLE_BONE = 0x205,
    PAL_BLACK_PANTHER = 0x208,
    PAL_FLEA_MAN_ARMOR = 0x209,
    PAL_MUDMAN = 0x20C,
    PAL_DARK_OCTOPUS = 0x20E,
    PAL_CAVE_TROLL = 0x215,
    PAL_GHOST_DANCER = 0x216,
    PAL_LOSSOTH = 0x218,
    PAL_BITTERFLY = 0x225,
    PAL_BLADE = 0x22A,
    PAL_GURKHA = 0x22D,
    PAL_HAMMER = 0x230,
    PAL_OUIJA_TABLE = 0x233,
    PAL_SNIPER_OF_GOTH = 0x236,
    PAL_MINOTAUR = 0x23F,
    PAL_WEREWOLF = 0x247,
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
    /* 0x16 */ E_PARANTHROPUS,             // EntityParanthropus
    /* 0x17 */ E_PARANTHROPUS_BONE_HITBOX, // EntityParanthropusBoneHitbox
    /* 0x18 */ E_PARANTHROPUS_SKULL,       // EntityParanthropusSkull
    /* 0x19 */ E_PARANTHROPUS_THROWN_BONE, // EntityParanthropusThrownBone
    /* 0x1A */ E_FLEA_RIDER,               // EntityFleaRider
    /* 0x1B */ E_SPITTLEBONE,              // EntitySpittleBone
    /* 0x1C */ E_ROTATE_SPITTLEBONE,       // EntityRotateSpittlebone
    /* 0x1D */ E_SPITTLEBONE_SPIT,         // EntitySpittleBoneSpit
    /* 0x1E */ E_BLACK_PANTHER,            // EntityBlackPanther
    /* 0x1F */ E_FLEA_ARMOR,               // EntityFleaArmor
    /* 0x20 */ E_FLEA_ARMOR_ATTACK_HITBOX, // EntityFleaArmorAttackHitbox
    /* 0x21 */ E_FLEA_MAN,                 // EntityFleaMan
    /* 0x22 */ E_MUDMAN,                   // EntityMudman
    /* 0x23 */ E_MUDMAN_ATTACK_HITBOX,     // func_us_801D1298
    /* 0x24 */ E_DARK_OCTOPUS,             // func_us_801D511C
    /* 0x25 */ E_DARK_OCTOPUS_PART,        // func_us_801D58FC
    /* 0x26 */ E_DARK_OCTOPUS_UNK,         // func_us_801D5BA4
    /* 0x27 */ E_CAVE_TROLL,               // func_us_801D5E90
    /* 0x28 */ E_CAVE_TROLL_UNK1,          // func_us_801D68E0
    /* 0x29 */ E_CAVE_TROLL_UNK2,          // func_us_801D6B8C
    /* 0x2A */ E_GHOST_DANCER,             // EntityGhostDancer
    /* 0x2B */ E_LOSSOTH,                  // EntityLossoth
    /* 0x2C */ E_LOSSOTH_EFFECTS,          // EntityLossothEffects
    /* 0x2D */ E_LOSSOTH_FIREBALL,         // EntityLossothFireball
    /* 0x2E */ E_LOSSOTH_NAPALM,           // EntityLossothNapalmFlare
    /* 0x2F */ E_LOSSOTH_FLAMES,           // EntityLossothFlames
    /* 0x30 */ E_BITTERFLY,                // EntityBitterfly
    /* 0x31 */ E_HAMMER,                   // EntityHammer
    /* 0x32 */ E_GURKHA_BODY_PARTS,        // EntityGurkhaBodyParts
    /* 0x33 */ E_HAMMER_WEAPON,            // EntityHammerWeapon
    /* 0x34 */ E_GURKHA,                   // EntityGurkha
    /* 0x35 */ E_GURKHA_WEAPON,            // EntityGurkhaWeapon
    /* 0x36 */ E_BLADE,                    // EntityBlade
    /* 0x37 */ E_BLADE_WEAPON,             // EntityBladeWeapon
    /* 0x38 */ E_OUIJA_TABLE,              // EntityOuijaTable
    /* 0x39 */ E_OUIJA_TABLE_COMPONENT,    // EntityOuijaTableComponent
    /* 0x3A */ E_SNIPER_OF_GOTH,           // EntitySniperOfGoth
    /* 0x3B */ E_SNIPER_OF_GOTH_ARROW,     // EntitySniperOfGothArrow
    /* 0x3C */ E_MINOTAUR,                 // EntityMinotaur
    /* 0x3D */ E_MINOTAUR_ATTACK_HITBOX,   // EntityMinotaurAttackHitbox
    /* 0x3E */ E_MINOTAUR_FIREBALL,        // EntityMinotaurFireball
    /* 0x3F */ E_MINOTAUR_SPIT_LIQUID,     // EntityMinotaurSpitLiquid
    /* 0x40 */ E_WEREWOLF,                 // EntityWerewolf
    /* 0x41 */ E_WEREWOLF_ATTACK_HITBOX,   // EntityWerewolfAttackHitbox
    /* 0x42 */ E_WEREWOLF_ENERGY_WAVE,     // EntityWerewolfEnergyWave
    /* 0x43 */ E_WEREWOLF_AFTERIMAGE,      // EntityWerewolfSpinAttackAfterImage
    /* 0x44 */ E_WEREWOLF_DEATH_FLAMES,    // EntityWerewolfDeathFlames
    /* 0x45 */ E_MINOTAUR_DEATH_PUFF,      // EntityMinotaurDeathPuff
    NUM_ENTITIES,
} EntityID;

#endif

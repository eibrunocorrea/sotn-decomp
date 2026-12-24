// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #33. Used by weapons:
// Nunchaku
#include "weapon_private.h"
#include "gen/w_033_1.h"
#include "gen/w_033_2.h"
#define g_Animset w_033_1
#define g_Animset2 w_033_2

static u16 D_EB000_8017AA9C[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x0421, 0x18C6, 0x2D6B, 0x4210, 0x56B5, 0x6B5A, 0x7FFF, 0x7C42,
     0x1084, 0x10EB, 0x0173, 0x1218, 0x1EDF, 0x18DF, 0x13A4},
    {0x0000, 0x0840, 0x1040, 0x1840, 0x2040, 0x2840, 0x3040, 0x3840, 0x4040,
     0x4840, 0x5040, 0x5840, 0x6040, 0x6840, 0x7040, 0x7840},
    {0x0000, 0x0880, 0x1080, 0x1880, 0x2080, 0x2880, 0x3080, 0x3880, 0x4080,
     0x4880, 0x5080, 0x5880, 0x6080, 0x6880, 0x7080, 0x7880},
    {0x0000, 0x08C0, 0x10C0, 0x18C0, 0x20C0, 0x28C0, 0x30C0, 0x38C0, 0x40C0,
     0x48C0, 0x50C0, 0x58C0, 0x60C0, 0x68C0, 0x70C0, 0x78C0},
    {0x0000, 0x0900, 0x1100, 0x1900, 0x2100, 0x2900, 0x3100, 0x3900, 0x4100,
     0x4900, 0x5100, 0x5900, 0x6100, 0x6900, 0x7100, 0x7900},
};

static u16 D_EB000_8017AB3C[] = {
    0x0201, 0x0402, 0x0403, 0x0604, 0x0805, 0x0A06, 0x0407,
    0x0408, 0x1411, 0x1412, 0x1613, 0x1614, 0x1615, 0x1816,
    0x1817, 0x1818, 0x1819, 0x181A, 0xFFFF, 0x0000,
};

static u16 D_EB000_8017AB64[] = {
    0x0C09, 0x0E0A, 0x0E0B, 0x100C, 0x120D, 0x0E0E, 0x0E0F,
    0x0E10, 0x1A1B, 0x1A1C, 0x1C1D, 0x1E1E, 0x201F, 0x1820,
    0x1821, 0x1822, 0x1823, 0x1824, 0xFFFF, 0x0000,
};

static u16 D_EB000_8017AB8C[] = {
    0x2225, 0x2226, 0x2427, 0x2428, 0x2429, 0x182A, 0x182B, 0xFFFF,
};

static u16 D_EB000_8017AB9C[] = {
    0x262C, 0x262D, 0x282E, 0x282F, 0x2A30, 0x1831, 0x1836, 0xFFFF,
};

static u16 D_EB000_8017ABAC[] = {
    0x262C, 0x2C32, 0x2E33, 0x3034, 0x1835, 0x1836, 0xFFFF, 0x0000,
};

static s8 D_EB000_8017ABBC[] = {
    0,   0,   0,   0,   13,  -13, 10,  7,   16, -12, 13,  8,   29, -17, 11,
    7,   22,  -11, 20,  5,   17,  -11, 15,  5,  8,   6,   8,   8,  10,  5,
    13,  8,   21,  1,   12,  8,   15,  7,   20, 5,   -5,  -20, 4,  4,   21,
    -13, 22,  4,   -32, -31, 0,   0,   -12, -1, 4,   4,   8,   11, 15,  7,
    15,  19,  18,  7,   11,  17,  15,  4,   -7, -22, 4,   4,   21, -15, 21,
    6,   -18, -24, 4,   4,   13,  -15, 24,  7,  14,  -12, 19,  3,  15,  -2,
    18,  12,  24,  4,   15,  11,  12,  1,   15, 4,
};

static u16* D_EB000_8017AC20[] = {
    D_EB000_8017AB3C, D_EB000_8017AB3C, D_EB000_8017AB64, D_EB000_8017AB64,
    D_EB000_8017AB8C, D_EB000_8017AB9C, D_EB000_8017ABAC,
};

static WeaponAnimation D_EB000_8017AC3C[] = {
    {D_EB000_8017AC20, D_EB000_8017ABBC, 0, SFX_ANIME_SWORD_B, 0x8B, 4, 0},
};

static u16* g_WeaponCluts[] = {
    D_EB000_8017AA9C,
    D_EB000_8017AA9C,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    WeaponAnimation* anim;
    s8 animIndex;

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;
    animIndex = (self->params & 0x7fff) >> 8;
    anim = &D_EB000_8017AC3C[animIndex];

    if (PLAYER.ext.player.anim >= anim->frameStart &&
        PLAYER.ext.player.anim < (anim->frameStart + 7) && g_Player.unk46) {

        if (self->step == 0) {
            SetSpriteBank1(g_Animset);
            self->animSet = ANIMSET_OVL(0x10);
            self->palette = PAL_UNK_110;
            self->unk5A = 0x64;
            if (g_HandId != 0) {
                self->animSet += 2;
                self->palette += 0x18;
                self->unk5A += 2;
            }
            self->palette += anim->palette;
            self->flags = FLAG_UNK_20000 | FLAG_POS_PLAYER_LOCKED;
            self->zPriority = PLAYER.zPriority - 2;
            SetWeaponProperties(self, 0);
            self->step++;
        }

        self->ext.weapon.anim = PLAYER.ext.player.anim - anim->frameStart;
        if (PLAYER.poseTimer == 1 && PLAYER.pose == anim->soundFrame) {
            g_api.PlaySfx(anim->soundId);
        }

        if (PLAYER.pose == 12 && PLAYER.poseTimer == 1) {
            g_api.PlaySfx(anim->soundId);
            g_api.PlaySfx(SFX_WEAPON_SWISH_B);
        }
        if (g_api.UpdateUnarmedAnim(anim->frameProps, anim->frames) < 0) {
            DestroyEntity(self);
            return;
        }
    } else {
        DestroyEntity(self);
        return;
    }

    self->drawFlags = PLAYER.drawFlags;
    self->scaleY = PLAYER.scaleY;
    self->rotPivotY = PLAYER.rotPivotY;
}

s32 func_ptr_80170004(Entity* self) {}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 33; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

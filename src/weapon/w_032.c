// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #32. Used by weapons:
// Combat knife, Unknown#175
#include "weapon_private.h"
#include "gen/w_032_1.h"
#include "gen/w_032_2.h"
#define g_Animset w_032_1
#define g_Animset2 w_032_2
#include "sfx.h"

static u16 D_E4000_8017A704[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x0421, 0x1084, 0x18C6, 0x2108, 0x294A, 0x318C, 0x39CD, 0x7C42,
     0x1084, 0x10EB, 0x1D73, 0x1198, 0x1E1F, 0x18DF, 0x13A4},
    {0x0000, 0x0840, 0x1040, 0x1840, 0x2040, 0x2840, 0x3040, 0x3840, 0x4040,
     0x4840, 0x5040, 0x5840, 0x6040, 0x6840, 0x7040, 0x7840},
    {0x0000, 0x0880, 0x1080, 0x1880, 0x2080, 0x2880, 0x3080, 0x3880, 0x4080,
     0x4880, 0x5080, 0x5880, 0x6080, 0x6880, 0x7080, 0x7880},
    {0x0000, 0x08C0, 0x10C0, 0x18C0, 0x20C0, 0x28C0, 0x30C0, 0x38C0, 0x40C0,
     0x48C0, 0x50C0, 0x58C0, 0x60C0, 0x68C0, 0x70C0, 0x78C0},
    {0x0000, 0x0900, 0x1100, 0x1900, 0x2100, 0x2900, 0x3100, 0x3900, 0x4100,
     0x4900, 0x5100, 0x5900, 0x6100, 0x6900, 0x7100, 0x7900},
};

static u16 D_E4000_8017A7A4[] = {
    0x0201, 0x0402, 0x0603, 0x0605, 0x0603,
    0x0402, 0x3A04, 0x0806, 0xFFFF, 0x0000,
};

static u16 D_E4000_8017A7B8[] = {
    0x0A07, 0x0C09, 0x0E0A, 0x0E0B, 0x0E0A, 0x0C09, 0x3A08, 0xFFFF,
};

static u16 D_E4000_8017A7C8[] = {
    0x040C, 0x100D, 0x100E, 0x100D, 0x040C, 0xFFFF,
};

static u16 D_E4000_8017A7D4[] = {
    0x120F,
    0x1410,
    0x120F,
    0xFFFF,
};

static u16 D_E4000_8017A7DC[] = {
    0x1611, 0x1812, 0x1813, 0x1A14, 0x0815,
    0x0816, 0x0817, 0x0818, 0x0819, 0xFFFF,
};

static u16 D_E4000_8017A7F0[] = {
    0x1C1A, 0x1E1B, 0x1E1C, 0x201D, 0x081E,
    0x0823, 0x0824, 0x0825, 0x0826, 0xFFFF,
};

static u16 D_E4000_8017A804[] = {
    0x1C1A, 0x221F, 0x2420, 0x2621, 0x0822,
    0x0823, 0x0824, 0x0825, 0x0826, 0xFFFF,
};

static u16 D_E4000_8017A818[] = {
    0x2827, 0x2A28, 0x2A29, 0x2C2A, 0x082B, 0x082C, 0xFFFF, 0x0000,
};

static u16 D_E4000_8017A828[] = {
    0x2E2D, 0x302E, 0x302F, 0x3230, 0x0831, 0x0836, 0xFFFF, 0x0000,
};
static u16 D_E4000_8017A838[] = {
    0x2E2D, 0x3432, 0x3633, 0x3834, 0x0835, 0x0836, 0xFFFF, 0x0000,
};

static s8 D_E4000_8017A848[] = {
    0,   0,   0,   0,   12,  -16, 8,   9,   18,  -15, 13,  5,   21,  -13, 22,
    5,   -32, -31, 0,   0,   7,   1,   9,   9,   13,  3,   12,  6,   14,  4,
    22,  5,   23,  -12, 23,  8,   7,   -9,  11,  9,   20,  3,   14,  13,  -5,
    -16, 5,   4,   19,  -14, 24,  5,   24,  -12, 13,  3,   -15, 1,   6,   4,
    13,  3,   24,  5,   16,  5,   13,  3,   9,   13,  16,  9,   20,  21,  18,
    8,   12,  19,  13,  3,   -11, -17, 6,   4,   19,  -16, 22,  8,   22,  -14,
    14,  3,   -20, -19, 5,   4,   16,  -14, 23,  8,   18,  -12, 14,  3,   16,
    -1,  19,  13,  19,  -1,  19,  13,  12,  1,   15,  4,   16,  -12, 5,   4,
};

static u16* D_E4000_8017A8C0[] = {
    D_E4000_8017A7A4, D_E4000_8017A7A4, D_E4000_8017A7B8, D_E4000_8017A7B8,
    D_E4000_8017A7C8, D_E4000_8017A7D4, D_E4000_8017A7D4,
};

static u16* D_E4000_8017A8DC[] = {
    D_E4000_8017A7DC, D_E4000_8017A7DC, D_E4000_8017A7F0, D_E4000_8017A804,
    D_E4000_8017A818, D_E4000_8017A828, D_E4000_8017A828,
};

static WeaponAnimation D_E4000_8017A8F8[] = {
    {D_E4000_8017A8C0, D_E4000_8017A848, 0, SFX_WEAPON_SWISH_C, 0x7D, 1, 0},
    {D_E4000_8017A8DC, D_E4000_8017A848, 0, SFX_WEAPON_SWISH_B, 0x84, 2, 0},
};

static u16* g_WeaponCluts[] = {
    D_E4000_8017A704,
    D_E4000_8017A704,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    WeaponAnimation* anim;
    s16 animIndex;

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;
    animIndex = (self->params >> 8) & 0x7F;
    anim = &D_E4000_8017A8F8[animIndex];

    if ((PLAYER.ext.player.anim < anim->frameStart ||
         PLAYER.ext.player.anim >= (anim->frameStart + 7) ||
         g_Player.unk46 == 0) &&
        self->step != 2) {
        self->step = 2;
        self->ext.timer.t = 4;
        self->animCurFrame = 0;
        self->hitboxState = 0;
    }
    if (self->step == 0) {
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->palette = PAL_UNK_110;
        self->unk5A = 0x64;
        if (g_HandId) {
            self->palette += 0x18;
            self->animSet += 2;
            self->unk5A = 0x66;
        }
        self->palette += anim->palette;
        self->flags = FLAG_POS_PLAYER_LOCKED | FLAG_UNK_20000;
        if (self->params & 0x7F00) {
            self->zPriority = PLAYER.zPriority - 2;
        } else {
            self->zPriority = PLAYER.zPriority + 2;
        }
        SetWeaponProperties(self, 0);
        self->step++;
    }
    if (self->step == 2) {
        self->ext.weapon.lifetime--;
        if (!self->ext.weapon.lifetime) {
            DestroyEntity(self);
        }
    } else {
        self->ext.weapon.anim = PLAYER.ext.player.anim - anim->frameStart;
        if ((PLAYER.poseTimer == 1) && (PLAYER.pose == anim->soundFrame)) {
            g_api.PlaySfx(anim->soundId);
            if (anim->soundId == SFX_WEAPON_SWISH_B) {
                g_api.PlaySfx(SFX_VO_ALU_ATTACK_B);
            }
        }
        if (g_api.UpdateUnarmedAnim(anim->frameProps, anim->frames) < 0) {
            self->step = 2;
            self->ext.weapon.lifetime = 4;
            self->animCurFrame = 0;
            self->hitboxState = 0;
        }
        if (self->ext.weapon.anim < 4 && PLAYER.pose == 6) {
            self->hitboxState = 4;
        }
        self->drawFlags = PLAYER.drawFlags;
        self->scaleY = PLAYER.scaleY;
        self->rotPivotY = PLAYER.rotPivotY;
    }
}

s32 func_ptr_80170004(Entity* self) {}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 32; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

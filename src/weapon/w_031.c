// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #31. Used by weapons:
// Basilard, Unknown#174
#include "weapon_private.h"
#include "gen/w_031_1.h"
#include "gen/w_031_2.h"
#define g_Animset w_031_1
#define g_Animset2 w_031_2

static u16 D_DD000_8017A704[N_ARRAY_PAL][COLORS_PER_PAL] = {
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

static u16 D_DD000_8017A7A4[] = {
    0x0201, 0x0402, 0x0603, 0x0605, 0x0603,
    0x0402, 0x0804, 0x0A06, 0xFFFF, 0x0000,
};

static u16 D_DD000_8017A7B8[] = {
    0x0C07, 0x1009, 0x120A, 0x120B, 0x120A, 0x1009, 0x0E08, 0xFFFF,
};

static u16 D_DD000_8017A7C8[] = {
    0x140C, 0x160D, 0x160E, 0x160D, 0x140C, 0xFFFF,
};

static u16 D_DD000_8017A7D4[] = {
    0x180F,
    0x1A10,
    0x180F,
    0xFFFF,
};

static u16 D_DD000_8017A7DC[] = {
    0x1C11, 0x1E12, 0x1E13, 0x0A14, 0x0A15,
    0x0A16, 0x0A17, 0x0A18, 0x0819, 0xFFFF,
};

static u16 D_DD000_8017A7F0[] = {
    0x201A, 0x221B, 0x221C, 0x221D, 0x0A1E,
    0x0A23, 0x0A24, 0x0A25, 0x0A26, 0xFFFF,
};

static u16 D_DD000_8017A804[] = {
    0x201A, 0x241F, 0x2620, 0x2621, 0x0A22,
    0x0A23, 0x0A24, 0x0A25, 0x0A26, 0xFFFF,
};

static u16 D_DD000_8017A818[] = {
    0x2827, 0x2A28, 0x2A29, 0x2A2A, 0x0A2B, 0x0A2C, 0xFFFF, 0x0000,
};

static u16 D_DD000_8017A828[] = {
    0x2C2D, 0x2E2E, 0x2E2F, 0x2E30, 0x0A31, 0x0A36, 0xFFFF, 0x0000,
};

static u16 D_DD000_8017A838[] = {
    0x2C2D, 0x3032, 0x3233, 0x3434, 0x0A35, 0x0A36, 0xFFFF, 0x0000,
};

static s8 D_DD000_8017A848[] = {
    0,   0,   0,  0,  12,  -15, 8,  8,  17,  -15, 12, 5, 20, -13, 21, 4,
    16,  -12, 5,  4,  -32, -31, 0,  0,  6,   3,   8,  8, 8,  6,   5,  4,
    11,  3,   11, 5,  13,  4,   21, 4,  14,  -15, 14, 5, 21, -12, 21, 8,
    7,   -9,  11, 9,  19,  1,   12, 13, -9,  -15, 4,  4, 17, -14, 22, 4,
    -15, 1,   6,  4,  11,  3,   22, 4,  8,   11,  15, 7, 13, 18,  17, 5,
    -11, -17, 6,  4,  18,  -16, 21, 7,  -20, -19, 5,  4, 14, -14, 21, 7,
    15,  -2,  18, 12, 21,  0,   15, 11, 12,  1,   15, 4,
};

static u16* D_DD000_8017A8B4[] = {
    D_DD000_8017A7A4, D_DD000_8017A7A4, D_DD000_8017A7B8, D_DD000_8017A7B8,
    D_DD000_8017A7C8, D_DD000_8017A7D4, D_DD000_8017A7D4,
};

static u16* D_DD000_8017A8D0[] = {
    D_DD000_8017A7DC, D_DD000_8017A7DC, D_DD000_8017A7F0, D_DD000_8017A804,
    D_DD000_8017A818, D_DD000_8017A828, D_DD000_8017A838,
};

static WeaponAnimation D_DD000_8017A8EC[] = {
    {D_DD000_8017A8B4, D_DD000_8017A848, 0, SFX_WEAPON_SWISH_B, 0x6F, 2, 0},
    {D_DD000_8017A8D0, D_DD000_8017A848, 0, SFX_WEAPON_SWISH_B, 0x76, 3, 0},
};

static u16* g_WeaponCluts[] = {
    D_DD000_8017A704,
    D_DD000_8017A704,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    WeaponAnimation* anim;
    s16 animIndex;

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;
    animIndex = (self->params & 0x7fff) >> 8;
    anim = &D_DD000_8017A8EC[animIndex];

    if ((PLAYER.ext.player.anim >= anim->frameStart) &&
        (PLAYER.ext.player.anim < (anim->frameStart + 7)) &&
        g_Player.unk46 != 0) {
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
            self->flags = FLAG_POS_PLAYER_LOCKED | FLAG_UNK_20000;

            if (self->params & 0x7F00) {
                self->zPriority = PLAYER.zPriority - 2;
            } else {
                self->zPriority = PLAYER.zPriority + 2;
            }
            SetWeaponProperties(self, 0);
            self->step++;
        }

        self->ext.weapon.anim = PLAYER.ext.player.anim - anim->frameStart;
        if (PLAYER.poseTimer == 1 && PLAYER.pose == anim->soundFrame) {
            g_api.PlaySfx(anim->soundId);
        }

        if (g_api.UpdateUnarmedAnim(anim->frameProps, anim->frames) < 0) {
            DestroyEntity(self);
            return;
        }
    } else {
        DestroyEntity(self);
        return;
    }

    if (self->ext.weapon.anim < 2 && PLAYER.pose == 6) {
        self->hitboxState = 4;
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

int GetWeaponId(void) { return 31; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

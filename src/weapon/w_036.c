// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #36. Used by weapons:
// Takemitsu
#include "weapon_private.h"
#include "gen/w_036_1.h"
#include "gen/w_036_2.h"
#define g_Animset w_036_1
#define g_Animset2 w_036_2

static u16 D_100000_8017A404[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x1084, 0x048B, 0x10B2, 0x20F9, 0x0DB6, 0x1573, 0x2D6B, 0x4E73,
     0x6B5A, 0x10EB, 0x0173, 0x1218, 0x1E9F, 0x4B5F, 0x012E},
    {0x0000, 0x0840, 0x1040, 0x1840, 0x2040, 0x2840, 0x3040, 0x3840, 0x4040,
     0x4840, 0x5040, 0x5840, 0x6040, 0x6840, 0x7040, 0x7840},
    {0x0000, 0x0880, 0x1080, 0x1880, 0x2080, 0x2880, 0x3080, 0x3880, 0x4080,
     0x4880, 0x5080, 0x5880, 0x6080, 0x6880, 0x7080, 0x7880},
    {0x0000, 0x08C0, 0x10C0, 0x18C0, 0x20C0, 0x28C0, 0x30C0, 0x38C0, 0x40C0,
     0x48C0, 0x50C0, 0x58C0, 0x60C0, 0x68C0, 0x70C0, 0x78C0},
    {0x0000, 0x0900, 0x1100, 0x1900, 0x2100, 0x2900, 0x3100, 0x3900, 0x4100,
     0x4900, 0x5100, 0x5900, 0x6100, 0x6900, 0x7100, 0x7900},
};

static u16 D_100000_8017A4A4[] = {
    0x0201, 0x0402, 0x0603, 0x0804, 0x0805,
    0x0806, 0x0807, 0x0808, 0x0809, 0xFFFF,
};

static u16 D_100000_8017A4B8[] = {
    0x0A0A, 0x0C0B, 0x0E0C, 0x080D, 0x080E,
    0x080F, 0x0810, 0x0811, 0x0812, 0xFFFF,
};

static u16 D_100000_8017A4CC[] = {
    0x1013, 0x1214, 0x1415, 0x0816, 0x0817, 0x0818, 0xFFFF, 0x0000,
};

static u16 D_100000_8017A4DC[] = {
    0x1619, 0x181A, 0x1A1B, 0x081C, 0x081D, 0x081E, 0xFFFF, 0x0000,
};

static s8 D_100000_8017A4EC[] = {
    0,  0, 0,   0,   5, -23, 7,  4,   25, -20, 22, 10,  27, -13,
    22, 3, -32, -31, 0, 0,   -3, -7,  6,  4,   17, -5,  22, 10,
    20, 3, 22,  3,   1, -25, 6,  4,   23, -23, 22, 10,  25, -15,
    22, 3, -7,  -27, 6, 4,   19, -22, 22, 10,  22, -14, 22, 3,
};

static u16* D_100000_8017A524[] = {
    D_100000_8017A4A4, D_100000_8017A4A4, D_100000_8017A4B8, D_100000_8017A4B8,
    D_100000_8017A4CC, D_100000_8017A4DC, D_100000_8017A4DC,
};

static WeaponAnimation D_100000_8017A540[] = {
    {D_100000_8017A524, D_100000_8017A4EC, 0, SFX_WEAPON_SWISH_B, 0xA0, 4, 0},
};

static u16* g_WeaponCluts[] = {
    D_100000_8017A404,
    D_100000_8017A404,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    WeaponAnimation* anim;
    s8 animIndex;

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;
    animIndex = (self->params >> 8) & 0x7f;
    anim = &D_100000_8017A540[animIndex];
    if (PLAYER.ext.weapon.anim < anim->frameStart ||
        PLAYER.ext.weapon.anim >= (anim->frameStart + 7) ||
        g_Player.unk46 == 0) {
        DestroyEntity(self);
        return;
    }

    if (self->step == 0) {
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(16);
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
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        SetWeaponProperties(self, 0);
        self->step++;
    }

    self->ext.weapon.anim = PLAYER.ext.weapon.anim - anim->frameStart;

    if ((PLAYER.poseTimer == 1) && (PLAYER.pose == anim->soundFrame)) {
        g_api.PlaySfx(anim->soundId);
    }

    if (g_api.UpdateUnarmedAnim(anim->frameProps, anim->frames) < 0) {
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

int GetWeaponId(void) { return 36; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

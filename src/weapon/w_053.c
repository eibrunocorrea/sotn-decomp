// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #53. Used by weapons:
// Katana, Osafune katana, Masamune, Yasutsuna, Unknown#189, Unknown#192,
// Unknown#193, Unknown#194
#include "weapon_private.h"
#include "gen/w_053_1.h"
#include "gen/w_053_2.h"
#define g_Animset w_053_1
#define g_Animset2 w_053_2

static u16 D_177000_8017AA44[][COLORS_PER_PAL] = {
    {0x0000, 0x8007, 0xAD6B, 0xAD6B, 0xAD6B, 0xAD6B, 0xAD6B, 0xAD6B, 0x843F,
     0xB148, 0xA928, 0x0000, 0x0000, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8007, 0x0000, 0x0000, 0x0000, 0xE717, 0xE717, 0xE717, 0x843F,
     0xA0E6, 0xA0E6, 0xE717, 0xE717, 0xE717, 0xD294, 0xF39C},
    {0x0000, 0x8007, 0x0000, 0x9DC0, 0x0000, 0x0000, 0xB56A, 0xA927, 0x801F,
     0x9062, 0x98C6, 0xB148, 0x0000, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8007, 0x0000, 0x9DC0, 0x0000, 0x0000, 0xA4E6, 0x0000, 0x843F,
     0x0000, 0x9483, 0x0000, 0xA0C4, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8007, 0x98C6, 0x9DC0, 0x98C6, 0x98C6, 0x98C6, 0x98C6, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8007, 0x0000, 0x9DC0, 0xA94A, 0xA94A, 0xA94A, 0xA94A, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8007, 0x0000, 0x9DC0, 0x0000, 0x0000, 0x94A5, 0x0000, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xEB5A},
    {0x0000, 0x8007, 0x0000, 0x9DC0, 0x0000, 0x0000, 0x94A5, 0x0000, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xEB5A},
    {0x0000, 0x8007, 0x0000, 0x9DC0, 0x0000, 0x0000, 0x94A5, 0x0000, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xEB5A},
    {0x0000, 0x8007, 0x0000, 0x9DC0, 0x0000, 0x0000, 0x94A5, 0x0000, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xEB5A},
    {0x0000, 0xAD54, 0xB5D6, 0xBE58, 0xA1C8, 0xC290, 0xD7DF, 0xFFFF, 0xA1C8,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0xAD54, 0xB5D6, 0xBE58, 0xA5A8, 0xC270, 0xD7DF, 0xFFFF, 0x90C4,
     0xA5A8, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0xAD54, 0xB5D6, 0xBE58, 0xA988, 0xC650, 0xD7DF, 0xFFFF, 0x8000,
     0x94C4, 0xA988, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0xAD54, 0xB5D6, 0xBE58, 0xAD68, 0xCA50, 0xD7DF, 0xFFFF, 0x8000,
     0x8000, 0x94A4, 0xAD68, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0xAD54, 0xB5D6, 0xBE58, 0xB148, 0xCA30, 0xD7DF, 0xFFFF, 0x8000,
     0x8000, 0x8000, 0x98A4, 0xB148, 0x8000, 0x8000, 0x8000},
    {0x0000, 0xAD54, 0xB5D6, 0xBE58, 0xB528, 0xCE10, 0xD7DF, 0xFFFF, 0x8000,
     0x8000, 0x8000, 0x8000, 0x9884, 0xB528, 0x8000, 0x8000},
    {0x0000, 0xAD54, 0xB5D6, 0xBE58, 0xB908, 0xD210, 0xD7DF, 0xFFFF, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x9C84, 0xB908, 0x8000},
    {0x0000, 0xAD54, 0xB5D6, 0xBE58, 0xBCE8, 0xD1F0, 0xD7DF, 0xFFFF, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x9C64, 0xBCE8},
    {0x0000, 0xAD54, 0xB5D6, 0xBE58, 0xACA6, 0xC9CE, 0xD7DF, 0xFFFF, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0xACA6},
    {0x0000, 0x8000, 0xA821, 0x9DC0, 0xA821, 0xA821, 0xA821, 0xA821, 0x843F,
     0xB0E4, 0x9CA4, 0x0000, 0x0000, 0x0000, 0xD294, 0xF2F3},
    {0x0000, 0x8000, 0x0000, 0x0000, 0x0000, 0xED8C, 0xED8C, 0xED8C, 0x843F,
     0xBC00, 0xBC00, 0xED8C, 0xED8C, 0xED8C, 0xD294, 0xFFFF},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x0000, 0x0000, 0xE021, 0xE021, 0x801F,
     0x9C00, 0xB800, 0xE021, 0x0000, 0x0000, 0xD294, 0xEAD3},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x0000, 0x0000, 0xA0C0, 0x0000, 0x843F,
     0x0000, 0xA800, 0x0000, 0xF608, 0x0000, 0xD294, 0xE24C},
    {0x0000, 0x8000, 0x9C00, 0x9DC0, 0x9C00, 0x9C00, 0x9C00, 0x9C00, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xF2D1},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0xD400, 0xD400, 0xD400, 0xD400, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x0000, 0x0000, 0xCCA0, 0x0000, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xEA90},
};

static u16 D_177000_8017AD84[] = {
    0x0201, 0x0402, 0x0403, 0x0404, 0x0405, 0x0606, 0x0607,
    0x0608, 0x0609, 0x080A, 0x080B, 0x080C, 0x080D, 0xFFFF,
};

static u16 D_177000_8017ADA0[] = {
    0x0A0E, 0x0C0F, 0x0C10, 0x0C11, 0x0C12, 0x0E13, 0x0E14,
    0x0E15, 0x0E16, 0x081F, 0x0820, 0x0821, 0x0822, 0xFFFF,
};

static u16 D_177000_8017ADBC[] = {
    0x0A0E, 0x1017, 0x1218, 0x1019, 0x121A, 0x141B, 0x141C,
    0x141D, 0x141E, 0x081F, 0x0820, 0x0821, 0x0822, 0xFFFF,
};

static u16 D_177000_8017ADD8[] = {
    0x1623, 0x1824, 0x1825, 0x1826, 0x1827, 0x1A28,
    0x1A29, 0x1A2A, 0x1A2B, 0x082C, 0xFFFF, 0x0000,
};

static u16 D_177000_8017ADF0[] = {
    0x1C2D, 0x1E2E, 0x1E2F, 0x1E30, 0x1E31, 0x2032,
    0x2033, 0x2034, 0x2035, 0x083E, 0xFFFF, 0x0000,
};

static u16 D_177000_8017AE08[] = {
    0x1C2D, 0x2236, 0x2237, 0x2238, 0x2239, 0x243A,
    0x243B, 0x243C, 0x243D, 0x083E, 0xFFFF, 0x0000,
};

static u16 D_177000_8017AE20[] = {
    0x0201, 0x263F, 0x2640, 0x2641, 0x0606, 0x0607, 0x0608,
    0x0609, 0x080A, 0x080B, 0x080C, 0x080D, 0xFFFF, 0x0000,
};

static u16 D_177000_8017AE3C[] = {
    0x0A0E, 0x2842, 0x2843, 0x2844, 0x0E13, 0x0E14, 0x0E15,
    0x0E16, 0x081F, 0x0820, 0x0821, 0x0822, 0xFFFF, 0x0000,
};

static u16 D_177000_8017AE58[] = {
    0x0A0E, 0x2A45, 0x2A46, 0x2A47, 0x141B, 0x141C, 0x141D,
    0x141E, 0x081F, 0x0820, 0x0821, 0x0822, 0xFFFF, 0x0000,
};

static u16 D_177000_8017AE74[] = {
    0x1623, 0x2C48, 0x2C49, 0x2C4A, 0x1A28,
    0x1A29, 0x1A2A, 0x1A2B, 0x082C, 0xFFFF,
};

static u16 D_177000_8017AE88[] = {
    0x1C2D, 0x2E4B, 0x2E4C, 0x2E4D, 0x2032,
    0x2033, 0x2034, 0x2035, 0x083E, 0xFFFF,
};

static u16 D_177000_8017AE9C[] = {
    0x1C2D, 0x304E, 0x304F, 0x3050, 0x243A,
    0x243B, 0x243C, 0x243D, 0x083E, 0xFFFF,
};

static s8 D_177000_8017AEB0[] = {
    0,   0,   0,   0,   4,   -23, 8,  5,  30,  -17, 35, 8,  30,  -14, 18,
    4,   -32, -31, 0,   0,   -4,  -6, 8,  5,   22,  0,  35, 8,   22,  3,
    18,  4,   29,  22,  13,  11,  12, 7,  19,  12,  14, 14, 18,  4,   1,
    -25, 8,   5,   27,  -19, 35,  8,  27, -16, 18,  4,  -8, -26, 8,   5,
    24,  -17, 35,  8,   24,  -14, 18, 4,  23,  0,   27, 14, 18,  2,   21,
    11,  29,  -14, 34,  4,   21,  3,  34, 4,   28,  21, 12, 10,  26,  -16,
    34,  4,   23,  -14, 34,  4,   22, 3,  26,  10,
};

static u16* D_177000_8017AF14[] = {
    D_177000_8017AD84, D_177000_8017AD84, D_177000_8017ADA0, D_177000_8017ADBC,
    D_177000_8017ADD8, D_177000_8017ADF0, D_177000_8017AE08,
};

static u16* D_177000_8017AF30[] = {
    D_177000_8017AE20, D_177000_8017AE20, D_177000_8017AE3C, D_177000_8017AE58,
    D_177000_8017AE74, D_177000_8017AE88, D_177000_8017AE9C,
};

static WeaponAnimation D_177000_8017AF4C[] = {
    {D_177000_8017AF30, D_177000_8017AEB0, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
    {D_177000_8017AF30, D_177000_8017AEB0, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
    {D_177000_8017AF14, D_177000_8017AEB0, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
    {D_177000_8017AF14, D_177000_8017AEB0, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
    {D_177000_8017AF14, D_177000_8017AEB0, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
};

static u16 D_177000_8017AF9C[] = {
    0x011A, 0x011B, 0x011C, 0x011D, 0x011E,
    0x011F, 0x0120, 0x0121, 0x0122, 0x0000,
};

static u16 D_177000_8017AFB0[] = {
    0x0122, 0x0121, 0x0120, 0x011F, 0x011E,
    0x011D, 0x011C, 0x011B, 0x011A, 0x0000,
};

static WeaponParams D_177000_8017AFC4[] = {
    {1, 0, 0, 37, 0x8E0, 0x60, 0x60, 0x60, 0},
    {1, 1, 1, 32, 0x480, 0x60, 0x60, 0x60, 0},
    {0, 0, 0, 48, 0xE0, 0x60, 0x60, 0x60, 0},
    {0, 0, 1, 24, 0x2E0, 0x60, 0x60, 0x60, 0},
    {0, 0, 0, 37, 0x8E0, 0x60, 0x60, 0x60, 0},
    {0, 1, 1, 32, 0xC80, 0x60, 0x60, 0x60, 0},
    {1, 0, 0, 48, 0xF0, 0x60, 0x60, 0x60, 0},
    {1, 0, 0, 24, 0x600, 0x60, 0x60, 0x60, 0},
    {0, 1, 0, 40, 0x0, 0x60, 0x60, 0x60, 0},
    {1, 0, 1, 48, 0xAF0, 0x60, 0x60, 0x60, 0},
    {1, 0, 0, 37, 0x8E0, 0x00, 0x60, 0x30, 0},
    {1, 1, 1, 32, 0x480, 0x00, 0x60, 0x30, 0},
    {0, 0, 0, 48, 0xE0, 0x00, 0x60, 0x30, 0},
    {0, 0, 1, 24, 0x2E0, 0x00, 0x60, 0x30, 0},
    {0, 0, 0, 37, 0x8E0, 0x00, 0x60, 0x30, 0},
    {0, 1, 1, 32, 0xC80, 0x00, 0x60, 0x30, 0},
    {1, 0, 0, 48, 0xF0, 0x00, 0x60, 0x30, 0},
    {1, 0, 0, 24, 0x600, 0x00, 0x60, 0x30, 0},
    {0, 1, 0, 40, 0x0, 0x00, 0x60, 0x30, 0},
    {1, 0, 1, 48, 0xAF0, 0x00, 0x60, 0x30, 0},
    {1, 0, 0, 37, 0x8E0, 0x40, 0x00, 0x80, 0},
    {1, 1, 1, 32, 0x480, 0x40, 0x00, 0x80, 0},
    {0, 0, 0, 48, 0xE0, 0x40, 0x00, 0x80, 0},
    {0, 0, 1, 24, 0x2E0, 0x40, 0x00, 0x80, 0},
    {0, 0, 0, 37, 0x8E0, 0x40, 0x00, 0x80, 0},
    {0, 1, 1, 32, 0xC80, 0x40, 0x00, 0x80, 0},
    {1, 0, 0, 48, 0xF0, 0x40, 0x00, 0x80, 0},
    {1, 0, 0, 24, 0x600, 0x40, 0x00, 0x80, 0},
    {0, 1, 0, 40, 0x0, 0x40, 0x00, 0x80, 0},
    {1, 0, 1, 48, 0xAF0, 0x40, 0x00, 0x80, 0},
    {1, 0, 0, 37, 0x8E0, 0xC0, 0x00, 0x80, 0},
    {1, 1, 1, 32, 0x480, 0x40, 0xC0, 0x40, 0},
    {0, 0, 0, 48, 0xE0, 0x80, 0x00, 0xC0, 0},
    {0, 0, 1, 24, 0x2E0, 0x80, 0x80, 0x40, 0},
    {0, 0, 0, 37, 0x8E0, 0xC0, 0x00, 0x80, 0},
    {0, 1, 1, 32, 0xC80, 0x40, 0xC0, 0xC0, 0},
    {1, 0, 0, 48, 0xF0, 0x80, 0x20, 0xC0, 0},
    {1, 0, 0, 24, 0x600, 0x40, 0x80, 0x40, 0},
    {0, 1, 0, 40, 0x0, 0x40, 0x80, 0x00, 0},
    {1, 0, 1, 48, 0xAF0, 0x20, 0x20, 0xC0, 0},
    {0, 1, 0, 37, 0xE00, 0xC0, 0x00, 0x80, 0},
    {0, 1, 0, 38, 0xC00, 0xB0, 0x10, 0x70, 0},
    {0, 1, 0, 39, 0xA00, 0xA0, 0x20, 0x60, 0},
    {0, 1, 0, 40, 0x800, 0x90, 0x30, 0x50, 0},
    {0, 1, 0, 41, 0x600, 0x80, 0x40, 0x40, 0},
    {0, 1, 0, 40, 0x400, 0x90, 0x30, 0x50, 0},
    {0, 1, 0, 39, 0x200, 0xA0, 0x20, 0x60, 0},
    {0, 1, 0, 38, 0x0, 0x00, 0x80, 0x60, 0},
};

static u16* g_WeaponCluts[] = {
    D_177000_8017AA44,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    WeaponAnimation* anim;
    s16 animIndex;

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;

    animIndex = (self->params & 0x7FFF) >> 8;
    anim = &D_177000_8017AF4C[animIndex];

    if (PLAYER.ext.player.anim >= anim->frameStart &&
        PLAYER.ext.player.anim < (anim->frameStart + 7) &&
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
            self->zPriority = PLAYER.zPriority - 2;
            self->blendMode = BLEND_TRANSP | BLEND_ADD;

            switch (animIndex) {
            case 0:
                break;
            case 1:
                self->blendMode = BLEND_TRANSP | BLEND_QUARTER;
                g_api.CreateEntFactoryFromEntity(self, WFACTORY(56, 0), 0);
                break;
            case 2:
                break;
            case 3:
                self->blendMode = BLEND_TRANSP | BLEND_QUARTER;
                g_api.CreateEntFactoryFromEntity(self, WFACTORY(56, 10), 0);
                break;
            case 4:
                g_api.CreateEntFactoryFromEntity(self, WFACTORY(56, 0x14), 0);
                break;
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

    self->drawFlags = PLAYER.drawFlags;
    self->scaleY = PLAYER.scaleY;
    self->rotPivotY = PLAYER.rotPivotY;
}

s32 func_ptr_80170004(Entity* self) {
    Primitive* prim;
    WeaponParams* config;
    s16 angle;
    s32 shift;
    s16 x, y;
    s16 lifetime;
    s32 clut;
    u8 u, v;
    u16 params;

    u32 factory;

    params = (self->params >> 8) & 0x7F;

    if (g_HandId != 0) {
        v = 0x80;
        clut = 0x18;
    } else {
        clut = 0;
        v = 0;
    }

    config = &D_177000_8017AFC4[params];

    if (self->step == 0) {
        self->facingLeft = PLAYER.facingLeft;
        self->ext.weapon.angSpd = 20;
        if (self->facingLeft != 0) {
            self->ext.weapon.angSpd = -20;
        }
        self->ext.weapon.angle = -5;
        if (g_Player.status & PLAYER_STATUS_CROUCH) {
            self->ext.weapon.angle = 11;
        }
        self->posX.i.hi += self->ext.weapon.angSpd;
        self->posY.i.hi += self->ext.weapon.angle;

        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, 1);

        if (self->primIndex != -1) {
            prim = &g_PrimBuf[self->primIndex];

            if (config->uFlag != 0) {
                prim->u0 = prim->u2 = 0xC0;
                prim->u1 = prim->u3 = 0x80;
            } else {
                prim->u0 = prim->u2 = 0x80;
                prim->u1 = prim->u3 = 0xC0;
            }

            if (config->vFlag != 0) {
                prim->v1 = v | 0x40;
                prim->v0 = v | 0x40;
                prim->v3 = v;
                prim->v2 = v;
            } else {
                prim->v1 = v;
                prim->v0 = v;
                prim->v3 = v | 0x40;
                prim->v2 = v | 0x40;
            }

            prim->r0 = prim->r1 = prim->r2 = prim->r3 = config->r;
            prim->g0 = prim->g1 = prim->g2 = prim->g3 = config->g;
            prim->b0 = prim->b1 = prim->b2 = prim->b3 = config->b;

            prim->tpage = 0x19;
            prim->priority = PLAYER.zPriority + 2;
            prim->drawMode = DRAW_UNK_100 | DRAW_TPAGE2 | DRAW_TPAGE |
                             DRAW_COLORS | DRAW_UNK02 | DRAW_TRANSP;
            self->flags =
                FLAG_POS_CAMERA_LOCKED | FLAG_HAS_PRIMS | FLAG_UNK_20000;

            if ((params == 0) || (params == 0xA) || (params == 0x14) ||
                (params == 0x1E) || (params > 0x27 && params <= 0x31)) {
                self->ext.weapon.equipId =
                    self->ext.weapon.parent->ext.weapon.equipId;
                SetWeaponProperties(self, 0);
                self->enemyId = self->ext.weapon.parent->enemyId;
                self->hitboxWidth = 30;
                self->hitboxHeight = 32;
            }

            if ((params & 3) == 0) {
                g_api.PlaySfx(SFX_WEAPON_SWISH_C);
            }
            self->rotate = config->rotate;
            self->ext.weapon.lifetime = config->lifetime;
            self->ext.weapon.unk7E = 0;
            self->step++;
        } else {
            DestroyEntity(self);
            return;
        }
    }

    if ((params == 0) || (params == 0xA) || (params == 0x14) ||
        (params == 0x1E) || (params == 0x28)) {
        factory = params + 1;
        factory = ((g_HandId + 1) << 0xC) + 0x38 +
                  ((self->ext.weapon.unk7E + (factory)) << 0x10);
        g_api.CreateEntFactoryFromEntity(self, factory, 0);
    }
    prim = &g_PrimBuf[self->primIndex];
    if (config->clutFlag != 0) {
        prim->clut = clut + D_177000_8017AFB0[self->ext.weapon.unk7E];
    } else {
        prim->clut = clut + D_177000_8017AF9C[self->ext.weapon.unk7E];
    }

    self->ext.weapon.unk7E++;
    if (self->ext.weapon.unk7E >= 9) {
        DestroyEntity(self);
        return;
    }

    if (params >= 0x1E && params < 0x32) {
        self->hitboxOffX = 0x12;
    } else {
        self->ext.weapon.angSpd = 0x26;
        if (self->facingLeft) {
            self->ext.weapon.angSpd = -0x26;
        }
        self->ext.weapon.angle = -5;
        if (g_Player.status & PLAYER_STATUS_CROUCH) {
            self->ext.weapon.angle = 0xB;
        }
        self->posX.i.hi = self->ext.weapon.angSpd + PLAYER.posX.i.hi;
        self->posY.i.hi = self->ext.weapon.angle + PLAYER.posY.i.hi;
    }

    x = self->posX.i.hi;
    y = self->posY.i.hi;

    lifetime = self->ext.weapon.lifetime;
    angle = self->rotate;
    // this may seem silly, however the right shift
    // for assigning `prim->y`_X_ on PSX uses `srav`
    // and this ensures 8 gets put into a register.
    // the shifts used to compute the value for `x`_X_
    // also shift by 8, but that is done with `sra`
    // which uses the immediate value. 🤦
    shift = 8;

    angle += 1536;
    if (self->facingLeft) {
        prim->x0 = x - (((rcos(angle) >> 4) * lifetime) >> 8);
    } else {
        prim->x0 = x + (((rcos(angle) >> 4) * lifetime) >> 8);
    }
    prim->y0 = y - (((rsin(angle) >> 4) * lifetime) >> shift);

    angle -= 1024;
    if (self->facingLeft) {
        prim->x1 = x - (((rcos(angle) >> 4) * lifetime) >> 8);
    } else {
        prim->x1 = x + (((rcos(angle) >> 4) * lifetime) >> 8);
    }
    prim->y1 = y - (((rsin(angle) >> 4) * lifetime) >> shift);

    angle -= 2048;
    if (self->facingLeft) {
        prim->x2 = x - (((rcos(angle) >> 4) * lifetime) >> 8);
    } else {
        prim->x2 = x + (((rcos(angle) >> 4) * lifetime) >> 8);
    }
    prim->y2 = y - (((rsin(angle) >> 4) * lifetime) >> shift);

    angle += 1024;
    if (self->facingLeft) {
        prim->x3 = x - (((rcos(angle) >> 4) * lifetime) >> 8);
    } else {
        prim->x3 = x + (((rcos(angle) >> 4) * lifetime) >> 8);
    }
    prim->y3 = y - (((rsin(angle) >> 4) * lifetime) >> shift);
}

void func_ptr_80170008(Entity* self) {
    switch (self->step) {
    case 0:
        self->palette = PAL_FLAG(PAL_ALUCARD);
        self->zPriority = PLAYER.zPriority;
        self->facingLeft = PLAYER.facingLeft;
        self->animCurFrame = PLAYER.animCurFrame + ANIM_FRAME_LOAD;
        self->animSet = 1;
        self->blendMode = BLEND_TRANSP;
        self->unk5A = 0;
        self->flags = FLAG_KEEP_ALIVE_OFFCAMERA | FLAG_UNK_20000;

        SetSpeedX(FIX(8));
        self->velocityY = FIX(-0.5);
        if (self->params & 0x7F00) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x38, 0x28), 0);
        }
        self->step++;
        break;
    case 1:
        self->animCurFrame = PLAYER.animCurFrame + ANIM_FRAME_LOAD;
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        DecelerateX(FIX(15) / 32);
        if (PLAYER.pose == 6) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x38, 0x1E), 0);
            self->step++;
        }
        break;
    case 2:
        self->blendMode = BLEND_NO;
        self->animCurFrame = PLAYER.animCurFrame + ANIM_FRAME_LOAD;
        if (PLAYER.pose == 8 && PLAYER.poseTimer == 1) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x38, 0x1E), 0);
        }
        if (PLAYER.pose == 10) {
            SetSpeedX(FIX(-8));
            self->velocityY = FIX(0.5);
            self->step++;
        }
        break;
    case 3:
        self->blendMode = BLEND_TRANSP;
        self->animCurFrame = PLAYER.animCurFrame + ANIM_FRAME_LOAD;
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        DecelerateX(FIX(15) / 32);
        if (PLAYER.pose == 15) {
            DestroyEntity(self);
            return;
        }
        break;
    }

    self->drawFlags = PLAYER.drawFlags;
    self->scaleY = PLAYER.scaleY;
    self->rotPivotY = PLAYER.rotPivotY;
}

void func_ptr_8017000C(Entity* self) {
    Primitive* prim;
    WeaponParams* config;
    s32 params;
    s32 clut;
    u16 x, y;
    u8 u, v;
    s16 angle;
    s16 lifetime;
    s32 shift;

    params = (self->params >> 8) & 0x7F;

    if (g_HandId != 0) {
        v = 0x80;
        clut = 0x18;
    } else {
        clut = 0;
        v = 0;
    }

    config = &D_177000_8017AFC4[params];

    if (self->step == 0) {
        self->facingLeft = PLAYER.facingLeft;
        self->ext.weapon.angle = -5;
        if (g_Player.status & PLAYER_STATUS_CROUCH) {
            self->ext.weapon.angle = 0xB;
        }
        self->posY.i.hi = self->posY.i.hi + self->ext.weapon.angle;
        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, 1);

        if (self->primIndex != -1) {
            prim = &g_PrimBuf[self->primIndex];
            if (config->uFlag) {
                prim->u0 = prim->u2 = 0xC0;
                prim->u1 = prim->u3 = 0x80;
            } else {
                prim->u0 = prim->u2 = 0x80;
                prim->u1 = prim->u3 = 0xC0;
            }

            if (config->vFlag) {
                prim->v1 = v | 0x40;
                prim->v0 = v | 0x40;
                prim->v3 = v;
                prim->v2 = v;
            } else {
                prim->v1 = v;
                prim->v0 = v;
                prim->v3 = v | 0x40;
                prim->v2 = v | 0x40;
            }
            prim->r0 = prim->r1 = prim->r2 = prim->r3 = config->r;
            prim->g0 = prim->g1 = prim->g2 = prim->g3 = config->g;
            prim->b0 = prim->b1 = prim->b2 = prim->b3 = config->b;
            prim->tpage = 0x19;
            prim->priority = PLAYER.zPriority + 2;
            prim->drawMode = DRAW_UNK_100 | DRAW_TPAGE2 | DRAW_TPAGE |
                             DRAW_COLORS | DRAW_UNK02 | DRAW_TRANSP;

            self->flags =
                FLAG_POS_CAMERA_LOCKED | FLAG_HAS_PRIMS | FLAG_UNK_20000;

            if (params == 0) {
                SetWeaponProperties(self, 0);
                self->enemyId = self->ext.weapon.parent->enemyId;
                self->hitboxWidth = 30;
                self->hitboxHeight = 32;
            }

            if (!(params & 3)) {
                g_api.PlaySfx(SFX_WEAPON_SWISH_C);
            }

            self->rotate = config->rotate;
            self->ext.weapon.lifetime = config->lifetime;
            self->ext.weapon.unk7E = 0;
            self->step++;
        } else {
            DestroyEntity(self);
            return;
        }
    }

    if (params == 0) {
        g_api.CreateEntFactoryFromEntity(
            self,
            ((g_HandId + 1) << 12) + 0x38 +
                ((self->ext.weapon.unk7E + 1) << 16),
            0);
    }

    prim = &g_PrimBuf[self->primIndex];

    if (config->clutFlag) {
        prim->clut = clut + D_177000_8017AFB0[self->ext.weapon.unk7E];
    } else {
        prim->clut = clut + D_177000_8017AF9C[self->ext.weapon.unk7E];
    }

    self->ext.weapon.unk7E++;
    if (self->ext.weapon.unk7E >= 9) {
        DestroyEntity(self);
        return;
    }

    self->hitboxOffX = 0x12;

    x = self->posX.i.hi;
    y = self->posY.i.hi;

    lifetime = self->ext.weapon.lifetime;
    angle = self->rotate;
    // this may seem silly, however the right shift
    // for assigning `prim->y`_X_ on PSX uses `srav`
    // and this ensures 8 gets put into a register.
    // the shifts used to compute the value for `x`_X_
    // also shift by 8, but that is done with `sra`
    // which uses the immediate value. 🤦
    shift = 8;

    angle += 1536;
    if (self->facingLeft) {
        prim->x0 = x - (((rcos(angle) >> 4) * lifetime) >> 8);
    } else {
        prim->x0 = x + (((rcos(angle) >> 4) * lifetime) >> 8);
    }
    prim->y0 = y - (((rsin(angle) >> 4) * lifetime) >> shift);

    angle -= 1024;
    if (self->facingLeft) {
        prim->x1 = x - (((rcos(angle) >> 4) * lifetime) >> 8);
    } else {
        prim->x1 = x + (((rcos(angle) >> 4) * lifetime) >> 8);
    }
    prim->y1 = y - (((rsin(angle) >> 4) * lifetime) >> shift);

    angle -= 2048;
    if (self->facingLeft) {
        prim->x2 = x - (((rcos(angle) >> 4) * lifetime) >> 8);
    } else {
        prim->x2 = x + (((rcos(angle) >> 4) * lifetime) >> 8);
    }
    prim->y2 = y - (((rsin(angle) >> 4) * lifetime) >> shift);

    angle += 1024;
    if (self->facingLeft) {
        prim->x3 = x - (((rcos(angle) >> 4) * lifetime) >> 8);
    } else {
        prim->x3 = x + (((rcos(angle) >> 4) * lifetime) >> 8);
    }
    prim->y3 = y - (((rsin(angle) >> 4) * lifetime) >> shift);
}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 53; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

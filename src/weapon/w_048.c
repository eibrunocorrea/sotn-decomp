// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #48. Used by weapons:
// Thunderbrand, Unknown#178
#include "weapon_private.h"
#include "gen/w_048_1.h"
#include "gen/w_048_2.h"
#define g_Animset w_048_1
#define g_Animset2 w_048_2

static u16 D_154000_8017AA44[N_ARRAY_PAL][COLORS_PER_PAL] = {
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

static u16 D_154000_8017AB24[N_ARRAY_PAL][COLORS_PER_PAL] = {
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
};

static u16 D_154000_8017AC04[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x8000, 0x800F, 0x800F, 0x800F, 0x800F, 0x800F, 0x800F, 0x83E0,
     0x800F, 0x8CB4, 0x0000, 0x0000, 0x0000, 0xD294, 0xCF1C},
    {0x0000, 0x8000, 0x0000, 0x0000, 0x0000, 0xA818, 0xB0B8, 0xAC38, 0x83E0,
     0x800E, 0x8450, 0x9418, 0x9418, 0x9818, 0xD294, 0xFFFF},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x0000, 0x0000, 0x8014, 0x940C, 0x83E0,
     0x8005, 0x844E, 0x807D, 0x0000, 0x0000, 0xD294, 0xE35C},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x0000, 0x0000, 0xA008, 0x0000, 0x83E0,
     0x0000, 0x8008, 0x0000, 0x806C, 0x0000, 0xD294, 0xBEBC},
    {0x0000, 0x8000, 0x800B, 0x9DC0, 0x800B, 0x800B, 0x800B, 0x800B, 0x83E0,
     0xB9C0, 0x800B, 0x0000, 0x0000, 0x0000, 0xD294, 0xAABC},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x8011, 0x8011, 0x8011, 0x8011, 0x83E0,
     0xB9C0, 0x8011, 0x0000, 0x0000, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x0000, 0x0000, 0x8008, 0x0000, 0x83E0,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0x9E1C},
};

static u16 D_154000_8017ACE4[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x8000, 0x8900, 0x8900, 0x8900, 0x8900, 0x8902, 0x8904, 0x843F,
     0x9541, 0x95E1, 0x0000, 0x0000, 0x0000, 0xD294, 0xF2D1},
    {0x0000, 0x8000, 0x0000, 0x0000, 0x0000, 0xA208, 0xA208, 0xA208, 0x843F,
     0x9541, 0x9541, 0xA208, 0xA208, 0xA208, 0xD294, 0xF39C},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x0000, 0x0000, 0x8160, 0x8920, 0x801F,
     0x8080, 0x88E1, 0x8160, 0x0000, 0x0000, 0xD294, 0xE796},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x0000, 0x0000, 0x94A0, 0x0000, 0x843F,
     0x0000, 0x8080, 0x0000, 0xA264, 0x0000, 0xD294, 0xAB8D},
    {0x0000, 0x8000, 0x80E0, 0x80E0, 0x80E0, 0x80E0, 0x80E0, 0x80E0, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xF2B2},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x8200, 0x8200, 0x8200, 0x8200, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8000, 0x0000, 0xA686, 0x0000, 0x0000, 0xA520, 0x0000, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xB792},
};

static u16 D_154000_8017ADC4[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x8000, 0x817F, 0x81B6, 0x81DF, 0x827F, 0xA2FE, 0xD77F, 0x843F,
     0x819E, 0x9A1F, 0x0000, 0x0000, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8000, 0x0000, 0x0000, 0x0000, 0xB77D, 0xB77D, 0xB77D, 0x843F,
     0x811E, 0x811E, 0xB77D, 0xB77D, 0xB77D, 0xD294, 0xFFFF},
    {0x0000, 0x8000, 0x0000, 0x9A1F, 0x0000, 0x0000, 0x8E3F, 0x99DF, 0x801F,
     0x80B0, 0x811A, 0x9ADF, 0x0000, 0x0000, 0xD294, 0xE35C},
    {0x0000, 0x8000, 0x0000, 0x9DC0, 0x0000, 0x0000, 0x80FE, 0x0000, 0x843F,
     0x0000, 0x80B1, 0x0000, 0x8157, 0x0000, 0xD294, 0xD31C},
    {0x0000, 0x8000, 0x8158, 0x81B6, 0x819B, 0x823D, 0xA2FF, 0xD31F, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8000, 0x0000, 0xB77D, 0xB77D, 0xB77D, 0xB77D, 0xB77D, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xF39C},
    {0x0000, 0x8000, 0x0000, 0x819E, 0x0000, 0x0000, 0x811E, 0x0000, 0x843F,
     0xB9C0, 0x801F, 0x0000, 0x0000, 0x0000, 0xD294, 0xF39C},
};

static u16 D_154000_8017AEA4[] = {
    0x0201, 0x0402, 0x0403, 0x0404, 0x0405, 0x0606, 0x0607,
    0x0608, 0x0609, 0x080A, 0x080B, 0x080C, 0x080D, 0xFFFF,
};

static u16 D_154000_8017AEC0[] = {
    0x0A0E, 0x0C0F, 0x0C10, 0x0C11, 0x0C12, 0x0E13, 0x0E14,
    0x0E15, 0x0E16, 0x081F, 0x0820, 0x0821, 0x0822, 0xFFFF,
};

static u16 D_154000_8017AEDC[] = {
    0x0A0E, 0x1017, 0x1218, 0x1019, 0x121A, 0x141B, 0x141C,
    0x141D, 0x141E, 0x081F, 0x0820, 0x0821, 0x0822, 0xFFFF,
};

static u16 D_154000_8017AEF8[] = {
    0x1623, 0x1824, 0x1825, 0x1826, 0x1827, 0x1A28,
    0x1A29, 0x1A2A, 0x1A2B, 0x082C, 0xFFFF, 0x0000,
};

static u16 D_154000_8017AF10[] = {
    0x1C2D, 0x1E2E, 0x1E2F, 0x1E30, 0x1E31, 0x2032,
    0x2033, 0x2034, 0x2035, 0x083E, 0xFFFF, 0x0000,
};

static u16 D_154000_8017AF28[] = {
    0x1C2D, 0x2236, 0x2237, 0x2238, 0x2239, 0x243A,
    0x243B, 0x243C, 0x243D, 0x083E, 0xFFFF, 0x0000,
};

static s8 D_154000_8017AF40[] = {
    0,   0,   0,   0,   4,   -23, 8,  5,  30,  -17, 35, 8,  30,  -14, 18,
    4,   -32, -31, 0,   0,   -4,  -6, 8,  5,   22,  0,  35, 8,   22,  3,
    18,  4,   29,  22,  13,  11,  12, 7,  19,  12,  14, 14, 18,  4,   1,
    -25, 8,   5,   27,  -19, 35,  8,  27, -16, 18,  4,  -8, -26, 8,   5,
    24,  -17, 35,  8,   24,  -14, 18, 4,  23,  0,   27, 14, 18,  2,   21,
    11,  29,  -14, 34,  4,   21,  3,  34, 4,   28,  21, 12, 10,  26,  -16,
    34,  4,   23,  -14, 34,  4,   22, 3,  26,  10,
};

static u16* D_154000_8017AFA4[] = {
    D_154000_8017AEA4, D_154000_8017AEA4, D_154000_8017AEC0, D_154000_8017AEDC,
    D_154000_8017AEF8, D_154000_8017AF10, D_154000_8017AF28,
};

static WeaponAnimation D_154000_8017AFC0[] = {
    {D_154000_8017AFA4, D_154000_8017AF40, 0, SFX_WEAPON_SWISH_C, 0x41, 4, 0},
    {D_154000_8017AFA4, D_154000_8017AF40, 0, SFX_WEAPON_SWISH_C, 0x41, 2, 0},
};

static u16 D_154000_8017AFE0[] = {
    0x0080, 0x0080, 0x0080, 0x0000, 0x0040, 0x00B0, 0x0010, 0x0000,
    0x0020, 0x00D0, 0x0010, 0x0000, 0x0000, 0x00FF, 0x0040, 0x0000,
};

static s16 D_154000_8017B000[] = {
    24, -14, 64, 0,   24, -14, 64, 0,   20, 2, 64, 0, 18, 14,
    48, 34,  24, -16, 64, 0,   24, -14, 64, 0, 24, 4, 48, 34,
};

static u16* g_WeaponCluts[] = {
    D_154000_8017AA44, D_154000_8017AB24, D_154000_8017AC04,
    D_154000_8017ACE4, D_154000_8017ADC4,
};

#include "shared.h"

static s32 D_154000_8017C3B4;

/* near-duplicate of EntityWeaponAttack_w_049 */
void EntityWeaponAttack(Entity* self) {
    s8 animIndex = (self->params & 0x7FFF) >> 8;
    WeaponAnimation* anim = &D_154000_8017AFC0[animIndex];
    s32 var_s0;

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;

    if ((PLAYER.ext.player.anim < anim->frameStart) ||
        (PLAYER.ext.player.anim >= anim->frameStart + 7) ||
        g_Player.unk46 == 0) {
        DestroyEntity(self);
        return;
    }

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

        if (animIndex != 0) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x38, 0), 0);
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x3A, 1), 0);
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x3A, 2), 0);
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x3A, 3), 0);
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x40, 0), 0);
        }
        SetWeaponProperties(self, 0);
        D_154000_8017C3B4 = 0;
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
    if (D_154000_8017C3B4 == 0 && PLAYER.pose == 1) {
        inline void create(Entity * self, s32 a, s32 b) {
            g_api.CreateEntFactoryFromEntity(self, a + b, 0);
        }

        var_s0 = 0x10;
        if (animIndex != 0) {
            var_s0 = 0x20;
        }

        create(self, ((g_HandId + 1) << 0xC), FACTORY(0x38, var_s0 + 0));
        create(self, ((g_HandId + 1) << 0xC), FACTORY(0x3A, var_s0 + 1));
        create(self, ((g_HandId + 1) << 0xC), FACTORY(0x3A, var_s0 + 2));
        create(self, ((g_HandId + 1) << 0xC), FACTORY(0x3A, var_s0 + 3));
    }
    D_154000_8017C3B4 = PLAYER.pose;
    self->drawFlags = PLAYER.drawFlags;
    self->scaleY = PLAYER.scaleY;
    self->rotPivotY = PLAYER.rotPivotY;
}

void func_154000_8017B810(Entity* ent, Point16* outPoint, bool arg2) {
    s32 idx;

    idx = PLAYER.ext.player.anim - 0x41;
    if (PLAYER.facingLeft) {
        ent->posX.i.hi = PLAYER.posX.i.hi - D_154000_8017B000[idx * 4 + 0];
        if (arg2) {
            outPoint->x = -(D_154000_8017B000[idx * 4 + 2] / 2);
        } else {
            outPoint->x = -(D_154000_8017B000[idx * 4 + 2]);
        }
    } else {
        ent->posX.i.hi = PLAYER.posX.i.hi + D_154000_8017B000[idx * 4 + 0];
        if (arg2) {
            outPoint->x = D_154000_8017B000[idx * 4 + 2] / 2;
        } else {
            outPoint->x = D_154000_8017B000[idx * 4 + 2];
        }
    }
    ent->posY.i.hi = PLAYER.posY.i.hi + D_154000_8017B000[idx * 4 + 1];
    if (arg2) {
        outPoint->y = D_154000_8017B000[idx * 4 + 3] / 2;
    } else {
        outPoint->y = D_154000_8017B000[idx * 4 + 3];
    }
}

s32 func_ptr_80170004(Entity* self) {
    const int PrimCount = 10;
    Primitive* prim;
    s16 x, y;
    s16 angle;
    s16 newXPos, newYPos;
    s16 xOffset, yOffset;
    s16 scale;
    s32 params;
    Point16 point;
    s32 i;
    s32 red, green, blue;
    s32 colorIndex;

    if (PLAYER.ext.weapon.anim < 65 || PLAYER.ext.weapon.anim >= 72 ||
        !g_Player.unk46) {
        DestroyEntity(self);
        return;
    }

    params = ((self->params >> 8) & 0x7f);

    if (params < 16) {
        xOffset = 12;
        if (PLAYER.facingLeft) {
            xOffset = -xOffset;
        }
        self->posX.i.hi = PLAYER.posX.i.hi + xOffset;
        self->posY.i.hi = PLAYER.posY.i.hi - 26;
        newXPos = self->posX.i.hi;
        newYPos = self->posY.i.hi - 48;
    } else {
        if (params >= 32) {
            func_154000_8017B810(self, &point, false);
        } else {
            func_154000_8017B810(self, &point, true);
        }

        newXPos = self->posX.i.hi + point.x;
        newYPos = self->posY.i.hi + point.y;
    }

    self->facingLeft = PLAYER.facingLeft;

    if (PLAYER.drawFlags & ENTITY_SCALEY) {
        if (params < 16) {
            self->posY.i.hi -= 3;
            newYPos -= 3;
        }
        if ((PLAYER.ext.weapon.anim - 65) == 2 ||
            (PLAYER.ext.weapon.anim - 65) == 3) {
            self->posY.i.hi--;
            newYPos--;
        } else {
            self->posY.i.hi -= 3;
            newYPos -= 3;
        }
    }

    switch (self->step) {
    case 0:
        self->primIndex = g_api.AllocPrimitives(PRIM_LINE_G2, PrimCount);

        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }

        self->flags = FLAG_HAS_PRIMS | FLAG_POS_PLAYER_LOCKED | FLAG_UNK_20000;
        colorIndex = (params & 0xF);
        prim = &g_PrimBuf[self->primIndex];
        for (i = 0; i < PrimCount; i++) {
            red = D_154000_8017AFE0[colorIndex * 4];
            blue = D_154000_8017AFE0[colorIndex * 4 + 1];
            green = D_154000_8017AFE0[colorIndex * 4 + 2];

            prim->r0 = (((red & 0xFFFF) * (10 - i)) / 10);
            prim->b0 = (((blue & 0xFFFF) * (10 - i)) / 10);
            prim->g0 = (((green & 0xFFFF) * (10 - i)) / 10);

            prim->r1 = ((red & 0xFFFF) * (9 - i)) / 10;
            prim->b1 = ((blue & 0xFFFF) * (9 - i)) / 10;
            prim->g1 = ((green & 0xFFFF) * (9 - i)) / 10;

#if TARGET == TARGET_PSP
            prim->x2 = rand() & 0x7FFF;
#else
            prim->x2 = rand();
#endif

            prim->priority = PLAYER.zPriority + 4;
            prim->drawMode = DRAW_UNK_200 | DRAW_UNK_100 | DRAW_TPAGE2 |
                             DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;
            prim = prim->next;
        }

        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;

        SetWeaponProperties(self, 0);
        self->enemyId = self->ext.weapon.parent->enemyId;

        if (params < 16) {
            self->hitboxOffX = 0;
            self->hitboxOffY = -20;
            self->hitboxWidth = 4;
            self->hitboxHeight = 20;
            self->ext.weapon.lifetime = 40;
        } else {
            if (params >= 32) {
                if (!(params & 0xF)) {
                    self->hitboxOffX = 32;
                    self->hitboxOffY = 0;
                    self->hitboxWidth = 32;
                    self->hitboxHeight = 6;
                } else {
                    self->hitboxState = 0;
                }
            }
            self->ext.weapon.lifetime = 6;
        }
        self->step++;
        break;
    case 1:
        if (--self->ext.weapon.lifetime == 0) {
            DestroyEntity(self);
            return;
        }
        break;
    }

    x = self->posX.i.hi;
    y = self->posY.i.hi;
    xOffset = newXPos - x;
    yOffset = newYPos - y;

    scale = 3;

    prim = &g_PrimBuf[self->primIndex];

    for (i = 0; i < PrimCount; i++) {
        prim->x0 = x;
        prim->y0 = y;
        angle = prim->x2;
        prim->x2 += 768;

        prim->x1 = self->posX.i.hi + xOffset * (i + 1) / 10;
        prim->x1 += (((rcos(angle) >> 4) * scale) >> 8);

        prim->y1 = self->posY.i.hi + yOffset * (i + 1) / 10;
        prim->y1 -= (((rsin(angle) >> 4) * scale) >> 8);

        x = prim->x1;
        y = prim->y1;

        prim = prim->next;
    }
}

void func_ptr_80170008(Entity* self) {
    Primitive* prim;
    s16 primIndex;
    s32 i;
    s16 angle;
    s16 lifetime;
    s32 xOffset;
    u16 posY;
    u16 posX;
    u8 blue;

    if (!(PLAYER.ext.weapon.anim > 0x40 && PLAYER.ext.weapon.anim < 0x48) ||
        g_Player.unk46 == 0) {
        DestroyEntity(self);
        return;
    }

    xOffset = 12;
    if (PLAYER.facingLeft != 0) {
        xOffset = -12;
    }

    self->posX.i.hi = xOffset + PLAYER.posX.i.hi;
    self->posY.i.hi = PLAYER.posY.i.hi - 26;
    if (PLAYER.drawFlags & ENTITY_SCALEY) {
        self->posY.i.hi -= 5;
    }

    switch (self->step) {
    case 0:
        primIndex = g_api.AllocPrimitives(PRIM_LINE_G2, 16);
        self->primIndex = primIndex;
        if (primIndex == -1) {
            DestroyEntity(self);
            return;
        }

        self->flags = FLAG_HAS_PRIMS | FLAG_POS_PLAYER_LOCKED | FLAG_UNK_20000;
        prim = &g_PrimBuf[self->primIndex];

        for (i = 0; i < 16; i++) {
            angle = i * 256;
            prim->u0 = ((rcos(angle) * 2) >> 8) + 32;
            prim->v0 = -32 - ((rsin(angle) * 2) >> 8);

            angle = (i + 1) * 256;
            prim->u1 = ((rcos(angle) * 2) >> 8) + 32;
            prim->v1 = -32 - ((rsin(angle) * 2) >> 8);

            if (prim->v0 < 4) {
                prim->v0 = 0xFF;
            }
            if (prim->v1 < 4) {
                prim->v1 = 0xFF;
            }

            prim->u2 = prim->u3 = 0x20;
            prim->v2 = prim->v3 = 0xE0;
            prim->b2 = prim->b3 = 0x80;
            prim->clut = PAL_FILL_WHITE;
            prim->tpage = 0x1A;
            prim->r1 = prim->b1 = prim->g1 = 0;
            prim->r0 = prim->b0 = prim->g0 = 0;
            prim->r3 = prim->g3 = 0;
            prim->r2 = prim->g2 = 0;
            prim->type = PRIM_GT4;
            prim->priority = PLAYER.zPriority + 2;
            prim->drawMode = DRAW_UNK_200 | DRAW_UNK_100 | DRAW_TPAGE2 |
                             DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;
            prim = prim->next;
        }
        self->ext.weapon.lifetime = 4;
        self->ext.weapon.unk7E = 0x28;
        g_api.PlaySfx(SFX_THUNDER_B);
        self->step++;
        break;

    case 1:
        if (self->ext.weapon.lifetime < 24) {
            self->ext.weapon.lifetime += 4;
        }
        self->ext.weapon.unk7E--;
        if (!self->ext.weapon.unk7E) {
            DestroyEntity(self);
            return;
        }
        break;
    }

    blue = 0x80;
    if (self->ext.weapon.unk7E < 16) {
        blue = self->ext.weapon.unk7E * 8;
    }
    posX = self->posX.i.hi;
    posY = self->posY.i.hi;
    lifetime = self->ext.weapon.lifetime;
    prim = &g_PrimBuf[self->primIndex];

    for (i = 0; i < 16; i++) {
        prim->x2 = prim->x3 = posX;
        prim->y2 = prim->y3 = posY;

        prim->b3 = blue;
        prim->b2 = blue;

        angle = i * 256;
        prim->x0 = posX + (((rcos(angle) >> 4) * lifetime) >> 8);
        prim->y0 = posY - (((rsin(angle) >> 4) * lifetime) >> 8);

        angle = (i + 1) * 256;
        prim->x1 = posX + (((rcos(angle) >> 4) * lifetime) >> 8);
        prim->y1 = posY - (((rsin(angle) >> 4) * lifetime) >> 8);
        prim = prim->next;
    }
}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 48; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

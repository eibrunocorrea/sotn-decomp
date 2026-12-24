// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #56. Used by weapons:
// Muramasa
#include "weapon_private.h"
#include "gen/w_056_1.h"
#include "gen/w_056_2.h"
#define g_Animset w_056_1
#define g_Animset2 w_056_2

static u16 D_18C000_8017AA44[][COLORS_PER_PAL] = {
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

static u16 D_18C000_8017AD84[] = {
    0x0201, 0x0402, 0x0403, 0x0404, 0x0405, 0x0606, 0x0607, 0x0608,
    0x0609, 0x080A, 0x080B, 0x080C, 0x080D, 0x080D, 0xFFFF, 0x0000,
};

static u16 D_18C000_8017ADA4[] = {
    0x0A0E, 0x0C0F, 0x0C10, 0x0C11, 0x0C12, 0x0E13, 0x0E14, 0x0E15,
    0x0E16, 0x081F, 0x0820, 0x0821, 0x0822, 0x0822, 0xFFFF, 0x0000,
};

static u16 D_18C000_8017ADC4[] = {
    0x0A0E, 0x1017, 0x1218, 0x1019, 0x121A, 0x141B, 0x141C, 0x141D,
    0x141E, 0x081F, 0x0820, 0x0821, 0x0822, 0x0822, 0xFFFF, 0x0000,
};

static u16 D_18C000_8017ADE4[] = {
    0x1623, 0x1824, 0x1825, 0x1826, 0x1827, 0x1A28,
    0x1A29, 0x1A2A, 0x1A2B, 0x082C, 0x082C, 0xFFFF,
};

static u16 D_18C000_8017ADFC[] = {
    0x1C2D, 0x1E2E, 0x1E2F, 0x1E30, 0x1E31, 0x2032,
    0x2033, 0x2034, 0x2035, 0x083E, 0x083E, 0xFFFF,
};

static u16 D_18C000_8017AE14[] = {
    0x1C2D, 0x2236, 0x2237, 0x2238, 0x2239, 0x243A,
    0x243B, 0x243C, 0x243D, 0x083E, 0x083E, 0xFFFF,
};

static u16 D_18C000_8017AE2C[] = {
    0x0201, 0x263F, 0x2640, 0x2641, 0x0606, 0x0607, 0x0608,
    0x0609, 0x080A, 0x080B, 0x080C, 0x080D, 0x080D, 0xFFFF,
};

static u16 D_18C000_8017AE48[] = {
    0x0A0E, 0x2842, 0x2843, 0x2844, 0x0E13, 0x0E14, 0x0E15,
    0x0E16, 0x081F, 0x0820, 0x0821, 0x0822, 0x0822, 0xFFFF,
};

static u16 D_18C000_8017AE64[] = {
    0x0A0E, 0x2A45, 0x2A46, 0x2A47, 0x141B, 0x141C, 0x141D,
    0x141E, 0x081F, 0x0820, 0x0821, 0x0822, 0x0822, 0xFFFF,
};

static u16 D_18C000_8017AE80[] = {
    0x1623, 0x2C48, 0x2C49, 0x2C4A, 0x1A28, 0x1A29,
    0x1A2A, 0x1A2B, 0x082C, 0x082C, 0xFFFF, 0x0000,
};

static u16 D_18C000_8017AE98[] = {
    0x1C2D, 0x2E4B, 0x2E4C, 0x2E4D, 0x2032, 0x2033,
    0x2034, 0x2035, 0x083E, 0x083E, 0xFFFF, 0x0000,
};

static u16 D_18C000_8017AEB0[] = {
    0x1C2D, 0x304E, 0x304F, 0x3050, 0x243A, 0x243B,
    0x243C, 0x243D, 0x083E, 0x083E, 0xFFFF, 0x0000,
};

static s8 D_18C000_8017AEC8[] = {
    0,   0,   0,   0,   4,   -23, 8,  5,  30,  -17, 35, 8,  30,  -14, 18,
    4,   -32, -31, 0,   0,   -4,  -6, 8,  5,   22,  0,  35, 8,   22,  3,
    18,  4,   29,  22,  13,  11,  12, 7,  19,  12,  14, 14, 18,  4,   1,
    -25, 8,   5,   27,  -19, 35,  8,  27, -16, 18,  4,  -8, -26, 8,   5,
    24,  -17, 35,  8,   24,  -14, 18, 4,  23,  0,   27, 14, 18,  2,   21,
    11,  29,  -14, 34,  4,   21,  3,  34, 4,   28,  21, 12, 10,  26,  -16,
    34,  4,   23,  -14, 34,  4,   22, 3,  26,  10,
};

static u16* D_18C000_8017AF2C[] = {
    D_18C000_8017AD84, D_18C000_8017AD84, D_18C000_8017ADA4, D_18C000_8017ADC4,
    D_18C000_8017ADE4, D_18C000_8017ADFC, D_18C000_8017AE14,
};

static u16* D_18C000_8017AF48[] = {
    D_18C000_8017AE2C, D_18C000_8017AE2C, D_18C000_8017AE48, D_18C000_8017AE64,
    D_18C000_8017AE80, D_18C000_8017AE98, D_18C000_8017AEB0,
};

static WeaponAnimation D_18C000_8017AF64[] = {
    {D_18C000_8017AF48, D_18C000_8017AEC8, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
    {D_18C000_8017AF2C, D_18C000_8017AEC8, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
    {D_18C000_8017AF2C, D_18C000_8017AEC8, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
};

static u16 D_18C000_8017AF94[] = {
    0xFFF7,
    0xFFEE,
    0xFFF4,
    0xFFF2,
};

static u16 D_18C000_8017AF9C[] = {
    0xFFF8,
    0x000A,
    0xFFF7,
    0xFFF8,
};

static s16 D_18C000_8017AFA4[] = {
    282, 283, 284, 285, 286, 287, 288, 289, 290, 0,
};

static s16 D_18C000_8017AFB8[] = {
    290, 289, 288, 287, 286, 285, 284, 283, 282, 0,
};

static WeaponParams D_18C000_8017AFCC[] = {
    {1, 0, 0, 37, 0x8E0, 0x60, 0x00, 0x00, 0},
    {1, 1, 1, 32, 0x480, 0x60, 0x00, 0x00, 0},
    {0, 0, 0, 48, 0xE0, 0x60, 0x00, 0x00, 0},
    {0, 0, 1, 24, 0x2E0, 0x60, 0x00, 0x00, 0},
    {0, 0, 0, 37, 0x8E0, 0x60, 0x00, 0x00, 0},
    {0, 1, 1, 32, 0xC80, 0x60, 0x00, 0x00, 0},
    {1, 0, 0, 48, 0xF0, 0x60, 0x00, 0x00, 0},
    {1, 0, 0, 24, 0x600, 0x60, 0x00, 0x00, 0},
    {0, 1, 0, 40, 0x0, 0x60, 0x00, 0x00, 0},
    {1, 0, 1, 48, 0xAF0, 0x60, 0x00, 0x00, 0},
};

static u16* g_WeaponCluts[] = {
    D_18C000_8017AA44,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    WeaponAnimation* anim;
    s16 animIndex;
    Primitive* prim;
    s32 i;
    s16 x;
    s32 y;
    s32 x2;
    s32 offsetIndex;
    u8 brightness;
    u16* xValues;
    s32 primIndex;

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;

    animIndex = (self->params >> 8) & 0x7F;

    if (g_Player.timers[ALU_T_DARKMETAMORPH]) {
        animIndex = 2;
    }

    anim = &D_18C000_8017AF64[animIndex];

    if (PLAYER.ext.player.anim < anim->frameStart ||
        PLAYER.ext.player.anim >= (anim->frameStart + 7) ||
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

        primIndex = g_api.AllocPrimitives(PRIM_LINE_G2, 0xC);

        self->primIndex = primIndex;
        if (primIndex != -1) {
            self->flags |= FLAG_HAS_PRIMS;
            prim = &g_PrimBuf[self->primIndex];
            for (i = 0; i < 12; i++) {
                if (i <= 3) {
                    prim->r2 = rand() & 3;
                    prim->b2 = 1;
                }
                if (i < 7) {
                    prim->r2 = rand() & 7;
                    prim->b2 = 1;
                } else if (i & 1) {
                    prim->r2 = rand() & 0xF;
                    prim->b2 = 2;
                } else {
                    prim->r2 = rand() & 7;
                    prim->b2 = 1;
                }
                prim->r3 = i / 6;
                if (i == 11) {
                    prim->r2 = 0x18;
                    prim->r3 = 2;
                    prim->b2 = 3;
                }
                prim->r0 = prim->r1 = 255;
                prim->b0 = prim->b1 = prim->g0 = prim->g1 = rand() & 0x1F;

                prim->priority = PLAYER.zPriority;
                prim->drawMode = DRAW_UNK_200 | DRAW_UNK_100 | DRAW_HIDE;
                prim = prim->next;
            }
        }

        self->zPriority = PLAYER.zPriority - 2;
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        SetWeaponProperties(self, 0);

        if (self->attack >= 0x1E) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(56, 0), 0);
        }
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

    self->drawFlags = PLAYER.drawFlags;
    self->scaleY = PLAYER.scaleY;
    self->rotPivotY = PLAYER.rotPivotY;

    if (self->animCurFrame != 0xD && self->animCurFrame != 0x22 &&
        self->animCurFrame != 0x2C && self->animCurFrame != 0x3E) {
        return;
    }

    if (self->primIndex != -1) {
        i = 0;

        xValues = D_18C000_8017AF94;
        self->flags |= FLAG_HAS_PRIMS;
        prim = &g_PrimBuf[self->primIndex];

        for (; i < 12; i++) {
            switch (self->animCurFrame) {
            case 0xD:
                offsetIndex = 0;
                break;
            case 0x22:
                offsetIndex = 1;
                break;
            case 0x2C:
                offsetIndex = 2;
                break;
            case 0x3E:
                offsetIndex = 3;
                break;
            }

            x2 = -1;
            x = xValues[offsetIndex] - i;
            if (self->facingLeft != 0) {
                x = -x;
                x2 = 1;
            }
            prim->x2 = x2 + prim->x2;

            y = D_18C000_8017AF9C[offsetIndex] + (i / 6);

            prim->x0 = x + self->posX.i.hi;
            prim->x1 = prim->x0 + prim->x2;

            prim->y0 = y + self->posY.i.hi;
            prim->y1 = y + self->posY.i.hi + prim->r3;

            if (prim->r2 > prim->r3) {
                prim->r3 += prim->b2;
            }

            prim->drawMode &= ~DRAW_HIDE;
            prim = prim->next;
        }
    }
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

    config = &D_18C000_8017AFCC[params];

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
        prim->clut = clut + D_18C000_8017AFB8[self->ext.weapon.unk7E];
    } else {
        prim->clut = clut + D_18C000_8017AFA4[self->ext.weapon.unk7E];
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

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 56; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

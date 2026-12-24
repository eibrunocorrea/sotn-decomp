// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #54. Used by weapons:
// Gurthang, Unknown#195
#include "weapon_private.h"
#include "gen/w_054_1.h"
#include "gen/w_054_2.h"
#define g_Animset w_054_1
#define g_Animset2 w_054_2

static u16 D_17E000_8017AA44[N_ARRAY_PAL][COLORS_PER_PAL] = {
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

static u16 D_17E000_8017ACE4[] = {
    0x0201, 0x0402, 0x0403, 0x0404, 0x0405, 0x0606, 0x0607, 0x0608,
    0x0609, 0x080A, 0x080B, 0x080C, 0x080D, 0x080D, 0xFFFF, 0x0000,
};

static u16 D_17E000_8017AD04[] = {
    0x0A0E, 0x0C0F, 0x0C10, 0x0C11, 0x0C12, 0x0E13, 0x0E14, 0x0E15,
    0x0E16, 0x081F, 0x0820, 0x0821, 0x0822, 0x0822, 0xFFFF, 0x0000,
};

static u16 D_17E000_8017AD24[] = {
    0x0A0E, 0x1017, 0x1218, 0x1019, 0x121A, 0x141B, 0x141C, 0x141D,
    0x141E, 0x081F, 0x0820, 0x0821, 0x0822, 0x0822, 0xFFFF, 0x0000,
};

static u16 D_17E000_8017AD44[] = {
    0x1623, 0x1824, 0x1825, 0x1826, 0x1827, 0x1A28,
    0x1A29, 0x1A2A, 0x1A2B, 0x082C, 0x082C, 0xFFFF,
};

static u16 D_17E000_8017AD5C[] = {
    0x1C2D, 0x1E2E, 0x1E2F, 0x1E30, 0x1E31, 0x2032,
    0x2033, 0x2034, 0x2035, 0x083E, 0x083E, 0xFFFF,
};

static u16 D_17E000_8017AD74[] = {
    0x1C2D, 0x2236, 0x2237, 0x2238, 0x2239, 0x243A,
    0x243B, 0x243C, 0x243D, 0x083E, 0x083E, 0xFFFF,
};

static u16 D_17E000_8017AD8C[] = {
    0x0201, 0x263F, 0x2640, 0x2641, 0x0606, 0x0607, 0x0608,
    0x0609, 0x080A, 0x080B, 0x080C, 0x080D, 0x080D, 0xFFFF,
};

static u16 D_17E000_8017ADA8[] = {
    0x0A0E, 0x2842, 0x2843, 0x2844, 0x0E13, 0x0E14, 0x0E15,
    0x0E16, 0x081F, 0x0820, 0x0821, 0x0822, 0x0822, 0xFFFF,
};

static u16 D_17E000_8017ADC4[] = {
    0x0A0E, 0x2A45, 0x2A46, 0x2A47, 0x141B, 0x141C, 0x141D,
    0x141E, 0x081F, 0x0820, 0x0821, 0x0822, 0x0822, 0xFFFF,
};

static u16 D_17E000_8017ADE0[] = {
    0x1623, 0x2C48, 0x2C49, 0x2C4A, 0x1A28, 0x1A29,
    0x1A2A, 0x1A2B, 0x082C, 0x082C, 0xFFFF, 0x0000,
};

static u16 D_17E000_8017ADF8[] = {
    0x1C2D, 0x2E4B, 0x2E4C, 0x2E4D, 0x2032, 0x2033,
    0x2034, 0x2035, 0x083E, 0x083E, 0xFFFF, 0x0000,
};

static u16 D_17E000_8017AE10[] = {
    0x1C2D, 0x304E, 0x304F, 0x3050, 0x243A, 0x243B,
    0x243C, 0x243D, 0x083E, 0x083E, 0xFFFF, 0x0000,
};

static s8 D_17E000_8017AE28[] = {
    0,   0,   0,   0,   4,   -23, 8,  5,  30,  -17, 35, 8,  30,  -14, 18,
    4,   -32, -31, 0,   0,   -4,  -6, 8,  5,   22,  0,  35, 8,   22,  3,
    18,  4,   29,  22,  13,  11,  12, 7,  19,  12,  14, 14, 18,  4,   1,
    -25, 8,   5,   27,  -19, 35,  8,  27, -16, 18,  4,  -8, -26, 8,   5,
    24,  -17, 35,  8,   24,  -14, 18, 4,  23,  0,   27, 14, 18,  2,   21,
    11,  29,  -14, 34,  4,   21,  3,  34, 4,   28,  21, 12, 10,  26,  -16,
    34,  4,   23,  -14, 34,  4,   22, 3,  26,  10,
};

static u16* D_17E000_8017AE8C[] = {
    D_17E000_8017ACE4, D_17E000_8017ACE4, D_17E000_8017AD04, D_17E000_8017AD24,
    D_17E000_8017AD44, D_17E000_8017AD5C, D_17E000_8017AD74,
};

static u16* D_17E000_8017AEA8[] = {
    D_17E000_8017AD8C, D_17E000_8017AD8C, D_17E000_8017ADA8, D_17E000_8017ADC4,
    D_17E000_8017ADE0, D_17E000_8017ADF8, D_17E000_8017AE10,
};

static WeaponAnimation D_17E000_8017AEC4[] = {
    {D_17E000_8017AEA8, D_17E000_8017AE28, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
    {D_17E000_8017AE8C, D_17E000_8017AE28, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
    {D_17E000_8017AE8C, D_17E000_8017AE28, 0, SFX_WEAPON_SWISH_B, 0x41, 4, 0},
};

static u16 D_17E000_8017AEF4[] = {
    0xFFF7,
    0xFFEE,
    0xFFF4,
    0xFFF2,
};

static u16 D_17E000_8017AEFC[] = {
    0xFFF8,
    0x000A,
    0xFFF7,
    0xFFF8,
};

static u16* g_WeaponCluts[] = {
    D_17E000_8017AA44,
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

    anim = &D_17E000_8017AEC4[animIndex];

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

        if (animIndex) {
            if (g_Player.timers[ALU_T_DARKMETAMORPH]) {
                self->attack *= 2;
            }
            if (g_Player.timers[ALU_T_DARKMETAMORPH] < 0x38) {
                g_Player.timers[ALU_T_DARKMETAMORPH] = 0x38;
                if (animIndex == 1) {
                    g_api.CreateEntFactoryFromEntity(
                        self, FACTORY(61, 0x11), 0);
                }
            }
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

        xValues = D_17E000_8017AEF4;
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

            y = D_17E000_8017AEFC[offsetIndex] + (i / 6);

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

s32 func_ptr_80170004(Entity* self) {}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 54; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

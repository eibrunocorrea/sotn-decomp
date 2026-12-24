// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #39. Used by weapons:
// Were Bane, Unknown#190
#include "weapon_private.h"
#include "gen/w_039_1.h"
#include "gen/w_039_2.h"
#define g_Animset w_039_1
#define g_Animset2 w_039_2
#include "sfx.h"

static u16 D_115000_8017AC08[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x0421, 0x18C6, 0x2D6B, 0x4210, 0x56B5, 0x6739, 0x7FFF, 0x2173,
     0x2E18, 0x433C, 0x70E5, 0x6D0A, 0x6D2F, 0x6954, 0x699A},
    {0x0000, 0x08C0, 0x10C0, 0x18C0, 0x20C0, 0x28C0, 0x30C0, 0x38C0, 0x40C0,
     0x48C0, 0x50C0, 0x58C0, 0x60C0, 0x68C0, 0x70C0, 0x78C0},
    {0x0000, 0x08C0, 0x10C0, 0x18C0, 0x20C0, 0x28C0, 0x30C0, 0x38C0, 0x40C0,
     0x48C0, 0x50C0, 0x58C0, 0x60C0, 0x68C0, 0x70C0, 0x78C0},
    {0x0000, 0x08C0, 0x10C0, 0x18C0, 0x20C0, 0x28C0, 0x30C0, 0x38C0, 0x40C0,
     0x48C0, 0x50C0, 0x58C0, 0x60C0, 0x68C0, 0x70C0, 0x78C0},
    {0x0000, 0x0900, 0x1100, 0x1900, 0x2100, 0x2900, 0x3100, 0x3900, 0x4100,
     0x4900, 0x5100, 0x5900, 0x6100, 0x6900, 0x7100, 0x7900},
};

static u16 D_115000_8017ACA8[] = {
    0x0201, 0x0402, 0x0403, 0x0404, 0x0605, 0x0806, 0x0807, 0x0808,
    0x0809, 0x020A, 0x020B, 0x020C, 0x020D, 0x020E, 0x020F, 0xFFFF,
};

static u16 D_115000_8017ACC8[] = {
    0x0210, 0x0A11, 0x0A12, 0x0A13, 0x0C14, 0x0E15, 0x0E16, 0x0E17,
    0x0E18, 0x0219, 0x021A, 0x0225, 0x0226, 0x0227, 0x0228, 0xFFFF,
};

static u16 D_115000_8017ACE8[] = {
    0x0210, 0x0A1B, 0x0A1C, 0x0A1D, 0x101E, 0x121F, 0x1220, 0x1221,
    0x1222, 0x0223, 0x0224, 0x0225, 0x0226, 0x0227, 0x0228, 0xFFFF,
};

static u16 D_115000_8017AD08[] = {
    0x0229, 0x142A, 0x142B, 0x142C, 0x162D, 0x182E, 0x182F,
    0x1830, 0x1831, 0x0232, 0x0233, 0x0234, 0xFFFF, 0x0000,
};

static u16 D_115000_8017AD24[] = {
    0x0235, 0x1A36, 0x1A37, 0x1A38, 0x1C39, 0x1E3A, 0x1E3B,
    0x1E3C, 0x1E3D, 0x023E, 0x023F, 0x0247, 0xFFFF, 0x0000,
};

static u16 D_115000_8017AD40[] = {
    0x0235, 0x1A36, 0x1A37, 0x1A38, 0x2040, 0x2241, 0x2242,
    0x2243, 0x2244, 0x0245, 0x0246, 0x0247, 0xFFFF, 0x0000,
};

static s8 D_115000_8017AD5C[] = {
    0,  0,  0,  0,   -32, -31, 0,  0,   3,  -24, 5,  4, 16, -14, 32, 3, 26, -14,
    23, 2,  -5, -5,  5,   4,   9,  3,   33, 3,   20, 3, 22, 2,   5,  9, 13, 10,
    16, 19, 18, 8,   -3,  -21, 6,  7,   14, -16, 32, 3, 25, -16, 22, 3, -9, -23,
    5,  8,  16, -15, 27,  4,   23, -14, 20, 3,   18, 1, 23, 10,  24, 4, 18, 10,
};

static u16* D_115000_8017ADA4[] = {
    D_115000_8017ACA8, D_115000_8017ACA8, D_115000_8017ACC8, D_115000_8017ACE8,
    D_115000_8017AD08, D_115000_8017AD24, D_115000_8017AD40,
};

static WeaponAnimation D_115000_8017ADC0[] = {
    {D_115000_8017ADA4, D_115000_8017AD5C, 0, SFX_WEAPON_SWISH_B, 0xAE, 4, 0},
    {D_115000_8017ADA4, D_115000_8017AD5C, 0, SFX_WEAPON_SWISH_B, 0xAE, 4, 0},
};

static u16* g_WeaponCluts[] = {
    D_115000_8017AC08,
    D_115000_8017AC08,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    WeaponAnimation* anim;
    s8 animIndex;

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;
    animIndex = (self->params & 0x7fff) >> 0x8;
    anim = &D_115000_8017ADC0[animIndex];

    if (PLAYER.ext.weapon.anim < anim->frameStart ||
        PLAYER.ext.weapon.anim >= (anim->frameStart + 7) || !g_Player.unk46) {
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
        self->flags = FLAG_UNK_20000 | FLAG_POS_PLAYER_LOCKED;
        self->zPriority = PLAYER.zPriority - 2;
        SetWeaponProperties(self, 0);

        self->step++;
    }

    self->ext.weapon.anim = PLAYER.ext.weapon.anim - anim->frameStart;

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

    if (animIndex != 0 && PLAYER.pose == 4 && PLAYER.poseTimer == 1) {
        g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x38, 0), 0);
    }
}

static s32 D_115000_8017BA28;
static s16 D_115000_8017BA2C[32];
static s16 D_115000_8017BA6C[32];

s32 func_ptr_80170004(Entity* self) {
    const int PrimCount = 32;
    Primitive* prim;
    s32 i;
    s16 x, y;
    s16 xPos, yPos;
    s16 xOffset, yOffset;
    s16 params;

    params = (self->params & 0x7fff) >> 8; // unused (for PSP)

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;

    if (!g_Player.unk46 || PLAYER.step_s != 0x5A) {
        DestroyEntity(self);
        return;
    }

    if (self->step == 0) {
        self->primIndex = g_api.AllocPrimitives(PRIM_LINE_G2, PrimCount);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }

        prim = &g_PrimBuf[self->primIndex];

        for (i = 0; i < PrimCount; i++) {
#if TARGET == TARGET_PSP
            prim->r0 = 0xBF;
            prim->r1 = i;
            prim->g0 = 0x3F;
            prim->g1 = i;
            prim->b0 = 0xFF;
            prim->b1 = i;
#else
            prim->r0 = 0xBF;
            prim->r1 = 0xBF;
            prim->g0 = 0x3F;
            prim->g1 = 0x3F;
            prim->b0 = 0xFF;
            prim->b1 = 0xFF;
#endif
            prim->r2 = (i * 2) + 1;
            prim->priority = PLAYER.zPriority + 4;
            prim->drawMode = DRAW_UNK_200 | DRAW_UNK_100 | DRAW_TPAGE2 |
                             DRAW_TPAGE | DRAW_HIDE | DRAW_TRANSP;
            prim = prim->next;
        }

        self->flags = FLAG_HAS_PRIMS | FLAG_POS_PLAYER_LOCKED | FLAG_UNK_20000;
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        self->enemyId = self->ext.weapon.parent->enemyId;
        D_115000_8017BA28 = 40;
        self->hitboxWidth = 24;
        self->hitboxHeight = 10;
        self->hitboxOffX = 38;
        self->hitboxOffY = -12;
        self->step++;
    } else {
        if ((D_115000_8017BA28 & 7) == 7) {
            g_api.PlaySfx(SFX_ANIME_SWORD_B);
        }

        if (--D_115000_8017BA28 == 0) {
            g_api.PlaySfx(SFX_VO_ALU_ATTACK_C);
            DestroyEntity(self);
            return;
        }
    }

    prim = &g_PrimBuf[self->primIndex];

    xPos = 34;
    yPos = -14;

    if (PLAYER.facingLeft) {
        xPos = -xPos;
    }

    x = PLAYER.posX.i.hi + xPos;
    y = PLAYER.posY.i.hi + yPos;

    if (PLAYER.drawFlags & ENTITY_SCALEY) {
        y -= 3;
    }

    for (i = 0; i < PrimCount; i++) {
        switch (prim->r3) {
        case 0:
            if (--prim->r2 == 0) {
                if (i == 0) {
                    xPos = x + (rand() % 24) - 12;
                    yPos = (y + (rand() % 18)) - 9;

                    if (!PLAYER.facingLeft) {
                        prim->x0 = xPos - 16;
                        prim->x1 = xPos + 16;
                    } else {
                        prim->x0 = xPos + 16;
                        prim->x1 = xPos - 16;
                    }
                    prim->y1 = yPos;
                    prim->y0 = yPos;
                    D_115000_8017BA2C[i] = prim->x1;
                    D_115000_8017BA6C[i] = prim->y1;
                    prim->drawMode &= ~DRAW_HIDE;
                    prim->r2 = 9;
                    prim->r3++;
                } else {
                    if (i & 1) {
                        xPos = x + (rand() % 24) - 12;
                        yPos = y + (rand() % 18) - 9;
                        if (!PLAYER.facingLeft) {
                            prim->x0 = D_115000_8017BA2C[i - 1];
                            prim->x1 = xPos - 16;
                        } else {
                            prim->x0 = D_115000_8017BA2C[i - 1];
                            prim->x1 = xPos + 16;
                        }
                        prim->y0 = D_115000_8017BA6C[i - 1];
                        prim->y1 = yPos;
                        D_115000_8017BA2C[i] = prim->x1;
                        D_115000_8017BA6C[i] = prim->y1;
                        prim->drawMode &= ~DRAW_HIDE;
                        prim->r2 = 9;
                        prim->r3++;
                    } else {
                        xPos = x + (rand() % 24) - 12;
                        yPos = y + (rand() % 18) - 9;
                        if (!PLAYER.facingLeft) {
                            prim->x0 = D_115000_8017BA2C[i - 1];
                            prim->x1 = xPos + 16;
                        } else {
                            prim->x0 = D_115000_8017BA2C[i - 1];
                            prim->x1 = xPos - 16;
                        }
                        prim->y1 = yPos;
                        prim->y0 = D_115000_8017BA6C[i - 1];

                        D_115000_8017BA2C[i] = prim->x1;
                        D_115000_8017BA6C[i] = prim->y1;
                        prim->drawMode &= ~DRAW_HIDE;
                        prim->r2 = 9;
                        prim->r3++;
                    }
                }
            }
            break;
        case 1:
            if (--prim->r2 == 0) {
                prim->r3++;
                prim->drawMode |= DRAW_HIDE;
            }
            break;
        }
        prim = prim->next;
    }
}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 39; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

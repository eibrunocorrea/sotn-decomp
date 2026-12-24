// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #20. Used by weapons:
// Karma Coin
#include "weapon_private.h"
#include "gen/w_020_1.h"
#include "gen/w_020_2.h"
#define g_Animset w_020_1
#define g_Animset2 w_020_2
#include "sfx.h"

static u16 D_90000_8017A630[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x86E1, 0x9D2A, 0x9971, 0xA5F5, 0xB277, 0xC2F8, 0xDB59, 0xB238,
     0x90C4, 0xA128, 0xB1AD, 0xCA50, 0xE96F, 0xDAD5, 0xE77A},
    {0x0000, 0x8020, 0x8421, 0x8441, 0x8842, 0x8C63, 0x9084, 0x98C6, 0xA529,
     0xB18C, 0xBDEF, 0xCA52, 0xDAD6, 0xE739, 0xF39C, 0xFFFF},
    {0x0000, 0x9CA5, 0xA4E7, 0xAD29, 0xB56B, 0xBDAD, 0xC1CF, 0xCA11, 0xD253,
     0xDA95, 0xE2D7, 0xFC00, 0xA938, 0xBDD8, 0x8C63, 0x9884},
    {0x0000, 0x8400, 0x8820, 0x8C21, 0x9041, 0x9442, 0x9863, 0x9C84, 0xD460,
     0xECC0, 0xF180, 0xF604, 0xFA85, 0xFF4B, 0xFFD5, 0xFFFF},
    {0x0000, 0x8426, 0x910E, 0x9973, 0x9DF9, 0xAA7E, 0xBEDE, 0xD73D, 0x8421,
     0x9083, 0xA528, 0xB5AC, 0xCA51, 0xDAD5, 0xEF7A, 0xFFFE},
    {0x0000, 0x9CA5, 0xA4E7, 0xAD29, 0xB56B, 0xBDAD, 0xC1CF, 0xCA11, 0xD253,
     0xDA95, 0xE2D7, 0xFC00, 0x8235, 0x82BB, 0x8C63, 0x9884},
    {0x0000, 0xCC84, 0xB4A5, 0xBCE7, 0xC529, 0xCD4B, 0xD58D, 0xD1F0, 0xCE74,
     0xCAD7, 0xCB5B, 0xFC00, 0x8C7F, 0x8C7F, 0xFC63, 0xE463},
    {0x0000, 0x90E5, 0x8C88, 0x90A8, 0x98C8, 0x9CE8, 0xA508, 0xA52A, 0x98E9,
     0x8421, 0x8842, 0x8C63, 0x94A5, 0x98C6, 0x9CE7, 0xA529},
    {0x0000, 0xA2A9, 0xA0E7, 0xB150, 0xC5B3, 0xCA36, 0xCEB9, 0xD33B, 0xC218,
     0x9083, 0xA528, 0xADAC, 0xBA51, 0xF16B, 0xDAD5, 0xEF7A},
    {0x0000, 0xC802, 0xC804, 0xC806, 0xC808, 0xC80A, 0xC80C, 0xC80E, 0xC810,
     0xC812, 0xC814, 0xC816, 0xC818, 0xC81A, 0xC81C, 0xC81E},
    {0x0000, 0xD002, 0xD004, 0xD006, 0xD008, 0xD00A, 0xD00C, 0xD00E, 0xD010,
     0xD012, 0xD014, 0xD016, 0xD018, 0xD01A, 0xD01C, 0xD01E},
    {0x0000, 0xD802, 0xD804, 0xD806, 0xD808, 0xD80A, 0xD80C, 0xD80E, 0xD810,
     0xD812, 0xD814, 0xD816, 0xD818, 0xD81A, 0xD81C, 0xD81E},
    {0x0000, 0xE002, 0xE004, 0xE006, 0xE008, 0xE00A, 0xE00C, 0xE00E, 0xE010,
     0xE012, 0xE014, 0xE016, 0xE018, 0xE01A, 0xE01C, 0xE01E},
    {0x0000, 0xE802, 0xE804, 0xE806, 0xE808, 0xE80A, 0xE80C, 0xE80E, 0xE810,
     0xE812, 0xE814, 0xE816, 0xE818, 0xE81A, 0xE81C, 0xE81E},
    {0x0000, 0xF002, 0xF004, 0xF006, 0xF008, 0xF00A, 0xF00C, 0xF00E, 0xF010,
     0xF012, 0xF014, 0xF016, 0xF018, 0xF01A, 0xF01C, 0xF01E},
    {0x0000, 0xF802, 0xF804, 0xF806, 0xF808, 0xF80A, 0xF80C, 0xF80E, 0xF810,
     0xF812, 0xF814, 0xF816, 0xF818, 0xF81A, 0xF81C, 0xF81E},
    {0x0000, 0x0042, 0x0044, 0x0046, 0x0048, 0x004A, 0x004C, 0x004E, 0x0050,
     0x0052, 0x0054, 0x0056, 0x0058, 0x005A, 0x005C, 0x005E},
};

static AnimationFrame D_90000_8017A850[] = {
    POSE(4, 1, 0), POSE(4, 2, 0), POSE(4, 3, 0), POSE(4, 4, 0), POSE_LOOP(0),
};

static AnimationFrame D_90000_8017A864[] = {
    POSE(4, 5, 0),  POSE(4, 6, 0),  POSE(4, 7, 0),  POSE(4, 8, 0),
    POSE(3, 5, 0),  POSE(3, 6, 0),  POSE(3, 7, 0),  POSE(3, 8, 0),
    POSE(2, 5, 0),  POSE(2, 6, 0),  POSE(2, 7, 0),  POSE(2, 8, 0),
    POSE(3, 9, 0),  POSE(3, 10, 0), POSE(3, 11, 0), POSE(2, 9, 0),
    POSE(2, 10, 0), POSE(2, 11, 0), POSE(2, 9, 0),  POSE(2, 10, 0),
    POSE(2, 11, 0), POSE(1, 9, 0),  POSE(1, 10, 0), POSE(1, 11, 0),
    POSE_END,
};

static AnimationFrame D_90000_8017A8C8[] = {
    POSE(32, 10, 0),
    POSE(64, 12, 0),
    POSE(24, 10, 0),
    POSE_END,
};

static AnimationFrame D_90000_8017A8D8[] = {
    POSE(32, 10, 0),
    POSE(64, 13, 0),
    POSE(24, 10, 0),
    POSE_END,
};

static AnimationFrame D_90000_8017A8E8[] = {
    POSE(1, 25, 8), POSE(1, 26, 8), POSE(1, 27, 8), POSE(1, 14, 2),
    POSE(1, 15, 3), POSE(1, 16, 4), POSE(1, 17, 5), POSE(1, 18, 6),
    POSE(1, 19, 6), POSE(1, 20, 7), POSE(1, 21, 7), POSE(1, 22, 3),
    POSE_END,
};

static AnimationFrame D_90000_8017A91C[] = {
    POSE(1, 30, 0),
    POSE(1, 31, 0),
    POSE(1, 32, 0),
    POSE_LOOP(0),
};

static AnimationFrame D_90000_8017A92C[] = {
    POSE(5, 23, 0), POSE(4, 24, 0), POSE(3, 25, 0), POSE(3, 26, 0),
    POSE(3, 27, 0), POSE(3, 28, 0), POSE(3, 25, 0), POSE(5, 24, 0),
    POSE(7, 23, 0), POSE_LOOP(0),
};

static AnimationFrame D_90000_8017A954[] = {
    POSE(2, 34, 0), POSE(2, 35, 0), POSE(2, 36, 0), POSE(2, 37, 0),
    POSE(2, 38, 0), POSE(2, 39, 0), POSE(2, 40, 0), POSE(2, 41, 0),
    POSE(3, 34, 0), POSE(3, 35, 0), POSE(3, 36, 0), POSE(3, 37, 0),
    POSE(3, 38, 0), POSE(3, 39, 0), POSE(3, 40, 0), POSE(3, 41, 0),
    POSE(4, 34, 0), POSE(4, 35, 0), POSE(4, 36, 0), POSE(4, 37, 0),
    POSE(4, 38, 0), POSE(5, 39, 0), POSE(5, 40, 0), POSE(5, 41, 0),
    POSE(5, 34, 0), POSE(6, 35, 0), POSE(6, 36, 0), POSE(6, 37, 0),
    POSE(7, 38, 0), POSE(8, 39, 0), POSE(9, 40, 0), POSE(25, 41, 0),
    POSE_LOOP(0),
};

static AnimationFrame D_90000_8017A9D8[] = {
    POSE(128, 33, 0),
    POSE_LOOP(0),
};

static FrameProperty D_90000_8017A9E0[] = {
    {0, 0, 0, 0},     {-12, -12, 0, 0}, {0, -13, 16, 16},   {-68, 51, 0, 0},
    {-1, -33, 8, 36}, {0, -33, 12, 36}, {-1, -101, 7, 102}, {1, 84, 7, 30},
    {-19, -19, 0, 0}, {-64, -3, 0, 0},  {-45, -76, 0, 0},   {-15, -15, 0, 0},
};

static u16 D_90000_8017AA10[] = {
    0x8110, 0x8117, 0x8118, 0x8110, 0x0003, 0x0000,
};

static u8 D_90000_8017AA1C[] = {
    0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00, 0x00, 0x08,
    0x10, 0x00, 0x00, 0x10, 0x10, 0x00, 0x00, 0x10, 0x18, 0x00, 0x00, 0x18,
    0x18, 0x00, 0x00, 0x18, 0x20, 0x00, 0x00, 0x20, 0x20, 0x00, 0x00, 0x20,
    0x28, 0x00, 0x00, 0x28, 0x28, 0x00, 0x00, 0x28, 0x30, 0x00, 0x00, 0x30,
    0x30, 0x00, 0x00, 0x30, 0x38, 0x00, 0x00, 0x38, 0x38, 0x00, 0x00, 0x38,
    0x40, 0x00, 0x00, 0x40, 0x40, 0x00, 0x00, 0x40, 0x48, 0x00, 0x00, 0x48,
    0x48, 0x00, 0x00, 0x48, 0x50, 0x00, 0x00, 0x50, 0x50, 0x00, 0x00, 0x50,
    0x58, 0x00, 0x00, 0x58, 0x58, 0x00, 0x00, 0x58, 0x58, 0x08, 0x00, 0x60,
    0x58, 0x08, 0x00, 0x60, 0x58, 0x10, 0x00, 0x68, 0x58, 0x10, 0x00, 0x68,
    0x58, 0x18, 0x08, 0x68, 0x58, 0x18, 0x08, 0x68, 0x58, 0x20, 0x10, 0x68,
    0x58, 0x20, 0x10, 0x68, 0x58, 0x28, 0x18, 0x68, 0x58, 0x28, 0x18, 0x68,
    0x58, 0x30, 0x20, 0x68, 0x58, 0x30, 0x20, 0x68, 0x58, 0x38, 0x28, 0x68,
    0x58, 0x38, 0x28, 0x68, 0x58, 0x40, 0x30, 0x68, 0x58, 0x40, 0x30, 0x68,
    0x58, 0x48, 0x38, 0x68, 0x58, 0x48, 0x38, 0x68, 0x58, 0x50, 0x40, 0x68,
    0x58, 0x50, 0x40, 0x68, 0x58, 0x58, 0x48, 0x68, 0x58, 0x58, 0x48, 0x68,
    0x58, 0x60, 0x50, 0x68, 0x58, 0x60, 0x50, 0x68, 0x58, 0x68, 0x58, 0x68,
};

static s32 D_90000_8017AADC[] = {
    0x0,    0x100,  0x200,  0x300,  0x400,  0x500,  0x600,  0x700,  0x800,
    0x900,  0xA00,  0xB00,  0xC00,  0xD00,  0xE00,  0xF00,  0x1000, 0x1100,
    0x1200, 0x1300, 0x1400, 0x1500, 0x1600, 0x1700, 0x1800, 0x1900,
};

static s32 D_90000_8017AB44[] = {
    0x50, 0x44, 0x3C, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0,  0x0,  0x0,  0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
};

static u16* g_WeaponCluts[] = {
    D_90000_8017A630,
    D_90000_8017A630,
};

#include "shared.h"

static s32 D_90000_8017C238;

void EntityWeaponAttack(Entity* self) {
    Collider sp10;
    Entity* child;
    Primitive* prim;

    u16 var_s4;
    s16 angle_s3;
    s32 var_s2;
    u8* var_s1;

    s16 xVar;
    s16 yVar;

    s16 xOffset;
    s16 yOffset;
    s16 sp6a;
    s16 sp68;
    s16 sp66;
    s16 sp64;
    s16 sp62;
    u16 sp60;
    s16 var_s8;
    s16 var_s7;

    sp60 = D_90000_8017AA10[g_GameTimer % 3] % 0x8000;
    var_s4 = 0;
    if (g_HandId != 0) {
        sp60 += 0x18;
        var_s4 += 0x80;
    }
    switch (self->step) {
    default:
        return;
    case 0:
        self->primIndex = g_api.AllocPrimitives(PRIM_G4, 0x1A);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        prim = &g_PrimBuf[self->primIndex];
        prim->drawMode = DRAW_HIDE;
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->palette = PAL_UNK_110;
        self->unk5A = 0x64;
        if (g_HandId != 0) {
            self->animSet += 2;
            self->palette += 0x18;
            self->unk5A += 2;
        }
        self->zPriority = PLAYER.zPriority - 2;
        self->facingLeft = PLAYER.facingLeft;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_HAS_PRIMS | FLAG_UNK_100000;
        self->anim = D_90000_8017A850;
        SetSpeedX((rand() & 0x3FFF) + 0xE000);
        self->velocityY = FIX(-4.0);
        self->facingLeft = 0;
        DestroyEntityWeapon(1);
        self->step += 1;
        return;
    case 1:
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        self->velocityY += FIX(0.15625);
        xOffset = 0;
        yOffset = 1;
        xVar = self->posX.i.hi + xOffset;
        yVar = self->posY.i.hi + yOffset;
        g_api.CheckCollision(xVar, yVar, &sp10, 0);
        if (sp10.effects & EFFECT_SOLID) {
            self->posY.i.hi += sp10.unk18;
            self->poseTimer = self->pose = 0;
            self->anim = D_90000_8017A864;
            g_api.PlaySfx(SFX_GOLD_PICKUP);
            self->step += 1;
            return;
        }
        xOffset = 4;
        if (self->velocityX < 0) {
            xOffset = -xOffset;
        }
        yOffset = 0;
        xVar = self->posX.i.hi + xOffset;
        yVar = self->posY.i.hi + yOffset;
        g_api.CheckCollision(xVar, yVar, &sp10, 0);
        if (sp10.effects & EFFECT_SIDE) {
            if (xOffset < 0) {
                self->posX.i.hi += sp10.unkC;
            } else {
                self->posX.i.hi += sp10.unk4;
            }
            self->velocityX = -(self->velocityX / 2);
        }
        xOffset = 0;
        yOffset = -8;
        xVar = self->posX.i.hi + xOffset;
        yVar = self->posY.i.hi + yOffset;
        g_api.CheckCollision(xVar, yVar, &sp10, 0);
        if (sp10.effects & EFFECT_SOLID) {
            self->posY.i.hi += sp10.unk20 + 1;
            self->velocityY = FIX(1.0);
            self->velocityX = self->velocityX / 2;
        }
        return;
    case 2:
        if (((self->pose % 8) == 5) && (self->poseTimer == 1)) {
            g_api.PlaySfxVolPan(SFX_GOLD_PICKUP,
                                D_90000_8017AB44[self->ext.karmacoin.unk84], 0);
            self->ext.karmacoin.unk84++;
        }
        if (self->poseTimer < 0) {
            self->poseTimer = self->pose = 0;
            // This appears to be the actual Karma Coin coin-flip, deciding
            // heads/tails
            if (rand() & 1) {
                // Heads
                self->anim = D_90000_8017A8C8;
            } else {
                // Tails
                self->anim = D_90000_8017A8D8;
            }
            self->step += 1;
        }
        return;
    case 3:
        if ((self->pose == 1) && (self->poseTimer == 0x38)) {
            // Useless if-statement
            if (self->anim == D_90000_8017A8C8) {
                g_api.PlaySfx(SFX_KARMA_COIN_JINGLE);
            } else {
                g_api.PlaySfx(SFX_KARMA_COIN_JINGLE);
            }
        }
        if (self->poseTimer < 0) {
            // Tails: A small head pops up, and lightning strikes the coin
            if (self->anim == D_90000_8017A8D8) {
                g_Player.timers[ALU_T_USE_SUBWPN] = 4;
                self->anim = D_90000_8017A8E8;
                self->poseTimer = self->pose = 0;
                self->zPriority = 0x1B6;
                self->flags &= ~FLAG_UNK_100000;
                g_api.func_80118C28(7);
                g_api.PlaySfx(SFX_THUNDER_B);
                SetWeaponProperties(self, 0);
                self->step = 4;
            } else {
                // Heads: A giant angelic figure appears, with a soul-steal
                // effect. Not clear what part of the function triggers
                // soul-steal.
                g_Player.timers[12] = 4;
                self->drawFlags = ENTITY_BLINK;
                self->blendMode = BLEND_TRANSP | BLEND_ADD;
                self->posY.i.hi = 0;
                self->posX.i.hi = 0x80;
                self->zPriority = 0x1BA;
                self->animCurFrame = 0x1D;
                self->flags &= ~(FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000);
                self->ext.karmacoin.timer = 0xE0;
                self->opacity = 0x80;
                g_api.func_80118C28(8);
                g_api.PlaySfx(SFX_TRANSFORM_3X);
                prim = &g_PrimBuf[self->primIndex];
                prim->r0 = prim->g0 = prim->b0 = 0x5F;
                prim->r1 = prim->g1 = prim->b1 = 0x5F;
                prim->r2 = prim->g2 = prim->b2 = 0x1F;
                prim->r3 = prim->g3 = prim->b3 = 0x1F;
                prim->priority = 0x1BC;
                prim = prim->next;

                prim->x0 = prim->x2 = 0x54;
                prim->x1 = prim->x3 = 0xAC;
                prim->y0 = prim->y1 = 0x30;
                prim->y2 = prim->y3 = 0x98;
                prim->v0 = prim->v1 = var_s4;
                prim->v2 = prim->v3 = var_s4 + 0x67;
                prim->u0 = prim->u2 = 0x80;
                prim->u1 = prim->u3 = 0x80 + 0x57;
                prim->type = PRIM_GT4;
                prim->priority = 0x1B4;

                prim->drawMode = DRAW_HIDE;
                prim->tpage = 0x19;
                prim->clut = sp60;
                prim = prim->next;
                var_s1 = D_90000_8017AA1C;
                for (var_s2 = 0; var_s2 < 24; var_s2++) {
                    prim->x0 = *var_s1++;
                    prim->u0 = prim->x0 + 0x80;
                    prim->x0 += 0x54;
                    prim->y0 = *var_s1++;
                    prim->v0 = var_s4 + prim->y0;
                    prim->y0 += 0x30;
                    prim->x2 = *var_s1++;
                    prim->u2 = prim->x2 + 0x80;
                    prim->x2 += 0x54;
                    prim->y2 = *var_s1++;
                    prim->v2 = var_s4 + prim->y2;
                    prim->y2 += 0x30;
                    prim->x1 = *var_s1++;
                    prim->u1 = prim->x1 + 0x80;
                    prim->x1 += 0x54;
                    prim->y1 = *var_s1++;
                    prim->v1 = var_s4 + prim->y1;
                    prim->y1 += 0x30;
                    prim->x3 = *var_s1++;
                    prim->u3 = prim->x3 + 0x80;
                    prim->x3 += 0x54;
                    prim->y3 = *var_s1++;
                    prim->v3 = var_s4 + prim->y3;
                    prim->y3 += 0x30;
                    prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 =
                        prim->b1 = prim->r2 = prim->g2 = prim->b2 = prim->r3 =
                            prim->g3 = prim->b3 = 0x80;
                    prim->type = PRIM_GT4;
                    prim->priority = 0x1B6;
                    prim->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_HIDE |
                                     DRAW_COLORS | DRAW_TRANSP;
                    prim->tpage = 0x19;
                    prim->clut = sp60;
                    prim = prim->next;
                }
                self->ext.karmacoin.unk8A = 0x40;
                self->ext.karmacoin.unk90 = 0;
                self->ext.karmacoin.unk92 = self->ext.karmacoin.unk94 = 0x100;
                self->ext.karmacoin.unk7E = 0x20;
                self->attack = 4;
                self->attackElement = ELEMENT_HIT;
                self->hitboxState = 0x82;
                self->nFramesInvincibility = 0x50;
                self->stunFrames = 4;
                self->hitEffect = 2;
                self->entityRoomIndex = 0;
                g_api.func_80118894(self);
                self->step = 5;
            }
        }
        return;
    case 4:
        if (self->poseTimer < 0) {
            DestroyEntity(self);
            return;
        }
        g_api.UpdateAnim(D_90000_8017A9E0, NULL);
        return;
    case 5:
        if (!(g_GameTimer & 3)) {
            self->ext.karmacoin.unk7E++;
        }
        if (self->ext.karmacoin.unk7E >= 0x61) {
            self->ext.karmacoin.unk7E = 0x60;
        }
        self->ext.karmacoin.unk90 += 8;
        if (self->ext.karmacoin.unk90 > 0x120) {
            self->ext.karmacoin.unk90 = 0x120;
        }
        self->ext.karmacoin.unk92 -= 4;
        if (self->ext.karmacoin.unk92 < 0x28) {
            self->ext.karmacoin.unk92 = 0x28;
            child =
                g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x54, 0), 0);
            self->step++;
        }
        self->ext.karmacoin.unk94 = self->ext.karmacoin.unk92;
        break;

    case 6:
        if (!(g_GameTimer & 3)) {
            self->ext.karmacoin.unk7E++;
        }
        if (self->ext.karmacoin.unk7E >= 0x61) {
            self->ext.karmacoin.unk7E = 0x60;
        }
        --self->ext.karmacoin.unk92;
        if (self->ext.karmacoin.unk92 < 0) {
            prim = &g_PrimBuf[self->primIndex];
            prim = prim->next;
            prim->drawMode &= ~DRAW_HIDE;
            self->ext.karmacoin.unk92 = 0;
            self->step++;
        }
        self->ext.karmacoin.unk94 = self->ext.karmacoin.unk92;
        break;
    case 7:
        self->ext.karmacoin.unk90 -= 0x10;
        if (self->ext.karmacoin.unk90 < 0) {
            self->ext.karmacoin.unk90 = 0;
        }
        if (--self->ext.karmacoin.timer < 0) {
            self->step += 1;
        }
        if (!(g_GameTimer & 3)) {
            self->ext.karmacoin.unk7E++;
        }
        if (self->ext.karmacoin.unk7E >= 0x61) {
            self->ext.karmacoin.unk7E = 0x60;
        }
        prim = &g_PrimBuf[self->primIndex];
        if (!(self->ext.karmacoin.timer & 1) && (prim->b3 > 1)) {
            prim->b3--;
        }
        prim->r2 = prim->g2 = prim->b2 = prim->r3 = prim->g3 = prim->b3;
        break;
    case 8:
        self->drawFlags |= ENTITY_OPACITY;
        self->opacity--;
        if (self->opacity < 4) {
            self->opacity = 4;
        }
        prim = &g_PrimBuf[self->primIndex];
        if (prim->b1 > 8) {
            prim->b1 -= 2;
        }
        prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 = prim->b1;
        self->ext.karmacoin.unk90 += 0x10;
        if (self->ext.karmacoin.unk90 > 0x120) {
            prim = &g_PrimBuf[self->primIndex];
            prim = prim->next;
            prim->drawMode |= DRAW_HIDE;
            g_api.PlaySfx(SFX_TELEPORT_BANG_B);
            self->step += 1;
        }
        break;
    case 9:
        self->drawFlags |= ENTITY_OPACITY;
        self->opacity -= 2;
        if (self->opacity < 4) {
            self->opacity = 4;
        }
        prim = &g_PrimBuf[self->primIndex];
        if (prim->b1 >= 9) {
            prim->b1 -= 2;
        }
        prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 = prim->b1;
        self->ext.karmacoin.unk90 -= 8;
        if (self->ext.karmacoin.unk90 < 0) {
            self->ext.karmacoin.unk90 = 0;
        }
        self->ext.karmacoin.unk92 += 12;
        if (self->ext.karmacoin.unk92 > 0x200) {
            DestroyEntity(self);
            return;
        }
        self->ext.karmacoin.unk94 = self->ext.karmacoin.unk92;
        break;
    }
    prim = &g_PrimBuf[self->primIndex];
    prim->x0 = 0x74;
    prim->x1 = 0x8C;
    prim->x2 = 0x80 - self->ext.karmacoin.unk7E;
    prim->x3 = self->ext.karmacoin.unk7E + 0x80;
    prim->y0 = prim->y1 = 0;
    prim->y2 = prim->y3 = 0xF0;

    prim->drawMode =
        DRAW_DITHERING | DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;
    prim = prim->next;
    prim->clut = sp60;
    prim = prim->next;
    var_s1 = D_90000_8017AA1C;
    for (var_s2 = 0; var_s2 < 24; var_s2++) {
        prim->drawMode &= ~DRAW_HIDE;
        if (var_s2 == 0) {
            angle_s3 = D_90000_8017AADC[var_s2];
            yVar = -(rsin(angle_s3) >> 5) * self->ext.karmacoin.unk94 / 256;
            xVar = (rcos(angle_s3) >> 5) * self->ext.karmacoin.unk92 / 256;
            prim->x0 = *var_s1++;
            prim->x0 += xVar + 0x54;
            prim->y0 = *var_s1++;
            prim->y0 += yVar + 0x30;
            prim->x2 = *var_s1++;
            prim->x2 += xVar + 0x54;
            prim->y2 = *var_s1++;
            prim->y2 += yVar + 0x30;
        } else {
            prim->x0 = sp68;
            prim->y0 = sp66;
            prim->x2 = sp64;
            prim->y2 = sp62;
            var_s1 += 4;
        }
        var_s7 = D_90000_8017AADC[(var_s2 + 1) % 24];
        var_s8 = -(rsin(var_s7) >> 5) * self->ext.karmacoin.unk94 / 256;
        sp6a = (rcos(var_s7) >> 5) * self->ext.karmacoin.unk92 / 256;
        prim->x1 = *var_s1++;
        sp68 = prim->x1 += sp6a + 0x54;
        prim->y1 = *var_s1++;
        sp66 = prim->y1 += var_s8 + 0x30;
        prim->x3 = *var_s1++;
        sp64 = prim->x3 += sp6a + 0x54;
        prim->y3 = *var_s1++;
        sp62 = prim->y3 += var_s8 + 0x30;
        angle_s3 = D_90000_8017AADC[var_s2];
        prim->b0 = prim->b2 = prim->g0 = prim->g2 = prim->r0 = prim->r2 =
            ((rsin(angle_s3) + 0x1000) >> 6) * self->ext.karmacoin.unk90 / 256;
        angle_s3 = D_90000_8017AADC[(var_s2 + 1) % 24];
        prim->b1 = prim->b3 = prim->g1 = prim->g3 = prim->r1 = prim->r3 =
            ((rsin(angle_s3) + 0x1000) >> 6) * self->ext.karmacoin.unk90 / 256;
        D_90000_8017AADC[var_s2] += self->ext.karmacoin.unk8A;
        prim = prim->next;
    }
}

s32 func_ptr_80170004(Entity* self) {}

void func_ptr_80170008(Entity* self) {
    if (self->ext.weapon.parent->entityId == 0) {
        DestroyEntity(self);
        return;
    }
    if (self->step == 0) {
        self->animSet = self->ext.weapon.parent->animSet;
        self->unk5A = self->ext.weapon.parent->unk5A;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->zPriority = PLAYER.zPriority;

        if (D_90000_8017C238 % 4 == 1) {
            self->velocityX = FIX(8.0 / 128);
            self->velocityY = FIX(34.0 / 128);
            self->anim = D_90000_8017A9D8;
            self->posX.i.hi = 140;
            self->posY.i.hi = 100;
            self->zPriority = PLAYER.zPriority - 4;
        } else {
            self->zPriority = PLAYER.zPriority;
            self->anim = D_90000_8017A954;
            self->pose = rand() & 0x1F;
            self->posX.i.hi = (D_90000_8017C238 % 3) * 10 + 148;
            self->posY.i.hi = (D_90000_8017C238 % 3) * 10 + 76;
            self->velocityX = FIX(19.0 / 256); // strange, FIX is usually /128
            self->velocityY = (rand() & 0x1FFF) + FIX(0.25);
        }
        D_90000_8017C238++;
        self->step++;
    }
    self->palette = D_90000_8017AA10[g_GameTimer % 3];
    if (g_HandId != 0) {
        self->palette += 0x18;
    }
    self->posX.val += self->velocityX;
    self->posY.val += self->velocityY;
}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 20; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #47. Used by weapons:
// Dynamite
#include "weapon_private.h"
#include "gen/w_047_1.h"
#include "gen/w_047_2.h"
#define g_Animset w_047_1
#define g_Animset2 w_047_2
#include "sfx.h"

static u16 D_14D000_8017A228[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x8C25, 0x9C68, 0xA0CD, 0xAD30, 0xAD93, 0xADF6, 0xC699, 0xE800,
     0x8000, 0xA507, 0xB149, 0xBDAC, 0xCA0F, 0xD672, 0xE2D5},
    {0x0000, 0x84AB, 0x84D0, 0x8515, 0x855A, 0x899D, 0x8DDF, 0x963F, 0x9E9F,
     0xA6FF, 0xAF5F, 0xB7BF, 0xC3FF, 0xD7FF, 0xEBFF, 0xFFFF},
    {0x0000, 0x8CEF, 0x8D30, 0x9171, 0x95B3, 0x99F4, 0x9E35, 0xA277, 0xA6B8,
     0xAAFA, 0xB71B, 0xC35C, 0xD37C, 0xDF9D, 0xF3DE, 0xFFFF},
    {0x0000, 0x8CEF, 0x8D10, 0x9151, 0x9592, 0x99B3, 0x9DF4, 0xA235, 0xA677,
     0xAA97, 0xAEB8, 0xB2D9, 0xB6F9, 0xBB1A, 0xBF3B, 0xC35C},
    {0x0000, 0x88B0, 0x88F1, 0x8D33, 0x9175, 0x95B7, 0x95F8, 0x9A3A, 0x9E7C,
     0xA2BE, 0xB2DE, 0xC31E, 0xD35E, 0xDF9E, 0xEFDE, 0xFFFF},
    {0x0000, 0x88B0, 0x88D1, 0x8D13, 0x8D35, 0x9177, 0x9199, 0x95DB, 0x9A1D,
     0xA29D, 0xAF1E, 0xBB7E, 0xCB9E, 0xDFBE, 0xEFDE, 0xFFFF},
    {0x0000, 0x88B0, 0x88D1, 0x88F2, 0x8D14, 0x8D35, 0x9177, 0x9198, 0x95BA,
     0x95DB, 0x9A1D, 0xA25D, 0xAA9D, 0xB6FD, 0xBF3D, 0xCB9E},
    {0x0000, 0x8CEF, 0x8D30, 0x9171, 0x95B2, 0x99F3, 0x9E35, 0x9E58, 0x9E7B,
     0xA2BE, 0xAEDE, 0xBF1E, 0xCF5E, 0xDF9E, 0xEFDE, 0xFFFF},
    {0x0000, 0x8130, 0x8975, 0x91BA, 0x9DFF, 0xAA1F, 0xB21F, 0xBE3F, 0xCA5F,
     0xD29F, 0xDADF, 0xE31F, 0xE73F, 0xEF7F, 0xF7BF, 0xFFFF},
    {0x0000, 0x801F, 0x809F, 0x813F, 0x81BF, 0x825F, 0x82DF, 0x837F, 0x83FF,
     0x93FF, 0xA7FF, 0xB7FF, 0xCBFF, 0xDBFF, 0xEFFF, 0xFFFF},
    {0x0000, 0xB908, 0xBD09, 0xC12B, 0xC54D, 0xC94E, 0xCD70, 0xD192, 0xD5B4,
     0xD9D5, 0xE216, 0xE658, 0xEE99, 0xF2DB, 0xFB1C, 0xFF5E},
    {0x0000, 0xC908, 0xD129, 0xD96A, 0xE18C, 0xE5CD, 0xEDEF, 0xF210, 0xFA51,
     0xFE93, 0xFEB4, 0xFEF5, 0xFF16, 0xFF57, 0xFF78, 0xFFBA},
    {0x0000, 0x91A0, 0x95C0, 0x99E0, 0xA200, 0xA620, 0xAE40, 0xB260, 0xBA80,
     0xBEA0, 0xC6C0, 0xCF05, 0xDB4B, 0xE370, 0xEFB6, 0xFBFC},
    {0x0000, 0xB58B, 0xB18D, 0xB1B0, 0xB1D2, 0xB1F5, 0xB217, 0xB23A, 0xB25D,
     0xBA9D, 0xC6DD, 0xD31E, 0xDF3E, 0xEB7E, 0xF7BE, 0xFFFF},
    {0x0000, 0xB58B, 0xB18D, 0xB1AF, 0xB1D2, 0xADF3, 0xAA34, 0xA676, 0xA6B8,
     0xB2D9, 0xBF1A, 0xCB3B, 0xDB7C, 0xE79D, 0xF3DE, 0xFFFF},
    {0x0000, 0xB112, 0xB530, 0xBD4E, 0xC58D, 0xC9AB, 0xD1EA, 0xDA08, 0xE247,
     0xDE8A, 0xDACE, 0xD711, 0xD735, 0xD378, 0xCFBC, 0xCFFF},
    {0x0000, 0xC908, 0xC526, 0xC165, 0xC1A4, 0xBDC3, 0xBE02, 0xBA41, 0xBA80,
     0xBAA4, 0xBEE9, 0xC32D, 0xC352, 0xC796, 0xCBDB, 0xCFFF},
    {0x0000, 0xAD29, 0xB14A, 0xB56B, 0xB98C, 0xBDAD, 0xC5CE, 0xC9EF, 0xCE10,
     0xD231, 0xD652, 0xDE73, 0xE294, 0xE6B5, 0xEAD6, 0xF318},
};

static s16 D_14D000_8017A468[] = {
    -9, -8, -8, -7, -7, -6, -6, -5, -5, -4, -4, -3, -3, -2, -2, -1,
};

static s16 D_14D000_8017A488[] = {
    -20, -20, -21, -21, -22, -23, -23, -24,
    -24, -25, -25, -26, -26, -27, -27, -28,
};

static unsigned long D_14D000_8017A4A8[] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x0C00DEA5, 0x30000000, 0x09CD9937,
    0x63000000, 0x00990092, 0x25200000, 0x00000009, 0x92530000, 0x00000000,
    0x09263000, 0x00000000, 0x00936300, 0x00000000, 0x00092590, 0x00000000,
    0x00009900, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000,
};

static AnimationFrame D_14D000_8017A528[] = {
    POSE(2, 1, 0), POSE(2, 2, 0), POSE(2, 3, 0), POSE(2, 4, 0),
    POSE(2, 5, 0), POSE(2, 6, 0), POSE(2, 7, 0), POSE_END,
};

static u16* g_WeaponCluts[] = {
    D_14D000_8017A228,
    D_14D000_8017A228,
};

#include "shared.h"

static s32 D_14D000_8017B6A4;

void EntityWeaponAttack(Entity* self) {
    Collider collider;
    RECT rect;
    Primitive* prim;
    s32 unk84;
    s16 offsetX, offsetY;
    s32 i;
    s16 xVar, yVar;

    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->unk5A = 0x65;
        self->palette = PAL_UNK_110;
        self->ext.weapon_047.unk88 = 0;
        if (g_HandId != 0) {
            self->palette += 0x18;
            self->unk5A += 2;
            self->animSet += 2;
            self->ext.weapon_047.unk88 = 0x80;

            rect.x = 0x260;
            rect.w = 4;
            rect.h = 0x10;
            rect.y = 0x180;
            LoadImage(&rect, D_14D000_8017A4A8);
        } else {
            rect.x = 0x260;
            rect.w = 4;
            rect.h = 0x10;
            rect.y = 0x100;
            LoadImage(&rect, D_14D000_8017A4A8);
        }
        self->facingLeft = PLAYER.facingLeft;
        self->zPriority = PLAYER.zPriority - 6;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        if (rand() & 7) {
            self->primIndex = g_api.AllocPrimitives(PRIM_TILE, 0x20);
            if (self->primIndex != -1) {
                self->flags |= FLAG_HAS_PRIMS;
            }
        }
        if (self->flags & FLAG_HAS_PRIMS) {
            prim = &g_PrimBuf[self->primIndex];
            while (prim != NULL) {
                prim->r0 = 0x80;
                prim->g0 = 0x40;
                prim->b0 = 0;
                prim->u0 = prim->v0 = 1;
                prim->x1 = rand() & 0xF;
                prim->x2 = 0;
                prim->x3 = rand() & 0xF;
                prim->priority = self->zPriority - 4;
                prim->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_HIDE |
                                 DRAW_UNK02 | DRAW_TRANSP;
                prim = prim->next;
            }
        }
        self->velocityY = -FIX(2.5);
        SetSpeedX(rand() + FIX(1.5));
        self->posY.i.hi = PLAYER.posY.i.hi + PLAYER.hitboxOffY - 8;
        if (PLAYER.step != Player_Crouch) {
            self->posY.i.hi -= 6;
        }
        DestroyEntityWeapon(true);
        g_api.PlaySfx(SFX_WEAPON_SWISH_C);
        self->ext.weapon_047.unk7C = 0x80;
        D_14D000_8017B6A4 = 0;
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        self->step++;
        return;
    case 1:
        self->animCurFrame = 1;
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        if (self->velocityY < FIX(7)) {
            self->velocityY += FIX(0.125);
        }
        if (self->hitFlags) {
            self->velocityX = (self->velocityX * 2) / 3;
            self->hitFlags = 0;
            return;
        }

        offsetX = 4;
        if (self->velocityX < 0) {
            offsetX = -offsetX;
        }
        offsetY = 0;

        xVar = self->posX.i.hi + offsetX;
        yVar = self->posY.i.hi + offsetY;
        g_api.CheckCollision(xVar, yVar, &collider, 0);
        if (collider.effects & EFFECT_SIDE) {
            if (offsetX < 0) {
                self->posX.i.hi += collider.unkC;
            } else {
                self->posX.i.hi += collider.unk4;
            }
            self->velocityX = -(self->velocityX / 2);
        }

        offsetX = 0;
        offsetY = -4;

        xVar = self->posX.i.hi + offsetX;
        yVar = self->posY.i.hi + offsetY;
        g_api.CheckCollision(xVar, yVar, &collider, 0);
        if (collider.effects & EFFECT_SOLID) {
            self->posY.i.hi += collider.unk20 + 1;
            self->velocityY = FIX(1);
            self->velocityX = self->velocityX / 2;
        }

        offsetX = 0;
        offsetY = 4;

        xVar = self->posX.i.hi + offsetX;
        yVar = self->posY.i.hi + offsetY;
        g_api.CheckCollision(xVar, yVar, &collider, 0);
        if (collider.effects & EFFECT_SOLID) {
            if (D_14D000_8017B6A4 == 0) {
                g_api.PlaySfx(SFX_STOMP_SOFT_A);
                D_14D000_8017B6A4++;
            }
            self->posY.i.hi += collider.unk18;
            self->velocityX = 0;
            self->velocityY = 0;
        }

        if (--self->ext.weapon_047.unk7C == 0) {
            self->ext.weapon_047.unk7C = 0x28;
            if (self->flags & FLAG_HAS_PRIMS) {
                g_api.ShakeCamera(SHAKE_Y_HEAVY);
                self->step++;

                prim = &g_PrimBuf[self->primIndex];
                while (prim != NULL) {
                    prim->drawMode |= DRAW_HIDE;
                    prim = prim->next;
                }

                prim = &g_PrimBuf[self->primIndex];
                for (i = 0; prim != NULL; i++) {
                    prim->u0 = (rcos(i << 7) >> 4 << 6 >> 8) + 0xC0;
                    prim->v0 = (self->ext.weapon_047.unk88 + 0x40) -
                               ((rsin(i << 7) >> 4 << 6) >> 8);
                    if (prim->u0 < 4) {
                        prim->u0 = 0xFF;
                    }
                    prim->u1 = (rcos((i + 1) << 7) >> 4 << 6 >> 8) + 0xC0;
                    prim->v1 = (self->ext.weapon_047.unk88 + 0x40) -
                               ((rsin((i + 1) << 7) >> 4 << 6) >> 8);
                    if (prim->u1 < 4) {
                        prim->u1 = 0xFF;
                    }
                    if (self->ext.weapon_047.unk88 != 0) {
                        if (prim->v1 < 4) {
                            prim->v1 = 0xFF;
                        }
                        if (prim->v0 < 4) {
                            prim->v0 = 0xFF;
                        }
                    }

                    prim->u2 = prim->u3 = 0xC0;
                    prim->v2 = prim->v3 = self->ext.weapon_047.unk88 + 0x40;
                    prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 =
                        prim->b1 = 0;
                    prim->r2 = prim->g2 = prim->b2 = prim->r3 = prim->g3 =
                        prim->b3 = 0xFF;
                    prim->clut = PAL_FILL_ORANGE;
                    prim->tpage = 0x19;
                    prim->priority = PLAYER.zPriority + 8;
                    prim->type = PRIM_GT4;
                    prim = prim->next;
                }

                g_api.PlaySfx(SFX_EXPLODE_A);
                self->hitboxWidth = 4;
                self->hitboxHeight = 4;
                SetWeaponProperties(self, 0);
                g_api.func_80118894(self);
                return;
            }
            self->step = 4;
            self->ext.weapon_047.unk7C = 0x18;
        } else {
            xVar = self->posX.i.hi;
            yVar = self->posY.i.hi;
            if (self->flags & FLAG_HAS_PRIMS) {
                if (!(g_GameTimer & 7)) {
                    g_api.PlaySfx(SFX_RAPID_SCRAPE_3X);
                }

                prim = &g_PrimBuf[self->primIndex];
                while (prim != NULL) {
                    if (prim->x3 == 0) {
                        if (self->facingLeft) {
                            prim->x0 =
                                xVar - 8 -
                                ((D_14D000_8017A468[prim->x1] * prim->x2) / 15);
                        } else {
                            prim->x0 =
                                xVar + 8 +
                                ((D_14D000_8017A468[prim->x1] * prim->x2) / 15);
                        }
                        prim->y0 =
                            yVar +
                            (D_14D000_8017A488[prim->x1] * prim->x2) / 15;
                        prim->x2++;
                        if (prim->x2 > 15) {
                            prim->x2 = 0;
                            prim->x1 = rand() & 0xF;
                        }
                        prim->drawMode &= ~DRAW_HIDE;
                    } else {
                        prim->x3--;
                    }
                    prim = prim->next;
                }
            }
        }
        break;
    case 2:
        if (self->hitboxWidth < 0x60) {
            self->hitboxWidth += 6;
            self->hitboxHeight += 6;
        }
        self->animCurFrame = 0;
        if (self->ext.weapon_047.unk84 < 0x8000) {
            self->ext.weapon_047.unk84 += 0x480;
        }
        xVar = self->posX.i.hi;
        yVar = self->posY.i.hi;
        unk84 = self->ext.weapon_047.unk84 >> 8;
        i = 0;
        prim = &g_PrimBuf[self->primIndex];
        if (prim->b3 > 0x58) {
            g_api.CreateEntFactoryFromEntity(
                self, ((g_HandId + 1) << 0xC) + 0x3A, 0);
        }
        if (prim->b3 < 5) {
            DestroyEntity(self);
            break;
        }
        while (prim != NULL) {
            prim->x0 = xVar + (((rcos(i << 7) >> 8) * unk84) >> 4);
            prim->y0 = yVar - (((rsin(i << 7) >> 8) * unk84) >> 4);
            prim->x1 = xVar + (((rcos((i + 1) << 7) >> 8) * unk84) >> 4);
            prim->y1 = yVar - (((rsin((i + 1) << 7) >> 8) * unk84) >> 4);
            prim->x2 = prim->x3 = xVar;
            prim->y2 = prim->y3 = yVar;
            prim->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS |
                             DRAW_UNK02 | DRAW_TRANSP;

            if (prim->b3 >= 4) {
                prim->b3 -= 4;
            }
            prim->r2 = prim->g2 = prim->b2 = prim->r3 = prim->g3 = prim->b3;
            prim = prim->next;
            i++;
        }
        break;
    case 3:
        break;
    case 4:
        self->drawFlags |= ENTITY_BLINK;
        if (--self->ext.weapon_047.unk7C == 0) {
            DestroyEntity(self);
        }
        break;
    }
}

s32 func_ptr_80170004(Entity* self) {
    s16 speed;

    if (self->step == 0) {
        if (self->ext.factory.parent->entityId == 0) {
            DestroyEntity(self);
        } else {
            SetSpriteBank2(g_Animset2);
            self->animSet = ANIMSET_OVL(0x11);
            self->unk5A = 0x64;
            self->palette = PAL_UNK_111;
            if (g_HandId != 0) {
                self->palette = 0x129;
                self->unk5A += 2;
                self->animSet += 2;
            }
            self->anim = D_14D000_8017A528;
            self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
            self->zPriority = PLAYER.zPriority + 2;
            speed = (rand() % 1535) + 0x100;
            self->velocityX = rcos((s32)speed) << 7;
            self->velocityY = -(rsin((s32)speed) << 7);
            self->posX.val += self->velocityX * 2;
            self->posY.val += self->velocityY * 2;
            self->blendMode = BLEND_TRANSP | BLEND_ADD;
            if (rand() & 1) {
                self->blendMode = BLEND_TRANSP | BLEND_QUARTER;
            }
            self->step += 1;
        }
        return;
    }
    self->posY.val += self->velocityY;
    self->posX.val += self->velocityX;
    if (self->poseTimer < 0) {
        DestroyEntity(self);
    }
}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 47; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

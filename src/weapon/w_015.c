// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #15. Used by weapons:
// Shuriken, Cross shuriken, Buffalo star, Flame star, TNT
#include "weapon_private.h"
#include "gen/w_015_1.h"
#include "gen/w_015_2.h"
#define g_Animset w_015_1
#define g_Animset2 w_015_2
#include "sfx.h"

static u16 D_6D000_8017A478[N_ARRAY_PAL][COLORS_PER_PAL] = {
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

static s16 D_6D000_8017A6B8[] = {
    10,
    11,
    12,
    11,
};

static AnimationFrame D_6D000_8017A6C0[] = {
    POSE(1, 1, 0), POSE(1, 2, 0), POSE(1, 3, 0), POSE(1, 4, 0), POSE(1, 5, 0),
    POSE(1, 4, 0), POSE(1, 3, 0), POSE(1, 4, 0), POSE(1, 3, 0), POSE(1, 4, 0),
    POSE(1, 5, 0), POSE(1, 6, 0), POSE(1, 7, 0), POSE(1, 8, 0), POSE_END,
};

static s16 D_6D000_8017A6FC[] = {
    -9, -8, -8, -7, -7, -6, -6, -5, -5, -4, -4, -3, -3, -2, -2, -1,
};

static s16 D_6D000_8017A71C[] = {
    -20, -20, -21, -21, -22, -23, -23, -24,
    -24, -25, -25, -26, -26, -27, -27, -28,
};

static AnimationFrame D_6D000_8017A73C[] = {
    POSE(1, 9, 0),  POSE(2, 10, 0), POSE(2, 11, 0), POSE(2, 12, 0),
    POSE(2, 13, 0), POSE(2, 14, 0), POSE(2, 15, 0), POSE(2, 16, 0),
    POSE(2, 17, 0), POSE(2, 18, 0), POSE(3, 19, 0), POSE(4, 20, 0),
    POSE_END,
};

static AnimationFrame D_6D000_8017A770[] = {
    POSE(2, 1, 0),  POSE(2, 2, 0),  POSE(2, 3, 0),  POSE(2, 4, 0),
    POSE(2, 5, 0),  POSE(2, 6, 0),  POSE(2, 7, 0),  POSE(2, 8, 0),
    POSE(2, 9, 0),  POSE(2, 10, 0), POSE(2, 11, 0), POSE(2, 12, 0),
    POSE(2, 13, 0), POSE(2, 14, 0), POSE_END,
};

static s16 D_6D000_8017A7AC[] = {
    224, 208, 192, 176, 160, 144, 128, 112, 96, 96, 96, 96,
    96,  96,  96,  96,  96,  96,  96,  96,  96, 96, 96, 96,
};

static u16* g_WeaponCluts[] = {
    D_6D000_8017A478,
};

#include "shared.h"

static s32 D_6D000_8017BFC8;

void EntityWeaponAttack(Entity* self) {
    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->palette = PAL_UNK_110;
        self->unk5A = 0x64;
        if (g_HandId) {
            self->animSet += 2;
            self->palette = PAL_UNK_128;
            self->unk5A = 0x66;
        }
        self->animCurFrame = D_6D000_8017A6B8[((self->params >> 8) & 0x7F)];
        self->facingLeft = PLAYER.facingLeft;
        self->zPriority = PLAYER.zPriority - 2;
        self->flags = FLAG_POS_CAMERA_LOCKED;

        SetSpeedX(FIX(8));
        if (((self->params >> 8) & 0x7F) == 3) {
            SetSpeedX(FIX(5.33333));
        }
        self->posY.i.hi = PLAYER.posY.i.hi + PLAYER.hitboxOffY - 3;
        if (PLAYER.step != 2) {
            self->posY.i.hi -= 6;
        }

        if (self->facingLeft != 0) {
            self->posX.i.hi = PLAYER.posX.i.hi - PLAYER.hitboxOffX;
        } else {
            self->posX.i.hi = PLAYER.posX.i.hi + PLAYER.hitboxOffX;
        }

        SetWeaponProperties(self, 0);
        DestroyEntityWeapon(true);

        self->hitboxWidth = 4;
        self->hitboxHeight = 4;
        if (((self->params >> 8) & 0x7F) == 1) {
            self->drawFlags |= ENTITY_ROTATE;
        }
        if (((self->params >> 8) & 0x7F) == 3) {
            self->palette = PAL_FLAG(PAL_CC_FIRE_EFFECT);
            self->drawFlags |= ENTITY_ROTATE;
        }
        if (!((self->params >> 8) & 0x7F)) {
            g_api.PlaySfx(SFX_WEAPON_SWISH_A);
        } else {
            g_api.PlaySfx(SFX_ARROW_SHOT_A);
            if (((self->params >> 8) & 0x7F) == 3) {
                g_api.PlaySfx(SFX_FIREBALL_SHOT_B);
            }
        }
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        self->step++;
        break;

    case 1:
        self->rotate = self->rotate + 256;
        self->posX.val += self->velocityX;

        if ((((self->params >> 8) & 0x7F) == 2) &&
            !((u16)self->ext.weapon.lifetime & 1)) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(58, 0), 0);
        }

        if (((self->params >> 8) & 0x7F) == 3) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(80, 0), 0);
        }

        self->ext.weapon.lifetime++;

        if (self->hitFlags != 0) {
            self->ext.weapon.lifetime = 24;
            self->hitboxState = 0;
            self->drawFlags |= ENTITY_BLINK;
            self->step++;
        }
        break;

    case 2:
        self->ext.weapon.lifetime--;
        if (self->ext.weapon.lifetime == 0) {
            DestroyEntity(self);
        }
        break;
    }
}

s32 func_ptr_80170004(Entity* self) {
    if (self->step == 0) {
        self->animSet = self->ext.weapon.parent->animSet;
        self->animCurFrame = self->ext.weapon.parent->animCurFrame;
        self->facingLeft = self->ext.weapon.parent->facingLeft;
        self->zPriority = self->ext.weapon.parent->zPriority - 2;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        self->palette = self->ext.weapon.parent->palette;
        self->unk5A = self->ext.weapon.parent->unk5A;
        self->ext.timer.t = 10;
        self->blendMode = BLEND_TRANSP;
        self->drawFlags = ENTITY_OPACITY;
        self->opacity = 0x80;
        self->step++;
    }
    if (self->opacity >= 0x30) {
        self->opacity += 0xF8;
    }

    if (--self->ext.timer.t == 0) {
        DestroyEntity(self);
    }
}

void func_ptr_80170008(Entity* self) {
    Entity* factory;

    if (self->step == 0) {
        self->animSet = 2;
        self->anim = D_6D000_8017A6C0;
        self->zPriority = PLAYER.zPriority - 4;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->velocityY = FIX(-1);

        if (!(D_6D000_8017BFC8 & 1)) {
            factory = g_api.CreateEntFactoryFromEntity(self, FACTORY(4, 11), 0);
            if (factory != NULL) {
                if (g_HandId == 0) {
                    factory->entityId = 0xEF;
                } else {
                    factory->entityId = 0xFF;
                }
            }
        }

        self->posY.i.hi += (rand() % 12) - 6;
        self->posX.i.hi += (rand() & 7) - 3;
        D_6D000_8017BFC8++;

        if (!(rand() & 1)) {
            self->blendMode = ENTITY_MASK_B | ENTITY_MASK_G | ENTITY_MASK_R;
        }
        self->step++;
    }
    self->posY.val += self->velocityY;
    if (self->poseTimer < 0) {
        DestroyEntity(self);
    }
}

void func_ptr_8017000C(Entity* self) {
    Collider collider;
    Primitive* prim;
    s16 xOffset, yOffset;
    s16 x, y;
    Entity* e;

    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);

        self->animSet = ANIMSET_OVL(0x10);
        self->unk5A = 0x64;
        self->palette = PAL_UNK_110;

        if (g_HandId) {
            self->palette = PAL_UNK_128;
            self->unk5A = 0x66;
            self->animSet += 2;
        }

        self->facingLeft = PLAYER.facingLeft;
        self->zPriority = PLAYER.zPriority - 2;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_HAS_PRIMS;

        self->primIndex = g_api.AllocPrimitives(PRIM_TILE, 32);

        if (self->primIndex == -1) {
            self->flags &= ~FLAG_HAS_PRIMS;
        }

        if (self->flags & FLAG_HAS_PRIMS) {
            prim = &g_PrimBuf[self->primIndex];
            while (prim != NULL) {
                prim->r0 = 128;
                prim->g0 = 64;
                prim->b0 = 0;
                prim->u0 = prim->v0 = 1;
                prim->x1 = rand() & 0xF;
                prim->x2 = 0;
                prim->x3 = rand() & 0xF;
                prim->priority = self->zPriority - 2;
                prim->drawMode = DRAW_HIDE | DRAW_UNK02;
                prim = prim->next;
            }
        }
        self->ext.weapon.lifetime = 10;
        self->velocityY = FIX(-5.0 / 2.0);
        SetSpeedX(FIX(3.0 / 2.0));

        self->posY.i.hi = PLAYER.posY.i.hi + PLAYER.hitboxOffY - 8;
        if (PLAYER.step != 2) {
            self->posY.i.hi -= 6;
        }

        self->attack = 1;
        self->attackElement = ELEMENT_HIT;
        self->hitboxState = 2;
        self->nFramesInvincibility = 20;
        self->stunFrames = 4;
        self->hitEffect = 1;
        self->entityRoomIndex = 0;
        g_api.func_80118894(self);
        DestroyEntityWeapon(true);

        self->hitboxWidth = 4;
        self->hitboxHeight = 4;
        g_api.PlaySfx(SFX_WEAPON_SWISH_C);
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        self->step++;
        break;

    case 1:
        if (!(g_GameTimer & 7)) {
            g_api.PlaySfx(SFX_RAPID_SCRAPE_3X);
        }
        self->animCurFrame = 13;
        self->posX.val += self->velocityX;

        self->posY.val += self->velocityY;
        if (self->velocityY <= FIX(458751.0 / 65536.0)) {
            self->velocityY += FIX(1.0 / 8.0);
        }

        if (self->hitFlags) {
            self->velocityX = self->velocityX * 2 / 3;
            self->hitFlags = 0;
            return;
        }

        xOffset = 4;
        if (self->velocityX < 0) {
            xOffset = -xOffset;
        }
        yOffset = 0;
        x = self->posX.i.hi + xOffset;
        y = self->posY.i.hi + yOffset;
        g_api.CheckCollision(x, y, &collider, 0);
        if (collider.effects & EFFECT_SIDE) {
            if (xOffset < 0) {
                self->posX.i.hi += collider.unkC;
            } else {
                self->posX.i.hi += collider.unk4;
            }
            self->velocityX = -(self->velocityX / 2);
        }

        xOffset = 0;
        yOffset = -4;
        x = self->posX.i.hi + xOffset;
        y = self->posY.i.hi + yOffset;
        g_api.CheckCollision(x, y, &collider, 0);

        if (collider.effects & EFFECT_SOLID) {
            self->posY.i.hi += 1 + collider.unk20;
            self->velocityY = FIX(1);
            self->velocityX = self->velocityX / 2;
        }

        xOffset = 0;
        yOffset = 6;
        x = self->posX.i.hi + xOffset;
        y = self->posY.i.hi + yOffset;
        g_api.CheckCollision(x, y, &collider, 0);

        if (collider.effects & EFFECT_SOLID) {
            e = g_api.CreateEntFactoryFromEntity(self, WFACTORY(76, 0), 0);
            e = g_api.CreateEntFactoryFromEntity(self, WFACTORY(78, 16), 0);
            g_api.ShakeCamera(SHAKE_Y_SMALL2);
            self->step++;
            self->velocityY = FIX(-6);
            self->ext.weapon.lifetime = 16;

            if (self->flags & FLAG_HAS_PRIMS) {
                prim = &g_PrimBuf[self->primIndex];
                while (prim != NULL) {
                    prim->drawMode |= DRAW_HIDE;
                    prim = prim->next;
                }
            }
        }

        x = self->posX.i.hi;
        y = self->posY.i.hi;

        if (self->flags & FLAG_HAS_PRIMS) {
            prim = &g_PrimBuf[self->primIndex];
            while (prim) {
                if (prim->x3 == 0) {
                    if (self->facingLeft) {
                        prim->x0 = x - 8 -
                                   (D_6D000_8017A6FC[prim->x1] * prim->x2 / 15);
                    } else {
                        prim->x0 = x + 8 +
                                   (D_6D000_8017A6FC[prim->x1] * prim->x2 / 15);
                    }

                    prim->y0 = y + (D_6D000_8017A71C[prim->x1] * prim->x2 / 15);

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
        break;

    case 2:
        self->hitboxState = 0;
        if ((self->ext.weapon.unk7E & 7) == 0) {
            g_api.PlaySfx(SFX_FM_EXPLODE_B);
        }
        self->animCurFrame = 0;
        self->posY.val += self->velocityY;

        if (--self->ext.weapon.lifetime == 0) {
            DestroyEntity(self);
            return;
        }

        if (self->ext.weapon.lifetime & 1) {
            e = g_api.CreateEntFactoryFromEntity(
                self, WFACTORY(0x4E, 0) + ((self->ext.weapon.unk7E + 16) << 16),
                0);
            self->ext.weapon.unk7E++;
        }

        break;

    case 3:
        self->hitboxState = 0;
        // the last three bits of weapon lifetime need to be zero.
        if ((self->ext.weapon.lifetime & 7) == 0) {
            g_api.PlaySfx(SFX_FM_EXPLODE_B);
        }
        // no, seriously. the last three bits of weapon lifetime really need
        // to be zero. and don't trust that last comparison. i'm not joking.
        if ((self->ext.weapon.lifetime & 7) == 0) {
            e = g_api.CreateEntFactoryFromEntity(self, WFACTORY(104, 0), 0);
        }

        self->animCurFrame = 0;
        if (--self->ext.weapon.lifetime == 0) {
            DestroyEntity(self);
            return;
        }

        break;
    }
}

s32 func_ptr_80170010(Entity* self) {
    s16 angle;
    s32 accelerationX;
    s32 accelerationY;
    u16 rotation;
    s16 params;

    params = (u16)self->params >> 8;
    if (self->step == 0) {
        if (self->ext.factory.parent->entityId == 0) {
            DestroyEntity(self);
            return;
        }
        SetSpriteBank2(g_Animset2);
        self->animSet = ANIMSET_OVL(0x11);
        self->palette = PAL_UNK_111;
        self->unk5A = 0x65;
        if (g_HandId != 0) {
            self->animSet += 2;
            self->palette += 0x18;
            self->unk5A = 0x67;
        }
        self->anim = D_6D000_8017A770;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->zPriority = PLAYER.zPriority - 2;
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        if (params >= 0x10) {
            rotation = D_6D000_8017A7AC[params - 0x10];
            self->scaleY = rotation;
            self->scaleX = rotation;
        } else {
            self->zPriority = PLAYER.zPriority + 2;
            if (g_Player.padPressed & PAD_DOWN) {
                angle = (rand() % 1535) + 256;
                self->velocityX = rcos(angle) << 6;
                self->velocityY = -(rsin(angle) << 6);
                self->posX.val += self->velocityX;
                self->posY.val += self->velocityY;

                accelerationX = -self->velocityX;
                if (accelerationX < 0) {
                    accelerationX += 15;
                }
                self->ext.weapon.accelerationX = (accelerationX >> 4);

                accelerationY = -self->velocityY;
                if (accelerationY < 0) {
                    accelerationY += 15;
                }
                self->ext.weapon.accelerationY = (u32)(accelerationY >> 4);
            } else {
                self->velocityY = FIX(-1);
                self->posY.i.hi -= 12 - (rand() % 24);
                self->posX.i.hi -= 20 - (rand() % 40);
            }
        }
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        self->enemyId = self->ext.factory.parent->enemyId;
        self->hitboxWidth = 12;
        self->hitboxHeight = 12;

        self->step++;
        return;
    }
    if (self->poseTimer < 0) {
        DestroyEntity(self);
        return;
    }

    self->posY.val += self->velocityY;
    self->posX.val += self->velocityX;

    if (params == 0) {
        self->velocityX += self->ext.weapon.accelerationX;
        self->velocityY += self->ext.weapon.accelerationY;
    }
}

s32 func_ptr_80170014(Entity* self) {
    s16 angle;

    if (self->step == 0) {
        if (self->ext.weapon.parent->entityId == 0) {
            DestroyEntity(self);
            return;
        }
        SetSpriteBank2(g_Animset2);
        self->animSet = ANIMSET_OVL(17);
        self->palette = PAL_UNK_111;
        self->unk5A = 101;
        if (g_HandId != 0) {
            self->animSet += 2;
            self->palette += 24;
            self->unk5A = 103;
        }
        self->anim = D_6D000_8017A770;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->zPriority = PLAYER.zPriority - 2;
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        angle = ratan2(-self->ext.weapon.parent->velocityY,
                       self->ext.weapon.parent->velocityX);
        angle += (0x500 + (rand() % 0x600));
        self->velocityX = rcos(angle) * 64;
        self->velocityY = rsin(angle) * -64;
        self->ext.weapon.accelerationX = -self->velocityX / 13;
        self->ext.weapon.accelerationY = -self->velocityY / 13;
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        self->enemyId = self->ext.weapon.parent->enemyId;
        self->hitboxHeight = self->hitboxWidth = 12;
        self->step++;
        return;
    }
    if (self->poseTimer < 0) {
        DestroyEntity(self);
        return;
    }
    self->posY.val += self->velocityY;
    self->posX.val += self->velocityX;
    self->velocityX += self->ext.weapon.accelerationX;
    self->velocityY += self->ext.weapon.accelerationY;
}

int GetWeaponId(void) { return 15; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #1. Used by weapons:
// Knuckle duster, Jewel knuckles, Iron Fist, Fist of Tulkas, Unknown#186,
// Unknown#187, Unknown#188
#include "weapon_private.h"
#include "gen/w_001_1.h"
#include "gen/w_001_2.h"
#define g_Animset w_001_1
#define g_Animset2 w_001_2
#include "sfx.h"

static u16 D_B000_8017AA44[][COLORS_PER_PAL] = {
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

static u16 D_B000_8017AEA4[] = {
    0x0200, 0x0600, 0x0800, 0x0800, 0x0800,
    0x0200, 0x0600, 0x0200, 0x0200, 0xFFFF,
};

static u16 D_B000_8017AEB8[] = {
    0x0200, 0x0A00, 0x0C00, 0x0C00, 0x0C00,
    0x0A00, 0x0200, 0x0A00, 0xFFFF, 0x0000,
};

static u16 D_B000_8017AECC[] = {
    0x0E00, 0x1000, 0x1000, 0x1000, 0x0E00, 0xFFFF,
};

static u16 D_B000_8017AED8[] = {
    0x1200, 0x1400, 0x1400, 0x1400, 0x1200, 0xFFFF,
};

static u16 D_B000_8017AEE4[] = {
    0x0200, 0x1600, 0x0200, 0x0200, 0x0200,
    0x0200, 0x0200, 0x0200, 0x0200, 0xFFFF,
};

static s8 D_B000_8017AEF8[][4] = {
    {0x00, 0x00, 0x00, 0x00}, {0xE0, 0xE1, 0x00, 0x00},
    {0x09, 0x15, 0x04, 0x05}, {0x12, 0xF3, 0x05, 0x07},
    {0x12, 0xF5, 0x11, 0x07}, {0x0B, 0x05, 0x05, 0x07},
    {0x0C, 0x07, 0x10, 0x07}, {0x0F, 0xF2, 0x05, 0x07},
    {0x12, 0xF6, 0x13, 0x07}, {0x06, 0xF6, 0x0C, 0x07},
    {0x13, 0x06, 0x08, 0x08}, {0x15, 0x0C, 0x0B, 0x09},
};

static u16* D_B000_8017AF28[] = {
    D_B000_8017AEA4, D_B000_8017AEA4, D_B000_8017AEB8, D_B000_8017AEB8,
    D_B000_8017AECC, D_B000_8017AED8, D_B000_8017AEE4,
};

static WeaponAnimation D_B000_8017AF44[] = {
    {D_B000_8017AF28, D_B000_8017AEF8, 0x19E, 0x60C, 0x24, 0x01, 0},
    {D_B000_8017AF28, D_B000_8017AEF8, 0x161, 0x60C, 0x24, 0x01, 0},
    {D_B000_8017AF28, D_B000_8017AEF8, 0x168, 0x60C, 0x24, 0x01, 0},
    {D_B000_8017AF28, D_B000_8017AEF8, 0x162, 0x60C, 0x24, 0x01, 0},
    {D_B000_8017AF28, D_B000_8017AEF8, 0x162, 0x60C, 0x24, 0x01, 0},
};

static s16 D_B000_8017AF94[] = {
    18, -13, 18, -13, 11, 5, 11, 5, 20, -12, 15, 1, 19, 6,
};

static u8 D_B000_8017AFB0[] = {
    0x00, 0x20, 0x20, 0x50, 0x50, 0x20, 0x20, 0x00,
};

static uvPair D_B000_8017AFB8[] = {
    {0x18, 0x50}, {0x28, 0x50}, {0x18, 0x60}, {0x28, 0x60},
    {0x00, 0x40}, {0x40, 0x40}, {0x00, 0x70}, {0x40, 0x70},
};

static AnimationFrame D_B000_8017AFC8[] = {
    POSE(1, 1, 0), POSE(1, 2, 0), POSE(1, 3, 0), POSE(1, 4, 0), POSE(1, 5, 0),
    POSE(1, 6, 0), POSE(1, 7, 0), POSE(1, 8, 0), POSE_LOOP(0),
};

static u16* g_WeaponCluts[] = {
    NULL,
    NULL,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    const int PrimCount = 4;
    s16 params;
    Primitive* prim;
    WeaponAnimation* anim;
    s32 phase;
    s32 i;
    s16 newX, newY;
    s16 xOffset, yOffset;
    s16 width;
    s16 height;
    s16 baseAngle;
    s16 size;
    s16 angle;

    params = (self->params & 0x7FFF) >> 8;
    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;
    anim = &D_B000_8017AF44[params];

    if (PLAYER.ext.player.anim < anim->frameStart ||
        PLAYER.ext.player.anim >= (anim->frameStart + 7) || !g_Player.unk46) {
        DestroyEntity(self);
        return;
    }

    if (self->step == 0) {
        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, PrimCount);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }

        prim = &g_PrimBuf[self->primIndex];

        for (i = 0; i < PrimCount; i++) {
            prim->clut = anim->palette;
            prim->tpage = 0x1A;
            prim->u0 = prim->u2 = 0x80;
            prim->u1 = prim->u3 = 0xA0;

            prim->v0 = prim->v1 = 0x80 + i * 4;
            prim->v2 = prim->v3 = 0x80 + (i + 1) * 4;

            prim->r0 = prim->g0 = prim->b0 = D_B000_8017AFB0[i * 2];
            prim->r2 = prim->g2 = prim->b2 = D_B000_8017AFB0[(i * 2) + 1];
            prim->r1 = prim->g1 = prim->b1 = prim->r3 = prim->g3 = prim->b3 = 0;

            prim->priority = PLAYER.zPriority + 4;
            prim->drawMode = DRAW_UNK_200 | DRAW_UNK_100 | DRAW_TPAGE2 |
                             DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;

            prim = prim->next;
        }

        if (params == 4) {
            g_api.PlaySfx(SFX_VO_ALU_ATTACK_A);
        }

        self->flags = FLAG_HAS_PRIMS | FLAG_POS_PLAYER_LOCKED | FLAG_UNK_20000;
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

    phase = 0;

    switch (self->ext.weapon.anim) {
    case 0:
    case 1:
    case 2:
    case 3:
        switch (params) {
        case 0:
            if (PLAYER.pose == 2 || PLAYER.pose == 3) {
                phase = 1;
            }
            break;
        case 1:
        case 2:
        case 3:
            if (PLAYER.pose == 3 || PLAYER.pose == 2 || PLAYER.pose == 4) {
                phase = 1;
            }
            break;
        }
        break;

    case 4:
        switch (params) {
        case 0:
            if (PLAYER.pose == 1 || PLAYER.pose == 2) {
                phase = 1;
            }
            break;
        case 1:
        case 2:
        case 3:
            if (PLAYER.pose == 1 || PLAYER.pose == 2 || PLAYER.pose == 3) {
                phase = 1;
            }
            break;
        }
        break;

    case 5:
        switch (params) {
        case 0:
            if (PLAYER.pose == 1 || PLAYER.pose == 2) {
                phase = 2;
            }
            break;

        case 1:
        case 2:
        case 3:
            if (PLAYER.pose == 1 || PLAYER.pose == 2 || PLAYER.pose == 3) {
                phase = 2;
            }
            break;
        }
        break;
    case 6:
        break;
    }

    prim = &g_PrimBuf[self->primIndex];
    if (phase == 0) {
        for (i = 0; i < PrimCount; i++) {
            prim->drawMode |= DRAW_HIDE;
            prim = prim->next;
        }
    } else {
        xOffset = D_B000_8017AF94[self->ext.weapon.anim * 2];
        yOffset = D_B000_8017AF94[self->ext.weapon.anim * 2 + 1];
        if (PLAYER.facingLeft) {
            xOffset = -xOffset;
        }

        newX = PLAYER.posX.i.hi + xOffset;
        newY = PLAYER.posY.i.hi + yOffset;

        if (PLAYER.drawFlags & ENTITY_SCALEY) {
            newY -= 3;
        }

        for (i = 0; i < PrimCount; i++) {
            if (PLAYER.facingLeft == 0) {
                prim->x0 = prim->x2 = newX + 16;
                prim->x1 = prim->x3 = newX - ((rand() & 0xF) + 16);
            } else {
                prim->x0 = prim->x2 = newX - 16;
                prim->x1 = prim->x3 = newX + ((rand() & 0xF) + 16);
            }

            prim->y0 = prim->y1 = -8 + newY + (i * 4);
            prim->y2 = prim->y3 = prim->y0 + 4;

            prim->drawMode &= ~DRAW_HIDE;
            if (phase == 2) {
                baseAngle = FIX(-1.0 / 128.0);
                if (PLAYER.facingLeft) {
                    baseAngle = -baseAngle;
                }

                width = prim->x0 - newX;
                height = prim->y0 - newY;
                size =
                    SquareRoot12(((width * width) + (height * height)) << 12) >>
                    12;
                angle = baseAngle + ratan2(-height, width);
                prim->x0 = newX + (((rcos(angle) >> 4) * size) >> 8);
                prim->y0 = newY - (((rsin(angle) >> 4) * size) >> 8);

                width = prim->x1 - newX;
                height = prim->y1 - newY;
                size =
                    SquareRoot12(((width * width) + (height * height)) << 12) >>
                    12;
                angle = baseAngle + ratan2(-height, width);
                prim->x1 = newX + (((rcos(angle) >> 4) * size) >> 8);
                prim->y1 = newY - (((rsin(angle) >> 4) * size) >> 8);

                width = prim->x2 - newX;
                height = prim->y2 - newY;
                size =
                    SquareRoot12(((width * width) + (height * height)) << 12) >>
                    12;
                angle = baseAngle + ratan2(-height, width);
                prim->x2 = newX + (((rcos(angle) >> 4) * size) >> 8);
                prim->y2 = newY - (((rsin(angle) >> 4) * size) >> 8);

                width = prim->x3 - newX;
                height = prim->y3 - newY;
                size =
                    SquareRoot12(((width * width) + (height * height)) << 12) >>
                    12;
                angle = baseAngle + ratan2(-height, width);
                prim->x3 = newX + (((rcos(angle) >> 4) * size) >> 8);
                prim->y3 = newY - (((rsin(angle) >> 4) * size) >> 8);
            }
            prim = prim->next;
        }
    }

    if (params == 4 && PLAYER.pose == 2 && PLAYER.poseTimer == 1) {
        g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x3E, 0), 0);
    }
}

s32 func_ptr_80170004(Entity* self) {
    Primitive* prim;
    s32 i;
    u8 handOffset;
    s16 x, y;
    s16 xOffset, yOffset;
    s16 posX, posY;
    uvPair* p;
    s16 animIndex;
    WeaponAnimation* anim;

    handOffset = 0;
    if (g_HandId) {
        handOffset = 0x80;
    }

    animIndex = (self->params & 0x7FFF) >> 8;

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;

    anim = &D_B000_8017AF44[animIndex];
    if (PLAYER.ext.player.anim < anim->frameStart ||
        PLAYER.ext.player.anim >= (anim->frameStart + 7) || !g_Player.unk46) {
        DestroyEntity(self);
        return;
    }

    if (self->step == 0) {
        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, 16);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }

        prim = &g_PrimBuf[self->primIndex];

        for (i = 0; i < 16; i++) {
            prim->clut = PAL_ALUCARD;
            prim->tpage = 0x19;
            p = D_B000_8017AFB8;

            prim->u0 = p[0].u;
            prim->v0 = p[0].v + handOffset;
            prim->u1 = p[1].u;
            prim->v1 = p[1].v + handOffset;
            prim->u2 = p[2].u;
            prim->v2 = p[2].v + handOffset;
            prim->u3 = p[3].u;
            prim->v3 = p[3].v + handOffset;

            prim->r0 = i + 1;

            prim->priority = PLAYER.zPriority + 4;
            prim->drawMode = DRAW_UNK_200 | DRAW_UNK_100 | DRAW_UNK_40 |
                             DRAW_TPAGE2 | DRAW_TPAGE | DRAW_HIDE | DRAW_TRANSP;
            prim = prim->next;
        }

        self->flags = FLAG_HAS_PRIMS | FLAG_POS_PLAYER_LOCKED | FLAG_UNK_20000;
        SetWeaponProperties(self, 0);
        self->ext.weapon.lifetime = 128;
        self->hitboxWidth = 18;
        self->hitboxHeight = 10;
        self->hitboxOffX = 28;
        self->hitboxOffY = -12;
        self->step++;
    } else {
        if ((self->ext.weapon.lifetime & 7) == 7) {
            g_api.PlaySfx(SFX_WEAPON_SWISH_C);
        }
        if (--self->ext.weapon.lifetime == 0) {
            g_api.PlaySfx(SFX_VO_ALU_ATTACK_C);
            DestroyEntity(self);
            return;
        }
    }

    prim = &g_PrimBuf[self->primIndex];

    xOffset = 26;
    yOffset = -6;
    if (PLAYER.facingLeft) {
        xOffset = -xOffset;
    }

#if TARGET == TARGET_PSP
    xOffset = PLAYER.posX.i.hi + xOffset;
    yOffset = PLAYER.posY.i.hi + yOffset;
    if (PLAYER.drawFlags & ENTITY_SCALEY) {
        yOffset -= 3;
    }
#else
    posX = xOffset + PLAYER.posX.i.hi;
    posY = yOffset + PLAYER.posY.i.hi;
    if (PLAYER.drawFlags & ENTITY_SCALEY) {
        posY -= 3;
    }
#endif

    for (i = 0; i < 16; i++) {
        switch (prim->r1) {
        case 0:
            if (--prim->r0 == 0) {
#if TARGET == TARGET_PSP
                x = xOffset + (rand() % 24) - 12;
                y = yOffset + (rand() % 18) - 9;
#else
                x = posX + (rand() % 24) - 12;
                y = posY + (rand() % 18) - 9;
#endif

                if (!PLAYER.facingLeft) {
                    prim->x0 = prim->x2 = x - 8;
                    prim->x1 = prim->x3 = x + 8;
                } else {
                    prim->x0 = prim->x2 = x + 8;
                    prim->x1 = prim->x3 = x - 8;
                }

                prim->y0 = prim->y1 = y - 8;
                prim->y2 = prim->y3 = y + 8;
                prim->drawMode &= ~DRAW_HIDE;
                prim->r0 = 2;
                prim->r1++;
            }
            break;
        case 1:
            if (--prim->r0 == 0) {
                prim->u0 += 48;
                prim->u1 += 48;
                prim->u2 += 48;
                prim->u3 += 48;
                prim->r0 = 2;
                prim->r1++;
            }
            break;
        case 2:
            if (--prim->r0 == 0) {
                prim->u0 -= 48;
                prim->u1 -= 48;
                prim->u2 -= 48;
                prim->u3 -= 48;
                prim->r0 = 2;
                prim->r1 = 0;
                prim->drawMode |= DRAW_HIDE;
            }
            break;
        }
        prim = prim->next;
    }
}

void func_ptr_80170008(Entity* self) {
    switch (self->step) {
    case 0:
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->animSet = 9;
        self->anim = D_B000_8017AFC8;
        self->zPriority = PLAYER.zPriority - 2;
        self->facingLeft = (PLAYER.facingLeft + 1) & 1;
        SetSpeedX(FIX(-4.5));
        self->palette = PAL_FLAG(PAL_UNK_1B0);
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        self->posX.val += self->velocityX * 6;
        self->posY.i.hi -= 0xD;
        if (PLAYER.drawFlags & ENTITY_SCALEY) {
            self->posY.i.hi -= 0x3;
        }
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
        self->scaleY = 0x60;
        self->scaleX = 0x60;
        self->ext.factory.unkAE = self->ext.factory.parent->ext.factory.unkAE;
        SetWeaponProperties(self, 0);
        self->enemyId = self->ext.factory.parent->enemyId;
        self->hitboxWidth = 10;
        self->hitboxHeight = 8;
        g_api.PlaySfx(SFX_FIRE_SHOT);
        self->step++;
        break;

    case 1:
        if (self->hitFlags) {
            DestroyEntity(self);
            return;
        }
        self->posX.val += self->velocityX;
        self->scaleX += 0x10;
        self->scaleY += 0x10;
        if (self->scaleY >= 0x101) {
            self->scaleY = 0x100;
        }
        if (self->scaleX >= 0x181) {
            self->scaleX = 0x180;
        }
        break;
    }
}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 1; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

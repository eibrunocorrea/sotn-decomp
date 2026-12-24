// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #49. Used by weapons:
// Firebrand, Marsil, Unknown#179, Unknown#180
#include "weapon_private.h"
#include "gen/w_049_1.h"
#include "gen/w_049_2.h"
#define g_Animset w_049_1
#define g_Animset2 w_049_2
#include "sfx.h"

static u16 D_15B000_8017AC00[N_ARRAY_PAL][COLORS_PER_PAL] = {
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

static u16 D_15B000_8017AEE0[] = {
    0x0201, 0x0402, 0x0403, 0x0404, 0x0405, 0x0606, 0x0607,
    0x0608, 0x0609, 0x080A, 0x080B, 0x080C, 0x080D, 0xFFFF,
};

static u16 D_15B000_8017AEFC[] = {
    0x0A0E, 0x0C0F, 0x0C10, 0x0C11, 0x0C12, 0x0E13, 0x0E14,
    0x0E15, 0x0E16, 0x081F, 0x0820, 0x0821, 0x0822, 0xFFFF,
};

static u16 D_15B000_8017AF18[] = {
    0x0A0E, 0x1017, 0x1218, 0x1019, 0x121A, 0x141B, 0x141C,
    0x141D, 0x141E, 0x081F, 0x0820, 0x0821, 0x0822, 0xFFFF,
};

static u16 D_15B000_8017AF34[] = {
    0x1623, 0x1824, 0x1825, 0x1826, 0x1827, 0x1A28,
    0x1A29, 0x1A2A, 0x1A2B, 0x082C, 0xFFFF, 0x0000,
};

static u16 D_15B000_8017AF4C[] = {
    0x1C2D, 0x1E2E, 0x1E2F, 0x1E30, 0x1E31, 0x2032,
    0x2033, 0x2034, 0x2035, 0x083E, 0xFFFF, 0x0000,
};

static u16 D_15B000_8017AF64[] = {
    0x1C2D, 0x2236, 0x2237, 0x2238, 0x2239, 0x243A,
    0x243B, 0x243C, 0x243D, 0x083E, 0xFFFF, 0x0000,
};

static s8 D_15B000_8017AF7C[] = {
    0,   0,   0,   0,   4,   -23, 8,  5,  30,  -17, 35, 8,  30,  -14, 18,
    4,   -32, -31, 0,   0,   -4,  -6, 8,  5,   22,  0,  35, 8,   22,  3,
    18,  4,   29,  22,  13,  11,  12, 7,  19,  12,  14, 14, 18,  4,   1,
    -25, 8,   5,   27,  -19, 35,  8,  27, -16, 18,  4,  -8, -26, 8,   5,
    24,  -17, 35,  8,   24,  -14, 18, 4,  23,  0,   27, 14, 18,  2,   21,
    11,  29,  -14, 34,  4,   21,  3,  34, 4,   28,  21, 12, 10,  26,  -16,
    34,  4,   23,  -14, 34,  4,   22, 3,  26,  10,
};

static u16* D_15B000_8017AFE0[] = {
    D_15B000_8017AEE0, D_15B000_8017AEE0, D_15B000_8017AEFC, D_15B000_8017AF18,
    D_15B000_8017AF34, D_15B000_8017AF4C, D_15B000_8017AF64,
};

static WeaponAnimation D_15B000_8017AFFC[] = {
    {D_15B000_8017AFE0, D_15B000_8017AF7C, 0, SFX_WEAPON_SWISH_C, 0x41, 4, 0},
    {D_15B000_8017AFE0, D_15B000_8017AF7C, 0, SFX_WEAPON_SWISH_C, 0x41, 2, 0},
    {D_15B000_8017AFE0, D_15B000_8017AF7C, 0, SFX_FIRE_SHOT, 0x41, 4, 0},
    {D_15B000_8017AFE0, D_15B000_8017AF7C, 0, SFX_FIRE_SHOT, 0x41, 4, 0},
};

static s16 D_15B000_8017B03C[] = {
    24, -14, 64, 0,   24, -14, 64, 0,   20, 2, 64, 0, 18, 14,
    48, 34,  24, -16, 64, 0,   24, -14, 64, 0, 24, 4, 48, 34,
};

static AnimationFrame D_15B000_8017B074[] = {
    POSE(1, 1, 0), POSE(1, 2, 0), POSE(1, 3, 0), POSE(1, 4, 0), POSE(1, 5, 0),
    POSE(1, 6, 0), POSE(1, 7, 0), POSE(1, 8, 0), POSE_LOOP(0),
};
static AnimationFrame D_15B000_8017B098[] = {
    POSE(1, 1, 0), POSE(1, 2, 0), POSE(1, 3, 0), POSE(1, 4, 0), POSE(1, 5, 0),
    POSE(1, 4, 0), POSE(1, 3, 0), POSE(1, 4, 0), POSE(1, 3, 0), POSE(1, 4, 0),
    POSE(1, 5, 0), POSE(1, 6, 0), POSE(1, 7, 0), POSE(1, 8, 0), POSE_END,
};

static AnimationFrame D_15B000_8017B0D4[] = {
    POSE(3, 1, 0),    POSE(3, 2, 0),    POSE(3, 3, 0),    POSE(3, 4, 0),
    POSE(3, 5, 0),    POSE(3, 6, 0),    POSE(3, 7, 0),    POSE(3, 8, 0),
    POSE(3, 9, 0),    POSE(3, 0x0A, 0), POSE(3, 0x0B, 0), POSE(3, 0x0C, 0),
    POSE(3, 0x0D, 0), POSE_END,
};

static AnimationFrame D_15B000_8017B10C[] = {
    POSE(2, 1, 0),    POSE(2, 2, 0),    POSE(2, 3, 0),    POSE(2, 4, 0),
    POSE(2, 5, 0),    POSE(2, 6, 0),    POSE(2, 7, 0),    POSE(2, 8, 0),
    POSE(2, 9, 0),    POSE(2, 0x0A, 0), POSE(2, 0x0B, 0), POSE(2, 0x0C, 0),
    POSE(2, 0x0D, 0), POSE_END,
};

static u16* g_WeaponCluts[] = {
    D_15B000_8017AC00,
};

#include "shared.h"

static s32 D_15B000_8017C8CC;

/* near-duplicate of EntityWeaponAttack_w_048 */
void EntityWeaponAttack(Entity* self) {
    s8 animIndex = (self->params & 0x7FFF) >> 8;
    WeaponAnimation* anim = &D_15B000_8017AFFC[animIndex];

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

        if (animIndex == 1) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x5B, 0), 0);
        }
        if (animIndex == 3) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x5F, 0), 0);
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x40, 1), 0);
        }
        SetWeaponProperties(self, 0);
        D_15B000_8017C8CC = 0;
        self->step += 1;
    }
    self->ext.weapon.anim = PLAYER.ext.player.anim - anim->frameStart;
    if ((PLAYER.poseTimer == 1) && (PLAYER.pose == anim->soundFrame)) {
        g_api.PlaySfx(anim->soundId);
    }
    if (g_api.UpdateUnarmedAnim(anim->frameProps, anim->frames) < 0) {
        DestroyEntity(self);
        return;
    }
    if ((D_15B000_8017C8CC == 0) && (PLAYER.pose == 1)) {
        if ((animIndex == PLAYER.pose) || (animIndex == 3)) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x5D, 0), 0);
            g_api.PlaySfx(SFX_FM_EXPLODE_B);
        }
        if (animIndex == 2) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x5D, 1), 0);
            g_api.PlaySfx(SFX_FM_EXPLODE_B);
        }
    }
    D_15B000_8017C8CC = PLAYER.pose;
    self->drawFlags = PLAYER.drawFlags;
    self->scaleY = PLAYER.scaleY;
    self->rotPivotY = PLAYER.rotPivotY;
}

void func_15B000_8017B88C(Entity* ent, Point16* outPoint, bool arg2) {
    s32 idx;

    idx = PLAYER.ext.player.anim - 0x41;
    if (PLAYER.facingLeft) {
        ent->posX.i.hi = PLAYER.posX.i.hi - D_15B000_8017B03C[idx * 4 + 0];
        if (arg2) {
            outPoint->x = -(D_15B000_8017B03C[idx * 4 + 2] * 3 / 4);
        } else {
            outPoint->x = -(D_15B000_8017B03C[idx * 4 + 2] * 2 / 3);
        }
    } else {
        ent->posX.i.hi = PLAYER.posX.i.hi + D_15B000_8017B03C[idx * 4 + 0];
        if (arg2) {
            outPoint->x = D_15B000_8017B03C[idx * 4 + 2] * 3 / 4;
        } else {
            outPoint->x = D_15B000_8017B03C[idx * 4 + 2] * 2 / 3;
        }
    }
    ent->posY.i.hi = PLAYER.posY.i.hi + D_15B000_8017B03C[idx * 4 + 1];
    if (arg2) {
        outPoint->y = D_15B000_8017B03C[idx * 4 + 3] * 3 / 4;
    } else {
        outPoint->y = D_15B000_8017B03C[idx * 4 + 3] * 2 / 3;
    }
}

s32 func_ptr_80170004(Entity* self) {
    s32 angle;
    s32 magnitude;
    s16 baseX, baseY;
    s16 offsetX;
    bool rotate;
    s16 initialX, initialY;
    u8 params;

    if ((PLAYER.ext.player.anim < 0x41 || PLAYER.ext.player.anim > 0x47) ||
        g_Player.unk46 == 0) {
        DestroyEntity(self);
        return;
    }

    params = self->params;
    offsetX = 0xC;
    if (PLAYER.facingLeft) {
        offsetX = -0xC;
    }

    baseX = offsetX + PLAYER.posX.i.hi;
    baseY = PLAYER.posY.i.hi - 0x1A;
    if (PLAYER.drawFlags & ENTITY_SCALEY) {
        baseY = PLAYER.posY.i.hi - 0x1F;
    }

    switch (self->step) {
    case 0:
        rotate = 0;
        self->animSet = 9;
        self->anim = D_15B000_8017B074;
        self->zPriority = PLAYER.zPriority + 2;
        self->facingLeft = 1;
        self->flags = FLAG_UNK_100000 | FLAG_POS_PLAYER_LOCKED | FLAG_UNK_20000;
        self->drawFlags = ENTITY_ROTATE;
        self->ext.weapon.angle = params * 512;
        self->rotate = self->ext.weapon.angle - FIX(1.0 / 64);
        self->attack = self->ext.weapon.parent->attack;
        self->attackElement = self->ext.weapon.parent->attackElement;
        self->hitboxState = self->ext.weapon.parent->hitboxState;
        self->nFramesInvincibility =
            self->ext.weapon.parent->nFramesInvincibility;
        self->stunFrames = self->ext.weapon.parent->stunFrames;
        self->hitEffect = self->ext.weapon.parent->hitEffect;
        self->entityRoomIndex = self->ext.weapon.parent->entityRoomIndex;
        g_api.func_80118894(self);
        self->hitboxWidth = 6;
        self->hitboxHeight = 6;
        self->ext.weapon.unk7E = 0x40;
        self->hitboxOffX = 0;
        self->hitboxOffY = 0;
        self->ext.weapon.lifetime = 0x28;
        self->step++;
        break;
    case 1:
        rotate = 1;
        initialX = self->ext.weapon.unk7E; // ???
        if (self->ext.weapon.unk7E >= 8) {
            self->ext.weapon.unk7E -= 3;
        }
        if (--self->ext.weapon.lifetime == 0x18 && params == 0) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x40, 0), 0);
        }
        self->ext.weapon.angle = self->ext.weapon.angle - 0x20;
        if (self->ext.weapon.lifetime < 0x11) {
            DestroyEntity(self);
            return;
        }
        break;
    }

    angle = self->ext.weapon.angle;
    initialX = self->posX.i.hi;
    magnitude = self->ext.weapon.unk7E;
    initialY = self->posY.i.hi;
    self->posX.i.hi = baseX + (((rcos(angle) >> 4) * magnitude) >> 8);
    self->posY.i.hi = baseY - (((rsin(angle) >> 4) * magnitude) >> 8);
    if (rotate != 0) {
        self->rotate = ratan2(-(s16)(self->posY.i.hi - initialY),
                              (s16)(self->posX.i.hi - initialX));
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
    u8 red, green;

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
            prim->u1 = ((rcos((s32)angle) * 2) >> 8) + 32;
            prim->v1 = -32 - ((rsin((s32)angle) * 2) >> 8);

            if (prim->v0 < 4) {
                prim->v0 = 0xFF;
            }
            if (prim->v1 < 4) {
                prim->v1 = 0xFF;
            }

            prim->u2 = prim->u3 = 0x20;
            prim->v2 = prim->v3 = 0xE0;
            prim->g3 = prim->g2 = 0x7F;
            prim->clut = PAL_FILL_WHITE;
            prim->tpage = 0x1A;
            prim->r1 = prim->b1 = prim->g1 = 0;
            prim->r0 = prim->b0 = prim->g0 = 0;
            prim->r2 = prim->r3 = 0xFF;
            prim->b2 = prim->b3 = 0;
            prim->type = PRIM_GT4;
            prim->priority = PLAYER.zPriority + 2;
            prim->drawMode = DRAW_UNK_200 | DRAW_UNK_100 | DRAW_TPAGE2 |
                             DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;
            prim = prim->next;
        }
        self->ext.weapon.lifetime = 4;
        self->ext.weapon.unk7E = 0x19;
        if (self->params & 0x7F00) {
            self->ext.weapon.unk7E = 40;
        }
        self->step++;
        break;

    case 1:
        if (self->ext.weapon.lifetime < 40) {
            self->ext.weapon.lifetime += 6;
        }
        self->ext.weapon.unk7E--;
        if (!self->ext.weapon.unk7E) {
            DestroyEntity(self);
            return;
        }
        break;
    }

    red = 0x80;
    if (self->ext.weapon.unk7E < 8) {
        red = (self->ext.weapon.unk7E * 16);
    }
    i = 0; // FAKE? why here?
    green = red >> 1;
    posX = self->posX.i.hi;
    posY = self->posY.i.hi;
    lifetime = self->ext.weapon.lifetime;
    prim = &g_PrimBuf[self->primIndex];

    for (i = 0; i < 16; i++) {
        prim->x2 = prim->x3 = posX;
        prim->y2 = prim->y3 = posY;

        prim->r3 = red;
        prim->r2 = red;

        prim->g3 = green;
        prim->g2 = green;

        angle = i * 256;
        prim->x0 = posX + (((rcos(angle) >> 4) * lifetime) >> 8);
        prim->y0 = posY - (((rsin(angle) >> 4) * lifetime) >> 8);

        angle = (i + 1) * 256;
        prim->x1 = posX + (((rcos(angle) >> 4) * lifetime) >> 8);
        prim->y1 = posY - (((rsin(angle) >> 4) * lifetime) >> 8);
        prim = prim->next;
    }
}

void func_ptr_8017000C(Entity* self) {
    Point16 point;
    s32 palette;
    u32 upperParams;
    s32 lowerParams;
    s16 tempX, tempY;

    if ((PLAYER.ext.player.anim < 0x41 || PLAYER.ext.player.anim > 0x47 ||
         g_Player.unk46 == 0) &&
        (self->step == 0)) {
        DestroyEntity(self);
        return;
    }

    upperParams = (self->params >> 8) & 0x7F;
    lowerParams = (u8)self->params;
    if (self->step == 0) {
        self->facingLeft = PLAYER.facingLeft;
        if (upperParams == 1) {
            func_15B000_8017B88C(self, &point, false);
        } else {
            func_15B000_8017B88C(self, &point, true);
        }

        tempX = point.x;
        tempY = point.y;
        self->posX.i.hi += (tempX * lowerParams / 8);
        self->posY.i.hi += (tempY * lowerParams / 8);
        self->posY.i.hi += rand() % 16;
        self->posX.i.hi += rand() % 4;

        SetSpriteBank2(g_Animset2);
        self->animSet = ANIMSET_OVL(0x11);
        self->unk5A = 0x65;
        palette = rand() & 7;
        self->palette = palette + 0x117;
        if (g_HandId != 0) {
            self->palette = palette + 0x12F;
            self->unk5A += 2;
            self->animSet += 2;
        }
        self->anim = D_15B000_8017B0D4;
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
        self->scaleX = 0x80;
        self->scaleY = 0x80;
        self->scaleX = self->scaleY = (rand() & 0x3F) | 0x80;
        self->zPriority = PLAYER.zPriority + (rand() & 1) * 4;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        if (rand() % 3) {
            self->blendMode = BLEND_TRANSP | BLEND_QUARTER;
        }

        self->velocityY = -FIX(0.5);
        if (PLAYER.drawFlags & ENTITY_SCALEY) {
            if (PLAYER.ext.player.anim >= 0x43 &&
                PLAYER.ext.player.anim < 0x45) {
                self->posY.i.hi -= 1;
            } else {
                self->posY.i.hi -= 3;
            }
        }
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        self->enemyId = self->ext.weapon.parent->enemyId;
        self->hitboxOffX = 0;
        self->hitboxOffY = 0;
        self->hitboxWidth = 6;
        self->hitboxHeight = 6;
        self->step++;
    } else {
        self->posY.val += self->velocityY;
        if (self->poseTimer < 0) {
            DestroyEntity(self);
        }
    }
}

s32 func_ptr_80170010(Entity* self) {
    s32 magnitude;
    s16 baseX, baseY;
    s16 offsetX;
    s16 angle;
    s8 params;

    if ((PLAYER.ext.player.anim < 0x41 || PLAYER.ext.player.anim > 0x47 ||
         g_Player.unk46 == 0) &&
        (self->step == 0 || self->step == 1)) {
        DestroyEntity(self);
        return;
    }

    params = self->params;
    offsetX = 0xC;
    if (PLAYER.facingLeft != 0) {
        offsetX = -0xC;
    }

    baseX = offsetX + PLAYER.posX.i.hi;
    baseY = PLAYER.posY.i.hi - 0x1A;
    if (PLAYER.drawFlags & ENTITY_SCALEY) {
        baseY = PLAYER.posY.i.hi - 0x1F;
    }

    switch (self->step) {
    case 0:
        self->facingLeft = 1;
        self->flags = FLAG_POS_PLAYER_LOCKED | FLAG_UNK_20000;
        self->ext.weapon.angle = params * 512;
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        self->enemyId = self->ext.weapon.parent->enemyId;
        self->hitboxWidth = 0;
        self->hitboxHeight = 0;
        self->ext.weapon.unk7E = 0xC;
        self->ext.weapon.lifetime = rand() % 5;
        self->step++;
        break;
    case 1:
        self->ext.weapon.unk7E += 4;
        self->ext.weapon.angle -= 0x20;
        if (self->ext.weapon.unk7E >= 0x40) {
            self->step += 1;
        }
        break;
    case 2:
        self->ext.weapon.unk7E += 4;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        if (self->ext.weapon.unk7E >= 0x70) {
            DestroyEntity(self);
            return;
        }
        break;
    }

    angle = self->ext.weapon.angle;
    magnitude = self->ext.weapon.unk7E;
    self->ext.weapon.lifetime++;
    self->posX.i.hi = baseX + (((rcos(angle) >> 4) * magnitude) >> 8);
    self->posY.i.hi = baseY - (((rsin(angle) >> 4) * magnitude) >> 8);
    if (self->ext.weapon.lifetime % 7 == 0) {
        g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x65, 0), 0);
    }
}

s32 func_ptr_80170014(Entity* self) {
    switch (self->step) {
    case 0:
        SetSpriteBank2(g_Animset2);
        self->animSet = ANIMSET_OVL(0x11);
        self->unk5A = 101;
        self->palette = PAL_UNK_117;
        if (g_HandId != 0) {
            self->palette = PAL_UNK_12F;
            self->unk5A += 2;
            self->animSet += 2;
        }
        self->anim = D_15B000_8017B10C;
        self->zPriority = PLAYER.zPriority + 2;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
        self->scaleX = self->scaleY = 0x100;
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        self->enemyId = self->ext.weapon.parent->enemyId;
        self->hitboxHeight = self->hitboxWidth = 12;
        self->hitboxOffY = self->hitboxOffX = 0;
        self->velocityY = FIX(-0.375);
        g_api.PlaySfx(SFX_FM_EXPLODE_B);
        self->step++;
        return;
    case 1:
        self->posY.val += self->velocityY;
        if (self->poseTimer < 0) {
            DestroyEntity(self);
        }
    }
}

int GetWeaponId(void) { return 49; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

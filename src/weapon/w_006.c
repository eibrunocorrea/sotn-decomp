// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #6. Used by weapons:
// Moon rod, Unknown#172
#include "weapon_private.h"
#include "gen/w_006_1.h"
#include "gen/w_006_2.h"
#define g_Animset w_006_1
#define g_Animset2 w_006_2
#include "sfx.h"

static u16 D_2E000_8017A884[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x1484, 0x8000, 0x0449, 0x2570, 0x3A33, 0x148F, 0x30D3, 0x217A,
     0x1EBA, 0x0842, 0x18C6, 0x294A, 0x41EF, 0x5694, 0x6F59},
    {0x0000, 0x7440, 0x7D60, 0x7EA0, 0x7F83, 0x3969, 0x59B0, 0x1C10, 0x1D7A,
     0x1F5F, 0x0842, 0x18C6, 0x294A, 0x41EF, 0x5694, 0x6F99},
    {0x0000, 0xB544, 0xC5A8, 0x14A9, 0x214D, 0x2217, 0x36DC, 0x1CA4, 0x30E5,
     0x4988, 0x2E75, 0x1DEE, 0x2507, 0x358A, 0x4A0E, 0x5AD4},
    {0x0000, 0x2E40, 0x3340, 0x4BF0, 0x3BFB, 0x3969, 0x59B0, 0x2D22, 0x3DE5,
     0x53D7, 0x0842, 0x18C6, 0x294A, 0x41EF, 0x5694, 0x6F99},
    {0x0000, 0x2E40, 0x3340, 0x4BF0, 0x3BFB, 0x3969, 0x59B0, 0x2D22, 0x3DE5,
     0x53D7, 0x0842, 0x18C6, 0x294A, 0x41EF, 0x5694, 0x6F99},
    {0x0000, 0x1484, 0x8000, 0x0446, 0x38E9, 0x454B, 0x148F, 0x07E0, 0x03E0,
     0x03E0, 0x0842, 0x20A3, 0x2D27, 0x41CD, 0x5694, 0x7B99},
    {0x0000, 0x059F, 0x2A3F, 0x3B9F, 0x5FFF, 0x1171, 0x21F7, 0x1C10, 0x1D7A,
     0x1F5F, 0x0842, 0x18C6, 0x294A, 0x41EF, 0x5694, 0x6F99},
    {0x0000, 0x1041, 0x7CA6, 0x6C26, 0x5986, 0x5846, 0x58A8, 0x590A, 0x598C,
     0x59EE, 0x5A50, 0x5AD2, 0x6E6B, 0x5F49, 0x40A7, 0x598A},
    {0x0000, 0x2061, 0x7085, 0x5C24, 0x5AD2, 0x5986, 0x5846, 0x58A8, 0x590A,
     0x598C, 0x59EE, 0x5A50, 0x5F49, 0x777A, 0x40A7, 0x598A},
    {0x0000, 0x1041, 0x6464, 0x4C23, 0x5A50, 0x5AD2, 0x5986, 0x5846, 0x58A8,
     0x590A, 0x598C, 0x59EE, 0x6E6B, 0x5F49, 0x40A7, 0x598A},
    {0x0000, 0x2061, 0x5843, 0x3C22, 0x59EE, 0x5A50, 0x5AD2, 0x5986, 0x5846,
     0x58A8, 0x590A, 0x598C, 0x5F49, 0x777A, 0x40A7, 0x598A},
    {0x0000, 0x1041, 0x4C23, 0x3041, 0x598C, 0x59EE, 0x5A50, 0x5AD2, 0x5986,
     0x5846, 0x58A8, 0x590A, 0x6E6B, 0x5F49, 0x40A7, 0x598A},
    {0x0000, 0x2061, 0x5843, 0x3C22, 0x590A, 0x598C, 0x59EE, 0x5A50, 0x5AD2,
     0x5986, 0x5846, 0x58A8, 0x5F49, 0x777A, 0x40A7, 0x598A},
    {0x0000, 0x1041, 0x6464, 0x4C23, 0x58A8, 0x590A, 0x598C, 0x59EE, 0x5A50,
     0x5AD2, 0x5986, 0x5846, 0x6E6B, 0x5F49, 0x40A7, 0x598A},
    {0x0000, 0x2061, 0x7085, 0x5C24, 0x5846, 0x58A8, 0x590A, 0x598C, 0x59EE,
     0x5A50, 0x5AD2, 0x5986, 0x5F49, 0x777A, 0x40A7, 0x598A},
    {0x0000, 0x0C41, 0x1BE3, 0x3D8A, 0x2CA1, 0x4503, 0x59A7, 0x5E2B, 0x62AF,
     0x1084, 0x1D08, 0x296C, 0x39F0, 0x4654, 0x52D8, 0x635C},
    {0x0000, 0x3C00, 0x4800, 0x5923, 0x6DC8, 0x7ED1, 0x7F73, 0x7FFF, 0x0400,
     0x3DAD, 0x4E10, 0x66D6, 0x735A, 0x8000, 0x7FB5, 0x0400},
};

static u16 D_2E000_8017AAA4[] = {
    0x0201, 0x0202, 0x0403, 0x0604, 0x0605, 0x0806, 0x0807,
    0x0808, 0x0809, 0x0A0A, 0x0A0B, 0x0A0C, 0x0A0D, 0xFFFF,
};

static u16 D_2E000_8017AAC0[] = {
    0x0A0E, 0x0C0F, 0x0E10, 0x1011, 0x1012, 0x1213, 0x1214,
    0x1415, 0x1216, 0x1C1E, 0x1C1F, 0x1C20, 0x1C21, 0xFFFF,
};

static u16 D_2E000_8017AADC[] = {
    0x0A0E, 0x0C0F, 0x1617, 0x1818, 0x1819, 0x1A1A, 0x1A1B,
    0x1A1C, 0x1A1D, 0x1C1E, 0x1C1F, 0x1C20, 0x1C21, 0xFFFF,
};

static u16 D_2E000_8017AAF8[] = {
    0x0222, 0x0223, 0x0424, 0x0625, 0x0626, 0x0827,
    0x0828, 0x0829, 0x082A, 0x0A2B, 0xFFFF, 0x0000,
};

static u16 D_2E000_8017AB10[] = {
    0x1E2C, 0x1E2D, 0x042E, 0x062F, 0x0630, 0x0831,
    0x0832, 0x0833, 0x0834, 0x0A3C, 0xFFFF, 0x0000,
};

static u16 D_2E000_8017AB28[] = {
    0x1E2C, 0x1E2D, 0x2035, 0x2036, 0x2037, 0x2238,
    0x2239, 0x223A, 0x223B, 0x0A3C, 0xFFFF, 0x0000,
};

// unreferenced; not sure if it belongs to the list above

static u32 D_2E000_8017AB40[] = {
    0x243D0004, 0x243E0004, 0x243F0004, 0x24400004, 0x00000000,
};

static s8 D_2E000_8017AB54[][4] = {
    {0x00, 0x00, 0x00, 0x00}, {0xFD, 0xE6, 0x0C, 0x04},
    {0x1A, 0xE5, 0x10, 0x06}, {0x28, 0xEE, 0x08, 0x08},
    {0x11, 0xF7, 0x0C, 0x08}, {0xF1, 0xFC, 0x04, 0x04},
    {0xF6, 0xF8, 0x0C, 0x04}, {0x13, 0xF5, 0x10, 0x08},
    {0x20, 0xFF, 0x08, 0x08}, {0x0F, 0x08, 0x0C, 0x08},
    {0x16, 0x03, 0x12, 0x04}, {0x11, 0x02, 0x0C, 0x0C},
    {0x1D, 0x13, 0x08, 0x08}, {0x0B, 0x12, 0x0C, 0x08},
    {0xE9, 0x0E, 0x04, 0x04}, {0xF2, 0xE4, 0x0C, 0x04},
    {0x18, 0x04, 0x14, 0x0C}, {0x06, 0xFD, 0x10, 0x08},
    {0x01, 0x00, 0x08, 0x08}, {0x00, 0x00, 0x0F, 0x0F},
    {0x01, 0x02, 0x1C, 0x1C},
};

static u16* D_2E000_8017ABA8[] = {
    D_2E000_8017AAA4, D_2E000_8017AAA4, D_2E000_8017AAC0, D_2E000_8017AADC,
    D_2E000_8017AAF8, D_2E000_8017AB10, D_2E000_8017AB28,
};

static WeaponAnimation D_2E000_8017ABC4[] = {
    {D_2E000_8017ABA8, D_2E000_8017AB54, 0x6, 0x689, 0x48, 0x03, 0},
};

static u16 D_2E000_8017ABD4[] = {
    0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007,
    0x0008, 0x0007, 0x0006, 0x0005, 0x0004, 0x0003, 0x0002,
};

static s32 D_2E000_8017ABF0[] = {
    0x14000, -0x1C000, 0x8000, -0x10000, -0x4000,
};

static u8 D_2E000_8017AC04[6][8] = {
    {0x00, 0x50, 0x10, 0x50, 0x00, 0x60, 0x10, 0x60},
    {0x10, 0x50, 0x20, 0x50, 0x10, 0x60, 0x20, 0x60},
    {0x70, 0x40, 0x80, 0x40, 0x70, 0x50, 0x80, 0x50},
    {0x70, 0x30, 0x78, 0x30, 0x70, 0x38, 0x78, 0x38},
    {0x78, 0x30, 0x80, 0x30, 0x78, 0x38, 0x80, 0x38},
    {0x70, 0x38, 0x78, 0x38, 0x77, 0x40, 0x78, 0x40},
};

static u16* g_WeaponCluts[] = {
    D_2E000_8017A884,
    D_2E000_8017A884,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    WeaponAnimation* anim;
    s8 animIndex;

    self->posX.val = PLAYER.posX.val;
    self->posY.val = PLAYER.posY.val;
    self->facingLeft = PLAYER.facingLeft;
    animIndex = (self->params >> 8) & 0x7f;
    anim = &D_2E000_8017ABC4[animIndex];

    if (PLAYER.ext.weapon.anim < anim->frameStart ||
        PLAYER.ext.weapon.anim >= (anim->frameStart + 7) ||
        g_Player.unk46 == 0) {
        DestroyEntity(self);
        return;
    }

    if (self->step == 0) {
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(16);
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
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        SetWeaponProperties(self, 0);
        self->step++;
    }

    self->ext.weapon.anim = PLAYER.ext.weapon.anim - anim->frameStart;

    if ((PLAYER.poseTimer == 1) && (PLAYER.pose == anim->soundFrame)) {
        g_api.PlaySfx(anim->soundId);
    }

    if (g_api.UpdateUnarmedAnim(anim->frameProps, anim->frames) < 0) {
        DestroyEntity(self);
        return;
    }

    self->drawFlags = PLAYER.drawFlags;
    self->scaleY = PLAYER.scaleY;
    self->rotPivotY = PLAYER.rotPivotY;
}

void func_ptr_80170004(Entity* self) {
    s32 hitboxSize;
    u16 data;

    switch (self->step) {
    case 0:
        self->posY.i.hi += PLAYER.hitboxOffY;
        if (PLAYER.facingLeft != 0) {
            self->posX.i.hi = self->posX.i.hi - PLAYER.hitboxOffX;
        } else {
            self->posX.i.hi = self->posX.i.hi + PLAYER.hitboxOffX;
        }
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->palette = 0x116;
        self->unk5A = 0x64;
        if (g_HandId != 0) {
            self->animSet += 2;
            self->palette += 0x18;
            self->unk5A += 2;
        }
        self->animCurFrame = 0x42;
        self->zPriority = PLAYER.zPriority - 2;
        self->drawFlags = DRAW_COLORS | DRAW_UNK02 | DRAW_TRANSP;
        self->scaleX = self->scaleY = 0x40;
        self->ext.weapon_006.velocityZ = 0x40;

        SetSpeedX(rand() - FIX(4));

        if (self->facingLeft == 0) {
            self->ext.weapon_006.accelerationX = FIX(15.0 / 64);
        } else {
            self->ext.weapon_006.accelerationX = -FIX(15.0 / 64);
        }
        self->velocityY =
            (rand() & 0x1FFF) + D_2E000_8017ABF0[(u8)self->params];
        self->ext.weapon_006.accelerationY = -(self->velocityY >> 4);
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_20000;
        self->rotate = rand();

        if (!(self->params & ~0x8000)) {
            g_api.PlaySfx(SFX_VO_ALU_ATTACK_A);
        }
        SetWeaponProperties(self, 0);
        DestroyEntityWeapon(true);
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        self->step++;
        break;
    case 1:
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        DecelerateX(FIX(5.0 / 32));
        self->scaleX++;
        self->scaleY = self->scaleX;
        if (self->velocityX == 0) {
            self->zPriority = PLAYER.zPriority + 2;
            self->ext.weapon_006.lifetime = 0x18;
            self->step++;
        }
        break;
    case 2:
        self->ext.weapon_006.velocityZ += 8;
        if (--self->ext.weapon_006.lifetime == 0) {
            g_api.PlaySfx(SFX_TRANSFORM);
            self->step++;
        }
        break;
    case 3:
        self->scaleX += 2;
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        self->velocityX += self->ext.weapon_006.accelerationX;
        self->velocityY += self->ext.weapon_006.accelerationY;
        if (!(self->ext.weapon_006.unk7C & 1)) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x40, 0), 0);
        }
        break;
    case 4:
        if (--self->ext.weapon_006.lifetime == 0) {
            DestroyEntity(self);
            return;
        }
        break;
    }

    if (self->step != 4) {
        self->scaleY = self->scaleX;
        self->rotate = self->rotate + self->ext.weapon_006.velocityZ;
        data = D_2E000_8017ABD4[(self->ext.weapon_006.unk7C >> 1) % 14];
        if (self->params & 0x8000) {
            self->palette = data + 0x12E;
        } else {
            self->palette = data + 0x116;
        }
        self->ext.weapon_006.unk7C++;
        hitboxSize = (self->scaleX * 3) >> 5;
        self->hitboxWidth = hitboxSize;
        self->hitboxHeight = hitboxSize;
        if (self->hitFlags != 0) {
            self->palette = PAL_FLAG(PAL_FILL_WHITE);
            self->blendMode = BLEND_TRANSP;
            self->ext.weapon_006.lifetime = 8;
            self->step = 4;
        }
        if (self->ext.weapon_006.unk7C % 10 == 0 && !(self->params & ~0x8000)) {
            g_api.PlaySfx(SFX_WEAPON_SWISH_B);
        }
    }
}

static s32 func_2E000_8017B6A0(Primitive* prim, s32 x, s32 y) {
    s32 size;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    u8* uvPtr;

    // Should be able to do this as an array access but nope
    uvPtr = D_2E000_8017AC04[0];
    uvPtr += prim->b0 * 8;

    if (prim->b0 >= 3) {
        size = 4;
    } else {
        size = 6;
    }
    if (prim->b0 == 6) {
        return -1;
    }
    left = x - size;
    top = y - size;
    right = x + size;
    bottom = y + size;

    prim->x0 = left;
    prim->y0 = top;
    prim->x1 = right;
    prim->y1 = top;
    prim->x2 = left;
    prim->y2 = bottom;
    prim->x3 = right;
    prim->y3 = bottom;

    prim->u0 = *uvPtr++;
    prim->v0 = *uvPtr++;
    prim->u1 = *uvPtr++;
    prim->v1 = *uvPtr++;
    prim->u2 = *uvPtr++;
    prim->v2 = *uvPtr++;
    prim->u3 = *uvPtr++;
    prim->v3 = *uvPtr++;
    if (!(++prim->b1 & 1)) {
        prim->b0++;
    }
    return 0;
}

void func_ptr_80170008(Entity* self) {
    Primitive* prim;
    s32 posX, posY;
    s32 range;

    if (self->step == 0) {
        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, 1);

        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }

        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_HAS_PRIMS;
        self->velocityY = FIX(1.0 / 2.0);
        range = 24;
        posX = (rand() % range) - 0xC;
        self->posX.i.hi += posX;
        posY = (rand() % range) - 0xC;
        self->posY.i.hi += posY;

        prim = &g_PrimBuf[self->primIndex];
        prim->clut = PAL_UNK_1B0;
        prim->tpage = 0x1A;
        prim->b0 = 0;
        prim->b1 = 0;
        prim->priority = self->zPriority + 4;
        prim->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_TRANSP;

        func_2E000_8017B6A0(prim, self->posX.i.hi, self->posY.i.hi);
        self->step++;
    } else {
        self->posY.val += self->velocityY;
        prim = &g_PrimBuf[self->primIndex];
        if (func_2E000_8017B6A0(prim, self->posX.i.hi, self->posY.i.hi) != 0) {
            DestroyEntity(self);
        }
    }
}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 6; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

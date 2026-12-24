// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #19. Used by weapons:
// Neutron bomb
#include "weapon_private.h"
#include "gen/w_019_1.h"
#include "gen/w_019_2.h"
#define g_Animset w_019_1
#define g_Animset2 w_019_2

static u16 D_89000_8017A30C[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x1463, 0x3527, 0x4DAC, 0x5A52, 0x6B18, 0x03E0, 0x0443, 0x0486,
     0x04EA, 0x098E, 0x1A12, 0x2E97, 0x3F1B, 0x53BF, 0x7FFF},
    {0x0000, 0x8420, 0x8421, 0x8441, 0x8842, 0x8C63, 0x9084, 0x98C6, 0xA0E6,
     0xA907, 0xB128, 0xB969, 0xC18A, 0xD60C, 0xEA8E, 0xFF11},
    {0x0000, 0x8400, 0x8820, 0x8C21, 0x9041, 0x9442, 0x9863, 0x9C84, 0xD460,
     0xECC0, 0xF180, 0xF604, 0xFA85, 0xFF4B, 0xFFD5, 0xFFFF},
    {0x0000, 0x1802, 0x1804, 0x1806, 0x1808, 0x180A, 0x180C, 0x180E, 0x1810,
     0x1812, 0x1814, 0x1816, 0x1818, 0x181A, 0x181C, 0x181E},
    {0x0000, 0x2002, 0x2004, 0x2006, 0x2008, 0x200A, 0x200C, 0x200E, 0x2010,
     0x2012, 0x2014, 0x2016, 0x2018, 0x201A, 0x201C, 0x201E},
    {0x0000, 0x2802, 0x2804, 0x2806, 0x2808, 0x280A, 0x280C, 0x280E, 0x2810,
     0x2812, 0x2814, 0x2816, 0x2818, 0x281A, 0x281C, 0x281E},
    {0x0000, 0x3002, 0x3004, 0x3006, 0x3008, 0x300A, 0x300C, 0x300E, 0x3010,
     0x3012, 0x3014, 0x3016, 0x3018, 0x301A, 0x301C, 0x301E},
    {0x0000, 0x3802, 0x3804, 0x3806, 0x3808, 0x380A, 0x380C, 0x380E, 0x3810,
     0x3812, 0x3814, 0x3816, 0x3818, 0x381A, 0x381C, 0x381E},
    {0x0000, 0x4002, 0x4004, 0x4006, 0x4008, 0x400A, 0x400C, 0x400E, 0x4010,
     0x4012, 0x4014, 0x4016, 0x4018, 0x401A, 0x401C, 0x401E},
    {0x0000, 0x4802, 0x4804, 0x4806, 0x4808, 0x480A, 0x480C, 0x480E, 0x4810,
     0x4812, 0x4814, 0x4816, 0x4818, 0x481A, 0x481C, 0x481E},
    {0x0000, 0x5002, 0x5004, 0x5006, 0x5008, 0x500A, 0x500C, 0x500E, 0x5010,
     0x5012, 0x5014, 0x5016, 0x5018, 0x501A, 0x501C, 0x501E},
    {0x0000, 0x5802, 0x5804, 0x5806, 0x5808, 0x580A, 0x580C, 0x580E, 0x5810,
     0x5812, 0x5814, 0x5816, 0x5818, 0x581A, 0x581C, 0x581E},
    {0x0000, 0x6002, 0x6004, 0x6006, 0x6008, 0x600A, 0x600C, 0x600E, 0x6010,
     0x6012, 0x6014, 0x6016, 0x6018, 0x601A, 0x601C, 0x601E},
    {0x0000, 0x6802, 0x6804, 0x6806, 0x6808, 0x680A, 0x680C, 0x680E, 0x6810,
     0x6812, 0x6814, 0x6816, 0x6818, 0x681A, 0x681C, 0x681E},
    {0x0000, 0x7002, 0x7004, 0x7006, 0x7008, 0x700A, 0x700C, 0x700E, 0x7010,
     0x7012, 0x7014, 0x7016, 0x7018, 0x701A, 0x701C, 0x701E},
    {0x0000, 0x7802, 0x7804, 0x7806, 0x7808, 0x780A, 0x780C, 0x780E, 0x7810,
     0x7812, 0x7814, 0x7816, 0x7818, 0x781A, 0x781C, 0x781E},
    {0x0000, 0x0042, 0x0044, 0x0046, 0x0048, 0x004A, 0x004C, 0x004E, 0x0050,
     0x0052, 0x0054, 0x0056, 0x0058, 0x005A, 0x005C, 0x005E},
};

static AnimationFrame D_89000_8017A52C[] = {
    POSE(1, 1, 0), POSE(1, 2, 0),  POSE(1, 3, 0), POSE(1, 4, 0),
    POSE(2, 5, 0), POSE(64, 6, 0), POSE_END,
};

static u16* g_WeaponCluts[] = {
    D_89000_8017A30C,
    D_89000_8017A30C,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    Primitive* prim;
    u16 baseX, baseY;
    u16 offset;

    switch (self->step) {
    case 0:
        self->posX.i.hi = PLAYER.posX.i.hi;
        self->posY.i.hi = PLAYER.posY.i.hi;
        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, 1);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }

        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->palette = PAL_UNK_110;
        self->unk5A = 0x64;
        if (g_HandId != 0) {
            self->animSet += 2;
            self->palette += 0x18;
            self->unk5A += 2;
        }

        prim = &g_PrimBuf[self->primIndex];
        prim->tpage = 0x1A;
        prim->clut = PAL_UNK_1B0;
        prim->u2 = prim->u0 = 0x40;
        prim->v0 = prim->v1 = 0xC0;
        prim->u3 = prim->u1 = 0x7F;
        prim->v2 = prim->v3 = 0xFF;
        prim->r3 = prim->g3 = prim->b3 = 0;
        prim->r2 = prim->g2 = prim->b2 = 0;
        prim->r1 = prim->g1 = prim->b1 = 0;
        prim->r0 = prim->g0 = prim->b0 = 0;

        prim->priority = PLAYER.zPriority + 4;
        prim->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;

        self->ext.weapon.unk7E = 0x7F;
        self->facingLeft = 0;
        self->flags =
            FLAG_KEEP_ALIVE_OFFCAMERA | FLAG_HAS_PRIMS | FLAG_POS_PLAYER_LOCKED;
        self->zPriority = PLAYER.zPriority + 4;
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY | ENTITY_ROTATE;
        self->scaleX = self->scaleY = 0x100;

        g_api.PlaySfx(SFX_WEAPON_APPEAR);
        g_api.PlaySfx(SFX_EXPLODE_A);
        g_Player.timers[12] = 4;
        self->step++;
        break;
    case 1:
        self->posX.i.hi = PLAYER.posX.i.hi;
        self->posY.i.hi = PLAYER.posY.i.hi;
        if (self->ext.weapon.unk7E > 8) {
            self->ext.weapon.unk7E -= 16;
        } else {
            g_PrimBuf[self->primIndex].drawMode = DRAW_HIDE;
            self->anim = D_89000_8017A52C;
            self->ext.weapon.unk7E = 0;
            self->flags |= FLAG_UNK_100000;
            SetWeaponProperties(self, 0);
            self->step++;
        }
        break;
    case 2:
        self->hitboxState = 0;
        self->posX.i.hi = PLAYER.posX.i.hi;
        self->posY.i.hi = PLAYER.posY.i.hi;
        if (self->poseTimer == 1 && self->pose == 3) {
            self->blendMode = BLEND_TRANSP | BLEND_ADD;
        }
        if (self->pose == 5) {
            self->opacity = 0x80;
            self->flags &= ~FLAG_POS_PLAYER_LOCKED;
            self->drawFlags |= ENTITY_OPACITY;
            self->step++;
        }
        break;
    case 3:
        self->scaleX += 0x10;
        self->scaleY = self->scaleX;
        self->rotate += ROT(5.625);
        if (self->opacity >= 5) {
            self->opacity += 0xFE;
        }
        if (self->poseTimer < 0) {
            DestroyEntity(self);
            return;
        }
        break;
    }

    prim = &g_PrimBuf[self->primIndex];
    offset = self->ext.weapon.unk7E;
    baseX = self->posX.i.hi;
    baseY = self->posY.i.hi;
    prim->x0 = prim->x2 = baseX - offset;
    prim->x1 = prim->x3 = baseX + offset;
    prim->y0 = prim->y1 = baseY - offset;
    prim->y2 = prim->y3 = baseY + offset;
    prim->b3 += 0x10;
    if (prim->b3 >= 0x80) {
        prim->b3 = 0x80;
    }
    prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 = prim->b1 = prim->r2 =
        prim->g2 = prim->b2 = prim->r3 = prim->g3 = prim->b3;
}

s32 func_ptr_80170004(Entity* self) {}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 19; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

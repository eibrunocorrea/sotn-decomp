// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #22. Used by weapons:
// Magic Missile
#include "weapon_private.h"
#include "gen/w_022_1.h"
#include "gen/w_022_2.h"
#define g_Animset w_022_1
#define g_Animset2 w_022_2
#include "sfx.h"

static u16 D_9E000_8017A540[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x0537, 0x0557, 0x0998, 0x0DB9, 0x11F9, 0x161A, 0x1A5B, 0x1E9C,
     0x26FD, 0x2F3D, 0x3B7E, 0x4B9E, 0x5BDE, 0x6FDE, 0x7FFF},
    {0x0000, 0x0842, 0x294A, 0x62D6, 0x7318, 0x1171, 0x7C00, 0x055A, 0x0DDF,
     0x163F, 0x1E9F, 0x2B1F, 0x377F, 0x43FF, 0x63FF, 0x7FFF},
    {0x0000, 0x0515, 0x0537, 0x0559, 0x097B, 0x099D, 0x0DDF, 0x163F, 0x1E9F,
     0x26BF, 0x2EFF, 0x373F, 0x3F5F, 0x479F, 0x4FDF, 0x57FF},
    {0x0000, 0x7C00, 0x7C00, 0x7C00, 0x7C00, 0x7C00, 0x7C00, 0x43FF, 0x4BFF,
     0x53FF, 0x5BFF, 0x63FF, 0x67FF, 0x6FFF, 0x77FF, 0x7FFF},
    {0x0000, 0x2002, 0x2004, 0x2006, 0x2008, 0x200A, 0x200C, 0x200E, 0x2010,
     0x2012, 0x2014, 0x2016, 0x2018, 0x201A, 0x201C, 0x201E},
    {0x0000, 0x2002, 0x2004, 0x2006, 0x2008, 0x200A, 0x200C, 0x200E, 0x2010,
     0x2012, 0x2014, 0x2016, 0x2018, 0x201A, 0x201C, 0x201E},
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

static AnimationFrame D_9E000_8017A760[] = {
    POSE(2, 1, 0), POSE(2, 2, 0), POSE(2, 3, 0), POSE(2, 4, 0),
    POSE(2, 5, 0), POSE(2, 6, 0), POSE_END,
};

static AnimationFrame D_9E000_8017A77C[] = {
    POSE(1, 7, 0),   POSE(1, 8, 0),  POSE(1, 9, 0),  POSE(3, 10, 0),
    POSE(1, 8, 0),   POSE(1, 11, 0), POSE(2, 12, 0), POSE(2, 13, 0),
    POSE(2, 14, 0),  POSE(2, 15, 0), POSE(2, 16, 0), POSE(2, 17, 0),
    POSE(2, 18, 0),  POSE(2, 19, 0), POSE(2, 20, 0), POSE(2, 21, 0),
    POSE(2, 22, 0),  POSE(3, 23, 0), POSE(4, 24, 0), POSE(2, 29, 0),
    POSE(15, 25, 0), POSE(1, 26, 0), POSE(1, 27, 0), POSE(1, 26, 0),
    POSE(1, 27, 0),  POSE(2, 26, 0), POSE(2, 27, 0), POSE(2, 26, 0),
    POSE(3, 27, 0),  POSE(3, 26, 0), POSE(4, 27, 0), POSE(5, 26, 0),
    POSE_END,
};

static AnimationFrame D_9E000_8017A800[] = {
    POSE(2, 28, 0),
    POSE_LOOP(0),
};

static u16* g_WeaponCluts[] = {
    D_9E000_8017A540,
    D_9E000_8017A540,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    s16 deltaX;

    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(16);
        self->palette = PAL_UNK_110;
        self->unk5A = 0x64;

        if (g_HandId != 0) {
            self->animSet += 2;
            self->palette += 0x18;
            self->unk5A += 2;
        }

        self->zPriority = PLAYER.zPriority + 2;
        self->facingLeft = PLAYER.facingLeft;
        self->flags = FLAG_UNK_100000 | FLAG_POS_PLAYER_LOCKED;
        self->anim = D_9E000_8017A77C;

        deltaX = (self->facingLeft) ? 32 : -32;
        self->posY.i.hi -= 6;
        self->posX.i.hi += deltaX;

        g_api.PlaySfx(SFX_MAGIC_WEAPON_APPEAR_A);
        DestroyEntityWeapon(1);
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        self->step++;
        break;

    case 1:
        if (self->poseTimer < 0) {
            self->ext.timer.t = 16;
            self->drawFlags |= DRAW_MENU;
            self->step++;
        }
        if (self->pose == 20 && self->poseTimer == 2 &&
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x38, 0), 0)) {
            g_api.PlaySfx(SFX_ARROW_SHOT_A);
        }
        break;

    case 2:
        self->ext.timer.t--;
        if (self->ext.timer.t == 0) {
            DestroyEntity(self);
        }
        break;
    }
}

s32 func_ptr_80170004(Entity* self) {
    switch (self->step) {
    case 0:
        if (self->ext.weapon.parent->entityId == 0) {
            DestroyEntity(self);
            break;
        }
        self->facingLeft = self->ext.weapon.parent->facingLeft;
        self->animSet = self->ext.weapon.parent->animSet;
        self->anim = D_9E000_8017A800;
        self->zPriority = PLAYER.zPriority + 2;
        self->unk5A = self->ext.weapon.parent->unk5A;
        self->palette = self->ext.weapon.parent->palette;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        SetSpeedX(FIX(5));
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        self->hitboxOffX = 8;
        self->hitboxWidth = 8;
        self->hitboxHeight = 4;
        self->step++;
        break;
    case 1:
        if (self->hitFlags == 1) {
            self->poseTimer = 0;
            self->pose = 0;
            self->anim = D_9E000_8017A760;
            self->step++;
        } else {
            self->posX.val += self->velocityX;
        }
        break;
    case 2:
        if (self->poseTimer < 0) {
            DestroyEntity(self);
        }
        break;
    }
}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 22; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

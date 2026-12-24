// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #18. Used by weapons:
// Power of Sire
#include "weapon_private.h"
#include "gen/w_018_1.h"
#include "gen/w_018_2.h"
#define g_Animset w_018_1
#define g_Animset2 w_018_2
#include "sfx.h"

static u16 D_82000_8017A488[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0xED08, 0xE0E7, 0xD8C6, 0xD0C6, 0xC8A5, 0xBC84, 0xB484, 0xAC63,
     0xA442, 0x9842, 0x9021, 0x8800, 0x8000, 0x8800, 0xFE10},
    {0x0000, 0xDAA8, 0xD267, 0xCA26, 0xC1E6, 0xB9C5, 0xB184, 0xAD44, 0xA503,
     0x9CE2, 0x94A2, 0x8C61, 0x8420, 0x8000, 0x8420, 0xFFF0},
    {0x0000, 0xA2C8, 0x9E87, 0x9A46, 0x9A06, 0x95C5, 0x9184, 0x9164, 0x8D23,
     0x88E2, 0x88A2, 0x8461, 0x8020, 0x8000, 0x8040, 0xC3F0},
    {0x0000, 0xA2F6, 0x9EB4, 0x9A72, 0x9A30, 0x95EE, 0x91AC, 0x916B, 0x8D29,
     0x88E7, 0x88A5, 0x8463, 0x8021, 0x8000, 0x8021, 0xC3FF},
    {0x0000, 0xA218, 0x9DD6, 0x99B4, 0x9992, 0x9550, 0x912E, 0x910C, 0x8CCA,
     0x88A8, 0x8886, 0x8444, 0x8022, 0x8000, 0x8022, 0xC31F},
    {0x0000, 0xA118, 0x9CF6, 0x98D4, 0x98D2, 0x94B0, 0x908E, 0x908C, 0x8C6A,
     0x8848, 0x8846, 0x8424, 0x8002, 0x8000, 0x8002, 0xC21F},
    {0x0000, 0xE116, 0xD8F4, 0xD0D2, 0xC8D0, 0xC0AE, 0xB88C, 0xB08B, 0xA869,
     0xA047, 0x9845, 0x9023, 0x8801, 0x8000, 0x8401, 0xEE1B},
    {0x0000, 0x8400, 0x8401, 0x8421, 0x8441, 0x8841, 0x8842, 0x8862, 0x8C62,
     0x8C63, 0x8C83, 0x9084, 0x90A4, 0x94A5, 0x8420, 0xBDEF},
    {0x0000, 0xB190, 0xAD6E, 0x9D0B, 0x98C7, 0x9086, 0x8C63, 0x8843, 0x8842,
     0x8821, 0x8421, 0x8420, 0xB9D2, 0xC214, 0xCA57, 0xD6B9},
    {0x0000, 0xB9AF, 0xB58D, 0xA12A, 0x98E6, 0x94A4, 0x8C83, 0x8C42, 0x8842,
     0x8441, 0x8421, 0x8021, 0xB9D2, 0xC613, 0xD275, 0xE2D7},
    {0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800,
     0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800},
    {0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800,
     0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800},
    {0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800,
     0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800},
    {0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800,
     0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800},
    {0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800,
     0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800},
    {0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800,
     0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800},
    {0x0000, 0x0042, 0x0044, 0x0046, 0x0048, 0x004A, 0x004C, 0x004E, 0x0050,
     0x0052, 0x0054, 0x0056, 0x0058, 0x005A, 0x005C, 0x005E},
};

static AnimationFrame D_82000_8017A6A8[] = {
    POSE(1, 1, 0),  POSE(1, 2, 0),  POSE(2, 3, 0),  POSE(2, 4, 0),
    POSE(2, 5, 0),  POSE(2, 6, 0),  POSE(2, 7, 0),  POSE(2, 8, 0),
    POSE(2, 9, 0),  POSE(2, 10, 0), POSE(2, 11, 0), POSE(4, 10, 0),
    POSE(2, 12, 0), POSE(2, 13, 0), POSE_END,
};

static AnimationFrame D_82000_8017A6E4[] = {
    POSE(1, 14, 0), POSE(1, 15, 0), POSE(1, 14, 0), POSE(1, 16, 0),
    POSE(1, 14, 0), POSE(1, 20, 0), POSE(1, 17, 0), POSE(1, 14, 0),
    POSE(1, 18, 0), POSE(1, 14, 0), POSE(1, 19, 0), POSE(1, 14, 0),
    POSE(1, 20, 0), POSE_LOOP(0),
};

static AnimationFrame D_82000_8017A71C[] = {
    POSE(1, 21, 0),
    POSE_LOOP(0),
};

static AnimationFrame D_82000_8017A724[] = {
    POSE(1, 22, 0),
    POSE(1, 23, 0),
    POSE_LOOP(0),
};

static u16* g_WeaponCluts[] = {
    D_82000_8017A488,
    D_82000_8017A488,
};

#include "shared.h"

static s32 g_DebugWaitInfoTimer;

static void DebugShowWaitInfo(const char* msg) {
    g_CurrentBuffer = g_CurrentBuffer->next;
    FntPrint(msg);
    if (g_DebugWaitInfoTimer++ & 4) {
        FntPrint("\no\n");
    }
    DrawSync(0);
    VSync(0);
    PutDrawEnv(&g_CurrentBuffer->draw);
    PutDispEnv(&g_CurrentBuffer->disp);
    FntFlush(-1);
}

static void DebugInputWait(const char* msg) {
    while (PadRead(0))
        DebugShowWaitInfo(msg);
    while (!PadRead(0))
        DebugShowWaitInfo(msg);
}

void EntityWeaponAttack(Entity* self) {
    self->hitboxState = 0;
    switch (self->step) {
    // bat appears
    case 0:
        self->posX.i.hi = PLAYER.posX.i.hi;
        self->posY.i.hi = PLAYER.posY.i.hi - 0x38;
        SetSpriteBank1(g_Animset);

        self->animSet = ANIMSET_OVL(0x10);
        self->palette = PAL_UNK_110;
        self->unk5A = 0x64;
        if (g_HandId != 0) {
            self->animSet += 2;
            self->palette += 0x18;
            self->unk5A += 2;
        }
        self->facingLeft = 0;
        self->flags = FLAG_KEEP_ALIVE_OFFCAMERA | FLAG_UNK_100000;
        self->zPriority = PLAYER.zPriority - 4;
        self->anim = D_82000_8017A6A8;
        SetWeaponProperties(self, 1);
        g_api.PlaySfx(SFX_MAGIC_WEAPON_APPEAR_B);
        g_Player.timers[12] = 4;
        self->step++;
        break;
    // image of dracula appears
    case 1:
        if (self->poseTimer < 0) {
            self->blendMode = BLEND_TRANSP | BLEND_ADD;
            self->anim = D_82000_8017A6E4;
            self->pose = 0;
            self->poseTimer = 0;
            self->ext.weapon.lifetime = 71;
            g_api.func_80118C28(5);
            g_api.ShakeCamera(SHAKE_Y_SMALL2);
            g_api.PlaySfx(SFX_TELEPORT_BANG_A);
            self->step++;
        }
        break;
    // emit starbursts
    case 2:
        if (self->ext.weapon.lifetime % 8 == 0 &&
            self->ext.weapon.lifetime >= 9 &&
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x38, 0), 0)) {
            g_api.func_80118C28(6);
            SetWeaponProperties(self, 0);
        }

        self->ext.weapon.lifetime--;
        if ((self->ext.weapon.lifetime) == 0) {
            self->drawFlags = ENTITY_SCALEY | ENTITY_SCALEX;
            self->scaleY = 256;
            self->scaleX = 256;
            self->ext.weapon.lifetime = 14;
            self->step++;
        }
        break;
    // squish and explode
    case 3:
        self->scaleX -= 32;
        if (self->scaleY < 1024) {
            self->scaleY += 192;
        }
        if (self->scaleX == 64) {
            self->rotPivotX = 1;
            g_api.PlaySfx(SFX_TELEPORT_BANG_B);
            g_api.CreateEntFactoryFromEntity(self, FACTORY(4, 12), 0);
        }
        if (self->scaleX == 32) {
            self->palette = PAL_FLAG(PAL_FILL_WHITE);
        }
        if (self->scaleX <= 0) {
            self->scaleX = 6;
        }

        self->ext.weapon.lifetime--;
        if (self->ext.weapon.lifetime == 0) {
            DestroyEntity(self);
        }
        break;
    }
}

s32 func_ptr_80170004(Entity* self) {
    s16 angle;
    s32 scale;

    if (self->ext.weapon.parent->ext.weapon.equipId != 0x48) {
        DestroyEntity(self);
        return;
    }

    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        if (g_HandId != 0) {
            self->animSet = ANIMSET_OVL(0x12);
        }

        if (self->ext.weapon.parent->palette >= 0x128U) {
            self->palette = PAL_UNK_128;
        } else {
            self->palette = PAL_UNK_110;
        }

        self->unk5A = self->ext.weapon.parent->unk5A;
        self->facingLeft = 0;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->zPriority = PLAYER.zPriority - 2;
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
        self->anim = D_82000_8017A724;
        self->scaleX = self->scaleY = 256;

        angle = rand();
        self->velocityX = rcos(angle) << 7;
        self->velocityY = -(rsin(angle) << 7);

        scale = rand() & 7;
        self->posX.val += scale * self->velocityX;
        self->posY.val += (scale + 2) * self->velocityY;

        g_api.PlaySfx(SFX_MAGIC_SWITCH);
        self->ext.weapon.lifetime = 6;
        self->step++;
        break;

    case 1:
        self->ext.weapon.lifetime--;
        if (self->ext.weapon.lifetime == 0) {
            self->step++;
        }
        break;

    case 2:
        if (self->scaleX < 512) {
            self->scaleX += 16;
        }
        self->scaleY = self->scaleX;
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        break;
    }
}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 18; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

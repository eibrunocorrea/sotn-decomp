// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #42. Used by weapons:
// Monster vial 3
#include "weapon_private.h"
#include "gen/w_042_1.h"
#include "gen/w_042_2.h"
#define g_Animset w_042_1
#define g_Animset2 w_042_2
#include "sfx.h"

static u16 D_12A000_8017A3E4[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x0C63, 0x2507, 0x35AD, 0x4631, 0x56B5, 0x6B5A, 0x35A6, 0x01FD,
     0x03E1, 0x03E1, 0x07E1, 0x0011, 0x001B, 0x03E0, 0x0421},
    {0x0000, 0xA4C6, 0xA8E7, 0xAD29, 0xB16B, 0xB5AD, 0xB9CE, 0xBDEF, 0xC210,
     0xC631, 0xCA52, 0xCE73, 0xD294, 0xD6B5, 0xDAD6, 0xE2F6},
    {0x0000, 0x1C65, 0x2065, 0x2886, 0x30A7, 0x34C8, 0x3CE9, 0x450A, 0x4D2B,
     0x558C, 0x5E0E, 0x6670, 0x6EF1, 0x7753, 0x7FD5, 0x7FFF},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
    {0x0000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000,
     0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000},
};

static AnimationFrame D_12A000_8017A604[] = {
    POSE(6, 1, 1), POSE(4, 2, 1), POSE(4, 3, 1), POSE(6, 4, 1),
    POSE(5, 5, 1), POSE(6, 6, 1), POSE_LOOP(0),
};

static AnimationFrame D_12A000_8017A620[] = {
    POSE(5, 1, 1),    POSE(5, 2, 1),     POSE(5, 7, 1),    POSE(6, 8, 1),
    POSE(5, 9, 1),    POSE(5, 0x0A, 1),  POSE(5, 0x0B, 1), POSE(16, 0x0C, 1),
    POSE(5, 0x0D, 1), POSE(5, 0x0E, 1),  POSE(5, 9, 1),    POSE(5, 0x0A, 1),
    POSE(5, 0x0B, 1), POSE(16, 0x0C, 1), POSE(5, 0x0D, 1), POSE(5, 0x0E, 1),
    POSE(5, 9, 1),    POSE(5, 0x0A, 1),  POSE(5, 0x0B, 1), POSE(31, 0x0C, 1),
    POSE(4, 4, 1),    POSE(4, 5, 1),     POSE(4, 6, 1),    POSE(64, 1, 1),
    POSE_END,
};

static AnimationFrame D_12A000_8017A684[] = {
    POSE(2, 0x17, 0), POSE(1, 0x18, 0), POSE(2, 0x19, 0), POSE(1, 0x1A, 0),
    POSE(1, 0x1B, 0), POSE(1, 0x1C, 0), POSE(1, 0x1D, 0), POSE(1, 0x19, 0),
    POSE(1, 0x18, 0), POSE_END,
};

static AnimationFrame D_12A000_8017A6AC[] = {
    POSE(128, 0x15, 5),
    POSE_END,
};

static AnimationFrame D_12A000_8017A6B4[] = {
    POSE(128, 0x16, 0),
    POSE_END,
};

static AnimationFrame D_12A000_8017A6BC[] = {
    POSE(8, 1, 1), POSE(6, 6, 0), POSE(5, 5, 0), POSE(6, 4, 0),
    POSE(4, 3, 0), POSE(4, 2, 0), POSE(6, 1, 0), POSE_LOOP(1),
};

static FrameProperty D_12A000_8017A6DC[] = {
    {0, 0, 0, 0},     {-1, 0, 4, 18}, {-64, -40, 0, 0},
    {-64, -64, 0, 0}, {0, 0, 7, 7},   {0, 0, 3, 3},
};

static s32 D_12A000_8017A6F4[] = {
    0xE000,
    0x10000,
    0xC000,
    0x12000,
};

static AnimationFrame D_12A000_8017A704[] = {
    POSE(2, 1, 0), POSE(2, 2, 0), POSE(2, 3, 0), POSE(2, 4, 0), POSE(2, 5, 0),
    POSE(2, 4, 0), POSE(2, 3, 0), POSE(2, 4, 0), POSE(2, 3, 0), POSE(2, 4, 0),
    POSE(2, 5, 0), POSE(1, 6, 0), POSE(1, 7, 0), POSE(1, 8, 0), POSE_END,
};

static s32 D_12A000_8017A740[] = {
    -0x10000,
    -0x18000,
    -0x20000,
};

static s32 D_12A000_8017A74C[] = {
    -0x40000,
    -0x48000,
    -0x50000,
};

static u16* g_WeaponCluts[] = {
    D_12A000_8017A3E4,
};

#include "shared.h"

// data

// bss
static s32 g_DebugWaitInfoTimer;
static s32 D_12A000_8017B5F0;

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

void func_12A000_8017AC08(void) {
    RECT rect;
    u16* dst;
    s16 color;

    color = (g_GameTimer >> 1) % 2 ? 0x039C : 0x199D;
    dst = (u16*)g_Clut + (g_HandId * N_WEAPON_PAL + 0x110) * COLORS_PER_PAL;
    dst[8] = color;

    rect.x = 0;
    rect.y = 0xF1;
    rect.w = 0x100;
    rect.h = 3;
    dst = (u16*)g_Clut + 0x1100;
    LoadImage(&rect, (u_long*)dst);
}

void EntityWeaponAttack(Entity* self) {
    Collider col;
    s32 var_a2;
    s16 xMod;

    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(16);
        self->palette = PAL_UNK_110;
        self->unk5A = 0x64;
        if (g_HandId != 0) {
            self->palette += 0x18;
            self->unk5A += 2;
            self->animSet += 2;
        }

        self->zPriority = PLAYER.zPriority + 2;
        self->facingLeft = PLAYER.facingLeft;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->anim = D_12A000_8017A6B4;
        self->posY.i.hi -= 4;

        D_12A000_8017B5F0 %= 4;
        SetSpeedX(D_12A000_8017A6F4[D_12A000_8017B5F0]);
        self->velocityY = -FIX(2.5);
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        D_12A000_8017B5F0++;
        self->step++;
        break;
    case 1:
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        self->velocityY += FIX(0.15625);
        g_api.CheckCollision(self->posX.i.hi, self->posY.i.hi, &col, 0);
        if (col.effects & EFFECT_SOLID) {
            self->posY.i.hi += col.unk18;
            self->anim = D_12A000_8017A684;
            self->poseTimer = 0;
            self->pose = 0;
            self->blendMode = BLEND_TRANSP | BLEND_ADD;
            g_api.PlaySfxVolPan(SFX_GLASS_BREAK_A, 0x50, 0);
            // TODO: FACTORY()
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(56, 0), 0);
            self->step++;
            return;
        }

        if (self->velocityX < 0) {
            xMod = -4;
        } else {
            xMod = 4;
        }
        g_api.CheckCollision(
            (s16)(xMod + self->posX.i.hi), self->posY.i.hi, &col, 0);
        if (col.effects & EFFECT_SIDE) {
            if (xMod < 0) {
                self->posX.i.hi += col.unkC;
            } else {
                self->posX.i.hi += col.unk4;
            }
            self->velocityX /= -2;
        }

        g_api.CheckCollision(
            self->posX.i.hi, (s16)(self->posY.i.hi - 8), &col, 0);
        if (col.effects & EFFECT_SOLID) {
            self->posY.i.hi += col.unk20 + 1;
            self->velocityY = FIX(1);
            self->velocityX /= 2;
            return;
        }
        break;
    case 2:
        if (self->poseTimer < 0) {
            DestroyEntity(self);
        }
        break;
    }
}

s32 func_ptr_80170004(Entity* self) {
    s32 unk;

    switch (self->step) {
    case 0:
        self->animSet = self->ext.weapon.parent->animSet;
        self->unk5A = self->ext.weapon.parent->unk5A;
        self->palette = self->ext.weapon.parent->palette;
        self->facingLeft = (self->facingLeft + 1) & 1;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        self->zPriority = self->ext.weapon.parent->zPriority - 2;
        self->anim = D_12A000_8017A604;
        self->drawFlags |= ENTITY_SCALEY | ENTITY_SCALEX;
        self->scaleY = 0;
        self->scaleX = 0;
        self->rotPivotY = 0x14;
        self->posY.i.hi -= 0x14;
        self->step++;
        break;
    case 1:
        self->scaleX += 4;
        if (self->scaleX >= 0x100) {
            self->scaleX = 0x100;
            self->anim = D_12A000_8017A620;
            self->pose = 0;
            self->poseTimer = 0;
            self->ext.weapon.equipId =
                self->ext.weapon.parent->ext.weapon.equipId;
            SetWeaponProperties(self, 0);
            self->step++;
        }
        self->scaleY = self->scaleX;
        break;
    case 2:
        if (self->poseTimer == 1) {
            if (self->pose == 6 || self->pose == 0xC || self->pose == 0x12) {
                unk = 0x3E;
                if (g_api.CreateEntFactoryFromEntity(
                        self, WFACTORY(unk, self->ext.weapon.unk7E), 0) !=
                    NULL) {
                    self->ext.weapon.unk7E++;
                }
            }
        }
        if (self->poseTimer < 0) {
            self->anim = D_12A000_8017A6BC;
            self->pose = 0;
            self->poseTimer = 0;
            self->step++;
        }
        break;
    case 3:
        if (self->scaleX == 0x40) {
            // TODO: FACTORY()
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(70, 0), 0);
        }
        if (self->pose != 0) {
            self->scaleX -= 4;
        }
        if (self->scaleX < 0) {
            DestroyEntity(self);
            return;
        }
        self->scaleY = self->scaleX;
        break;
    }
    g_api.UpdateAnim(D_12A000_8017A6DC, NULL);
    func_12A000_8017AC08();
}

void func_ptr_80170008(Entity* self) {
    s16 unk;
    s32 modX;

    unk = self->params & 0x7F00;
    unk >>= 8;
    switch (self->step) {
    case 0:
        if (self->ext.weapon.parent->entityId == 0) {
            DestroyEntity(self);
            return;
        }
        self->animSet = self->ext.weapon.parent->animSet;
        self->unk5A = self->ext.weapon.parent->unk5A;
        self->palette = self->ext.weapon.parent->palette;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        self->drawFlags = ENTITY_ROTATE;
        self->zPriority = self->ext.weapon.parent->zPriority - 2;
        self->posY.i.hi -= 0x10;
        if (self->facingLeft == 0) {
            modX = -8;
        } else {
            modX = 8;
        }
        self->posX.i.hi = modX + self->posX.i.hi;

        SetSpeedX(D_12A000_8017A740[unk]);
        self->velocityY = D_12A000_8017A74C[unk];
        self->anim = D_12A000_8017A6AC;
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        g_api.PlaySfx(SFX_ARROW_SHOT_D);
        self->step++;
        break;
    case 1:
        self->rotate -= ROT(8.4375);
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        self->velocityY += FIX(0.15625);
        if (self->hitFlags != 0) {
            self->animSet = 2;
            self->palette = PAL_FLAG(PAL_UNK_170);
            self->anim = D_12A000_8017A704;
            self->unk5A = 0;
            self->poseTimer = 0;
            self->pose = 0;
            self->drawFlags = ENTITY_DEFAULT;
            self->velocityY = -FIX(0.5);
            self->step++;
        }
        break;
    case 2:
        self->posY.val += self->velocityY;
        if (self->poseTimer < 0) {
            DestroyEntity(self);
            return;
        }
        break;
    }
    g_api.UpdateAnim(D_12A000_8017A6DC, NULL);
}

void func_ptr_8017000C(Entity* self) {
    if (self->step == 0) {
        self->animSet = self->ext.weapon.parent->animSet;
        self->unk5A = self->ext.weapon.parent->unk5A;
        self->palette = self->ext.weapon.parent->palette;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->zPriority = self->ext.weapon.parent->zPriority + 2;
        self->anim = D_12A000_8017A684;
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        self->posY.i.hi += 0x10;
        self->step++;
    } else if (self->poseTimer < 0) {
        DestroyEntity(self);
    }
}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 42; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #16. Used by weapons:
// Bwaka knife, Boomerang, Javelin, Fire boomerang, Iron ball
#include "weapon_private.h"
#include "gen/w_016_1.h"
#include "gen/w_016_2.h"
#define g_Animset w_016_1
#define g_Animset2 w_016_2
#include "sfx.h"

static u16 D_74000_8017A2B0[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x8821, 0x9484, 0x84C6, 0x814C, 0x9E36, 0x9EDB, 0x8C8D, 0xA174,
     0xAC85, 0xC0CC, 0xC96E, 0xD610, 0xDA93, 0xDF37, 0xEF59},
    {0x0000, 0xE040, 0xE080, 0xE0C0, 0xE100, 0xE140, 0xE180, 0xE1C0, 0xE200,
     0xE240, 0xE280, 0xE2C0, 0xE300, 0xE340, 0xE380, 0xE3C0},
    {0x0000, 0xE044, 0xE084, 0xE0C4, 0xE104, 0xE144, 0xE184, 0xE1C4, 0xE204,
     0xE244, 0xE284, 0xE2C4, 0xE304, 0xE344, 0xE384, 0xE3C4},
    {0x0000, 0xE048, 0xE088, 0xE0C8, 0xE108, 0xE148, 0xE188, 0xE1C8, 0xE208,
     0xE248, 0xE288, 0xE2C8, 0xE308, 0xE348, 0xE388, 0xE3C8},
    {0x0000, 0xE04C, 0xE08C, 0xE0CC, 0xE10C, 0xE14C, 0xE18C, 0xE1CC, 0xE20C,
     0xE24C, 0xE28C, 0xE2CC, 0xE30C, 0xE34C, 0xE38C, 0xE3CC},
    {0x0000, 0xE050, 0xE090, 0xE0D0, 0xE110, 0xE150, 0xE190, 0xE1D0, 0xE210,
     0xE250, 0xE290, 0xE2D0, 0xE310, 0xE350, 0xE390, 0xE3D0},
    {0x0000, 0xE054, 0xE094, 0xE0D4, 0xE114, 0xE154, 0xE194, 0xE1D4, 0xE214,
     0xE254, 0xE294, 0xE2D4, 0xE314, 0xE354, 0xE394, 0xE3D4},
    {0x0000, 0xE058, 0xE098, 0xE0D8, 0xE118, 0xE158, 0xE198, 0xE1D8, 0xE218,
     0xE258, 0xE298, 0xE2D8, 0xE318, 0xE358, 0xE398, 0xE3D8},
    {0x0000, 0xE05C, 0xE09C, 0xE0DC, 0xE11C, 0xE15C, 0xE19C, 0xE1DC, 0xE21C,
     0xE25C, 0xE29C, 0xE2DC, 0xE31C, 0xE35C, 0xE39C, 0xE3DC},
    {0x0000, 0x8821, 0xB5AD, 0xD6B5, 0x8148, 0x9E31, 0x801F, 0xA08C, 0xC192,
     0xA4A7, 0xB0C7, 0xBD28, 0xC98A, 0xD1CC, 0xDA4D, 0xE2D0},
    {0x0000, 0x8C25, 0x9C68, 0xA0CD, 0xAD30, 0xAD93, 0xADF6, 0xC699, 0xE800,
     0x8000, 0xA507, 0xB149, 0xBDAC, 0xCA0F, 0xD672, 0xE2D5},
    {0x0000, 0x9444, 0xC255, 0xA94B, 0xA5AD, 0x9189, 0xA316, 0xA087, 0xB509,
     0xBDAC, 0x9CE7, 0xB18C, 0xC631, 0xD6B5, 0xEB5A, 0xFFFF},
    {0x0000, 0x0421, 0x0C60, 0x08A7, 0x090B, 0x1DF4, 0x4AF9, 0x5100, 0x69E6,
     0x2316, 0x1884, 0x2D27, 0x3DAC, 0x5251, 0x5EB4, 0x6F38},
    {0x0000, 0x8000, 0x8820, 0x9041, 0x9C81, 0xA4A2, 0xB0E2, 0xB903, 0xC544,
     0xC986, 0xCDC9, 0xD60C, 0xDA4F, 0xE292, 0xE6D5, 0xEF38},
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

static AnimationFrame D_74000_8017A5B0[] = {
    POSE(1, 1, 0), POSE(1, 2, 0), POSE(1, 3, 0), POSE(1, 4, 0), POSE(1, 5, 0),
    POSE(1, 4, 0), POSE(1, 3, 0), POSE(1, 4, 0), POSE(1, 3, 0), POSE(1, 4, 0),
    POSE(1, 5, 0), POSE(1, 6, 0), POSE(1, 7, 0), POSE(1, 8, 0), POSE_END,
};

static u16* g_WeaponCluts[] = {
    D_74000_8017A2B0,
    D_74000_8017A2B0,
};

#include "shared.h"

// Weapon 16

void EntityWeaponAttack(Entity* self) {
    FakePrim* fakePrim;
    s16 angle;
    u16 temp_a0;
    s32 sine;
    s32 cosine;

    switch (self->step) { /* irregular */
    case 0:
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->unk5A = 100;
        self->palette = 0x11A;
        if (g_HandId != 0) {
            self->palette = 0x132;
            self->unk5A = 102;
            self->animSet = self->animSet + 2;
        }
        self->animCurFrame = 14;
        self->facingLeft = PLAYER.facingLeft;
        self->zPriority = PLAYER.zPriority - 2;
        self->drawFlags = ENTITY_ROTATE;
        self->primIndex = g_api.AllocPrimitives(PRIM_TILE, 1);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_HAS_PRIMS;
        fakePrim = (FakePrim*)&g_PrimBuf[self->primIndex];
        fakePrim->drawMode = DRAW_HIDE;
        fakePrim->priority = 0;
        fakePrim->posY.val = self->posY.val;
        fakePrim->posX.val = self->posX.val;
        fakePrim->x0 = self->posX.i.hi;
        fakePrim->y0 = self->posY.i.hi;
        fakePrim->velocityX.val = FIX(3.5);
        if (self->facingLeft) {
            fakePrim->velocityX.val = FIX(-3.5);
        }
        self->ext.weapon.angSpd = -0x100;
        self->ext.weapon.angle = 0x800;
        if (self->facingLeft != 0) {
            self->ext.weapon.angSpd = -self->ext.weapon.angSpd;
            self->ext.weapon.angle += 0x800;
        }
        self->posY.i.hi = PLAYER.posY.i.hi + PLAYER.hitboxOffY - 8;
        if (PLAYER.step != Player_Crouch) {
            self->posY.i.hi -= 6;
        }
        if (self->facingLeft) {
            self->posX.i.hi = PLAYER.posX.i.hi - PLAYER.hitboxOffX;
        } else {
            self->posX.i.hi = PLAYER.posX.i.hi + PLAYER.hitboxOffX;
        }
        SetWeaponProperties(self, 0);
        DestroyEntityWeapon(1);
        self->hitboxHeight = self->hitboxWidth = 4;
        g_api.PlaySfx(SFX_THROW_WEAPON_SWISHES);
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        self->step++;
        break;
    case 1:
        if (self->ext.weapon.unk7E < 448) {
            self->ext.weapon.unk7E += 8;
        }
        fakePrim = (FakePrim*)&g_PrimBuf[self->primIndex];
        self->rotate += abs(self->ext.weapon.angSpd);
        self->ext.weapon.angle += self->ext.weapon.angSpd;
        fakePrim->posX.i.hi = fakePrim->x0;
        fakePrim->posY.i.hi = fakePrim->y0;
        fakePrim->posX.val += fakePrim->velocityX.val;
        fakePrim->x0 = fakePrim->posX.i.hi;
        fakePrim->y0 = fakePrim->posY.i.hi;
        break;
    }
    fakePrim = (FakePrim*)&g_PrimBuf[self->primIndex];
    angle = self->ext.weapon.angle;
    cosine = rcos(angle) * self->ext.weapon.unk7E;
    sine = -rsin(angle) * self->ext.weapon.unk7E;
    self->posX.val = cosine + fakePrim->posX.val;
    self->posY.val = sine + fakePrim->posY.val;
    // Spawn a shadow image every-other frame
    if (self->ext.weapon.lifetime & 1) {
        // Create a factory, with a 1 shifted 0xC, or a 2 shifted 0xC (which is
        // a 1 shifted 0xD)
        //  Therefore this is 0x1000 or 0x2000. Will trigger if-statements so
        //  factory gets unkA8 = 0xE0 or 0xF0, putting it into the range of
        //  weapon functions. Then we use blueprint 0x3A, or 58, so child is E1
        //  or F1. This will make the entity in func_ptr_80170004.
        g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x3A, 0), 0);
    }
    self->ext.weapon.lifetime++;
}

// Shadow image of the thrown item, fades over time
s32 func_ptr_80170004(Entity* self) {

    if (self->step == 0) {
        self->animSet = self->ext.weapon.parent->animSet;
        self->animCurFrame = self->ext.weapon.parent->animCurFrame;
        self->facingLeft = self->ext.weapon.parent->facingLeft;
        self->zPriority = PLAYER.zPriority - 4;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        self->palette = self->ext.weapon.parent->palette;
        self->unk5A = self->ext.weapon.parent->unk5A;
        self->ext.weapon.lifetime = 0x16;
        self->drawFlags = ENTITY_ROTATE | ENTITY_OPACITY;
        self->blendMode = BLEND_TRANSP;
        self->rotate = self->ext.weapon.parent->rotate;
        self->opacity = 0x80;
        self->step++;
    }
    if (--self->ext.weapon.lifetime == 0) {
        DestroyEntity(self);
        return;
    }
    if (self->opacity >= 48) {
        self->opacity -= 8;
    }
}

void func_ptr_80170008(Entity* self) {
    s32 angle;
    s8 flag;

    flag = (self->params & 0x7F00) != 0;

    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->unk5A = 0x64;
        self->palette = 0x11A;
        if (g_HandId != 0) {
            self->palette = 0x132;
            self->unk5A = 0x66;
            self->animSet += 2;
        }
        self->animCurFrame = 0xF;
        self->facingLeft = PLAYER.facingLeft;
        self->zPriority = PLAYER.zPriority - 2;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_KEEP_ALIVE_OFFCAMERA;
        self->drawFlags = DRAW_COLORS;

        self->posY.i.hi = PLAYER.posY.i.hi + PLAYER.hitboxOffY;
        if (PLAYER.step != Player_Crouch) {
            self->posY.i.hi -= 8;
        }
        if (self->facingLeft) {
            self->posX.i.hi = PLAYER.posX.i.hi - PLAYER.hitboxOffX - 20;
        } else {
            self->posX.i.hi = PLAYER.posX.i.hi + PLAYER.hitboxOffX + 20;
        }
        self->ext.weapon_016.unk7C = -0x20;
        self->ext.weapon_016.unk80 = 0x48;
        self->ext.weapon_016.unk7E = 0xA;
        self->ext.weapon_016.unk84 = 0;
        self->rotate = ROT(90);
        SetWeaponProperties(self, 0);
        DestroyEntityWeapon(true);
        self->hitboxHeight = 0xC;
        self->hitboxWidth = 0xC;
        g_api.PlaySfx(SFX_THROW_WEAPON_SWISHES);
        if (flag != 0) {
            g_api.PlaySfx(SFX_FM_EXPLODE_B);
        }
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        self->step++;
        break;
    case 1:
        self->ext.weapon_016.unk7C += self->ext.weapon_016.unk7E;
        self->rotate -= ROT(22.5);
        angle = self->ext.weapon_016.unk7C;
        self->velocityX = rcos(angle) * self->ext.weapon_016.unk80;
        self->velocityY = -rsin(angle) * self->ext.weapon_016.unk80;
        if (self->facingLeft) {
            self->posX.val = self->posX.val - self->velocityX;
        } else {
            self->posX.val = self->posX.val + self->velocityX;
        }
        self->posY.val += self->velocityY;
        if (self->ext.weapon_016.unk84 < 0x23) {
            self->ext.weapon_016.unk7E += 2;
        }
        if (self->ext.weapon_016.unk84 > 0x23) {
            self->ext.weapon_016.unk80 += 3;
            if (self->ext.weapon_016.unk7E > 6) {
                self->ext.weapon_016.unk7E -= 6;
            }
            if (self->ext.weapon_016.unk84 == 0x40) {
                self->flags &= ~FLAG_KEEP_ALIVE_OFFCAMERA;
            }
        }
        if (self->ext.weapon_016.unk84 <= 0x7000) {
            self->ext.weapon_016.unk84 += 1;
        }
        if ((u16)self->ext.weapon_016.unk84 & 1) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x3A, 0), 0);
        }
        if (flag != 0) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x6E, 0), 0);
        }
        break;
    }
}

void func_ptr_8017000C(Entity* self) {
    s16 temp_a0;

    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->unk5A = 0x64;
        self->palette = 0x11B;
        if (g_HandId != 0) {
            self->palette = 0x133;
            self->unk5A = 0x66;
            self->animSet += 2;
        }
        self->animCurFrame = 0x10;
        self->facingLeft = PLAYER.facingLeft;
        self->zPriority = PLAYER.zPriority - 2;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        self->drawFlags = DRAW_COLORS;
        temp_a0 = PLAYER.posY.i.hi + PLAYER.hitboxOffY;
        self->posY.i.hi = temp_a0 - 6;
        if (PLAYER.step != 2) {
            self->posY.i.hi = temp_a0 - 14;
        }
        if (self->facingLeft) {
            self->posX.i.hi = PLAYER.posX.i.hi - PLAYER.hitboxOffX - 10;
        } else {
            self->posX.i.hi = PLAYER.posX.i.hi + PLAYER.hitboxOffX + 10;
        }
        SetSpeedX(FIX(6));
        self->velocityY = FIX(-1.125);
        SetWeaponProperties(self, 0);
        DestroyEntityWeapon(true);
        self->hitboxHeight = 12;
        self->hitboxWidth = 12;
        g_api.PlaySfx(SFX_WEAPON_SWISH_B);
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        self->step++;
        break;
    case 1:
        if (self->velocityY < FIX(7)) {
            self->velocityY += FIX(3) / 64;
        }
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        break;
    }
    self->rotate = ratan2(self->velocityY, abs(self->velocityX));
}

static s32 D_74000_8017BD74;

s32 func_ptr_80170010(Entity* self) {
    Entity* factory;

    if (self->step == 0) {
        self->animSet = 2;
        self->anim = D_74000_8017A5B0;
        self->zPriority = PLAYER.zPriority - 4;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_UNK_100000;
        self->velocityY = FIX(-1.0);

        if (!(D_74000_8017BD74 & 1)) {
            factory = g_api.CreateEntFactoryFromEntity(self, FACTORY(4, 11), 0);
            if (factory) {
                if (g_HandId == 0) {
                    factory->entityId = 0xEF;
                } else {
                    factory->entityId = 0xFF;
                }
            }
        }
        self->posY.i.hi += -6 + (rand() % 12);
        self->posX.i.hi += -3 + (rand() & 7);
        D_74000_8017BD74 += 1;
        if (!(rand() & 1)) {
            self->blendMode |= BLEND_TRANSP | BLEND_QUARTER;
        }
        self->step += 1;
    }
    self->posY.val += self->velocityY;
    if (self->poseTimer < 0) {
        DestroyEntity(self);
    }
}

// Tracing function calls in emulator indicates that this function manages
// the physics for the Iron Ball item.
s32 func_ptr_80170014(Entity* self) {
    Collider collider;
    s16 collX;
    s16 collY;
    u16 tempEffects;
    s16 xShift;
    s16 yShift;

    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->unk5A = 100;
        self->palette = 0x11D;
        if (g_HandId != 0) {
            self->palette = 0x135;
            self->unk5A += 2;
            self->animSet += 2;
        }
        self->animCurFrame = 17;
        self->facingLeft = PLAYER.facingLeft;
        self->zPriority = PLAYER.zPriority - 2;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        self->velocityY = FIX(-2.25) - (rand() & 0x7FFF); // -2.5 +- 0.25
        SetSpeedX((rand() & 0x7FFF) + FIX(1.25));         // 1.5 +- 0.25
        self->posY.i.hi = PLAYER.posY.i.hi + PLAYER.hitboxOffY;
        SetWeaponProperties(self, 0);
        DestroyEntityWeapon(true);
        self->hitboxHeight = self->hitboxWidth = 8;
        g_api.PlaySfx(SFX_VO_ALU_ATTACK_A);
        self->ext.weapon.unk7E = 0x40;
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        self->step++;
        return;
    case 1:
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        if (self->velocityY < FIX(7)) {
            self->velocityY += FIX(0.125);
        }
        if (self->velocityX < 0) {
            xShift = -5;
        } else {
            xShift = 5;
        }
        collX = xShift + self->posX.i.hi;
        collY = self->posY.i.hi;
        g_api.CheckCollision(collX, collY, &collider, 0);
        if (collider.effects & EFFECT_SIDE) {
            g_api.PlaySfx(SFX_EXPLODE_B);
            g_api.ShakeCamera(SHAKE_Y_MEDIUM);
            if (xShift < 0) {
                self->posX.i.hi += collider.unkC;
            } else {
                self->posX.i.hi += collider.unk4;
            }
            self->velocityX /= -2;
            self->facingLeft = (self->facingLeft + 1) & 1;
        }
        collX = self->posX.i.hi;
        collY = self->posY.i.hi - 6;
        g_api.CheckCollision(collX, collY, &collider, 0);
        if (collider.effects & EFFECT_SOLID) {
            g_api.PlaySfx(SFX_EXPLODE_B);
            g_api.ShakeCamera(SHAKE_Y_MEDIUM);
            self->posY.i.hi += collider.unk20 + 1;
            self->velocityX /= 2;
            self->velocityY = FIX(1);
        }
        collX = self->posX.i.hi;
        collY = self->posY.i.hi + 7;
        g_api.CheckCollision(collX, collY, &collider, 0);
        if (collider.effects & EFFECT_SOLID) {
            g_api.PlaySfx(SFX_EXPLODE_B);
            g_api.ShakeCamera(SHAKE_Y_MEDIUM);
            self->posY.i.hi += collider.unk18;
            if (self->ext.weapon.lifetime != 0) {
                self->step++;
            }
            self->velocityY = FIX(-1.125);
            self->velocityX /= 2;
            self->ext.weapon.lifetime++;
            // Create factory with blueprint 31. Blueprint 31 has child entity
            // 2, which is func_8011B5A4.
            g_api.CreateEntFactoryFromEntity(self, FACTORY(31, 9), 0);
        }
        return;
    case 2:
        if (self->velocityX == 0) {
            if (--self->ext.weapon.unk7E == 0) {
                self->step = 3;
                self->ext.weapon.unk7E = 0x20;
                self->drawFlags = ENTITY_BLINK;
            }
        }
        collX = self->posX.i.hi;
        collY = self->posY.i.hi + 11;
        g_api.CheckCollision(collX, collY, &collider, 0);
        tempEffects = collider.effects;
        if (tempEffects & 1) {
            yShift = collider.unk18 + 4;
            collY = collY + yShift - 5;
            g_api.CheckCollision(collX, collY, &collider, 0);
            if (!(collider.effects & EFFECT_SOLID)) {
                self->posY.i.hi = yShift + self->posY.i.hi;
            } else if (!(collider.effects & EFFECT_UNK_8000)) {
                self->step = 1;
                self->velocityY = 0;
                self->hitboxWidth = 8;
                return;
            } else {
                self->posY.i.hi += 3 + (yShift + collider.unk18);
                tempEffects = collider.effects;
            }
            tempEffects &= 0xF000; // mask off just a couple effects
            if (tempEffects == EFFECT_UNK_8000 + EFFECT_UNK_4000) {
                self->facingLeft = 0;
                self->velocityX += 0x400;
            }
            if (tempEffects ==
                EFFECT_UNK_8000 + EFFECT_UNK_4000 + EFFECT_UNK_1000) {
                self->facingLeft = 0;
                self->velocityX += 0x300;
            }
            if (tempEffects ==
                EFFECT_UNK_8000 + EFFECT_UNK_4000 + EFFECT_UNK_2000) {
                self->facingLeft = 0;
                self->velocityX += 0x200;
            }
            if (tempEffects == EFFECT_UNK_8000) {
                self->facingLeft = 1;
                self->velocityX -= 0x400;
            }
            if (tempEffects == EFFECT_UNK_8000 + EFFECT_UNK_1000) {
                self->facingLeft = 1;
                self->velocityX -= 0x300;
            }
            if (tempEffects == EFFECT_UNK_8000 + EFFECT_UNK_2000) {
                self->facingLeft = 1;
                self->velocityX -= 0x200;
            }
            if (self->velocityX > FIX(1)) {
                self->velocityX = FIX(1);
            }
            if (self->velocityX < FIX(-1)) {
                self->velocityX = FIX(-1);
            }

            if (!(tempEffects & EFFECT_UNK_8000)) {
                if (self->velocityX < 0) {
                    xShift = -5;
                } else {
                    xShift = 5;
                }
                collX = xShift + self->posX.i.hi;
                collY = self->posY.i.hi;
                g_api.CheckCollision(collX, collY, &collider, 0);
                if (collider.effects & EFFECT_SIDE) {
                    if (self->velocityX != 0) {
                        g_api.PlaySfx(SFX_EXPLODE_B);
                        g_api.ShakeCamera(SHAKE_Y_SMALL);
                    }
                    if (xShift < 0) {
                        self->posX.i.hi += collider.unkC;
                    } else {
                        self->posX.i.hi += collider.unk4;
                    }
                }
                DecelerateX(FIX(1.0 / 128));
            }
        } else {
            self->step = 1;
            self->velocityY = 0;
            self->hitboxWidth = 4;
        }
        self->posX.val += self->velocityX;
        if (abs(self->velocityX) >= FIX(0.5)) {
            self->hitboxWidth = 8;
            return;
        }
        self->hitboxWidth = 0;
        return;
    case 3:
        if (--self->ext.weapon.unk7E == 0) {
            DestroyEntity(self);
        }
        break;
    case 4:
        break;
    }
}

int GetWeaponId(void) { return 16; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

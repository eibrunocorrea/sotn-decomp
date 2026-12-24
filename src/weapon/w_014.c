// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #14. Used by weapons:
// Runesword
#include "weapon_private.h"
#include "gen/w_014_1.h"
#include "gen/w_014_2.h"
#define g_Animset w_014_1
#define g_Animset2 w_014_2

static u16 D_66000_8017A2B0[N_ARRAY_PAL][COLORS_PER_PAL] = {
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

static u16* g_WeaponCluts[] = {
    D_66000_8017A2B0,
    D_66000_8017A2B0,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    Primitive* prim;
    s16 angle;
    s16 unk9C;
    s16 start;
    s16 end;
    s16 xPreviousA;
    s16 xPreviousB;
    s16 yPreviousA;
    s16 yPreviousB;
    s16 xDiff, yDiff;
    s16 xVar, yVar;
    s16 offsetY;
    s16 step;
    s32 range;
    s32 i;

    switch (self->step) {
    case 0:
        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, 0x30);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        SetSpriteBank1(g_Animset);
        self->animSet = ANIMSET_OVL(0x10);
        self->unk5A = 0x64;
        self->palette = 0x11C;
        if (g_HandId != 0) {
            self->palette = 0x134;
            self->unk5A = 0x66;
            self->animSet += 2;
        }
        self->animCurFrame = 8;
        self->facingLeft = PLAYER.facingLeft;
        self->zPriority = PLAYER.zPriority - 2;
        self->flags = FLAG_POS_CAMERA_LOCKED | FLAG_KEEP_ALIVE_OFFCAMERA |
                      FLAG_HAS_PRIMS | FLAG_UNK_20000;
        SetSpeedX(FIX(6));
        self->velocityY = FIX(1);
        offsetY = PLAYER.posY.i.hi + PLAYER.hitboxOffY;
        self->posY.i.hi = offsetY - 8;
        if (PLAYER.step != Player_Crouch) {
            self->posY.i.hi = offsetY - 16;
        }
        if (self->facingLeft != 0) {
            self->posX.i.hi = PLAYER.posX.i.hi - PLAYER.hitboxOffX;
        } else {
            self->posX.i.hi = PLAYER.posX.i.hi + PLAYER.hitboxOffX;
        }
        self->velocityX += PLAYER.velocityX;
        self->ext.weapon.lifetime = 0x16;
        SetWeaponProperties(self, 0);
        DestroyEntityWeapon(true);
        self->hitboxHeight = 4;
        self->hitboxWidth = 4;
        self->rotate = ROT(-157.5);
        self->drawFlags |= ENTITY_ROTATE;

        prim = &g_PrimBuf[self->primIndex];
        for (i = 0; prim != NULL; i++) {
            prim->r0 = 0;
            prim->g0 = 0x10;
            if (i == 0) {
                angle = self->rotate;
                prim->x0 = self->posX.i.hi + (((rcos(angle) >> 4) * 47) >> 8);
                if (self->facingLeft) {
                    prim->x0 =
                        self->posX.i.hi - (((rcos(angle) >> 4) * 47) >> 8);
                }
                prim->y0 = self->posY.i.hi + (((rsin(angle) >> 4) * 47) >> 8);

                prim->x2 = self->posX.i.hi + (rcos(angle) >> 9);
                if (self->facingLeft) {
                    prim->x2 = self->posX.i.hi - (rcos(angle) >> 9);
                }
                prim->y2 = self->posY.i.hi + (rsin(angle) >> 9);
            }
            prim->clut = 0x11D;
            prim->tpage = 0x19;
            prim->v0 = prim->v1 = 0x60;
            prim->v2 = prim->v3 = 0x7F;

            if (self->params & 0x8000) {
                prim->v0 = prim->v1 = 0xE0;
                prim->v2 = prim->v3 = 0xFF;
                prim->clut = 0x135;
            }
            prim->priority = self->zPriority - 2;
            prim->drawMode = DRAW_UNK_100 | DRAW_UNK_40 | DRAW_TPAGE2 |
                             DRAW_TPAGE | DRAW_HIDE | DRAW_UNK02 | DRAW_TRANSP;
            prim = prim->next;
        }

        g_api.PlaySfxVolPan(SFX_RUNESWORD_ATTACK, 0x50, 0);
        g_api.PlaySfx(SFX_BONE_SWORD_SWISH_A);
        g_Player.timers[ALU_T_USE_SUBWPN] = 4;
        g_api.CreateEntFactoryFromEntity(
            self, ((g_HandId + 1) << 0xC) | 0x72, 0);
        self->step++;
        break;
    case 1:
        self->rotate += ROT(9.84375);
        if (self->rotate > 0) {
            self->rotate = 0;
        }
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        if (--self->ext.weapon.lifetime < 7) {
            DecelerateX(FIX(14));
        }
        if (self->ext.weapon.lifetime == 0) {
            self->ext.weapon.lifetime = 8;
            SetSpeedX(-FIX(3));
            self->step++;
        }
        break;
    case 2:
        self->drawFlags &= ~ENTITY_ROTATE;
        self->posX.val += self->velocityX;
        if (--self->ext.weapon.lifetime == 0) {
            self->step++;
        }
        break;
    case 3:
        xDiff = abs((PLAYER.posX.i.hi + PLAYER.hitboxOffX) - self->posX.i.hi);
        if (xDiff < (PLAYER.hitboxWidth + 16) / 2) {
            yDiff =
                abs((PLAYER.posY.i.hi + PLAYER.hitboxOffY) - self->posY.i.hi);
            if (yDiff < (PLAYER.hitboxHeight + 4) / 2) {
                DestroyEntity(self);
                return;
            }
        }
        xVar = (PLAYER.posX.i.hi + PLAYER.hitboxOffX) - self->posX.i.hi;
        yVar = (PLAYER.posY.i.hi + PLAYER.hitboxOffY) - self->posY.i.hi;
        angle = ratan2(-yVar, xVar) & 0xFFF;
        self->posX.val += (rcos(angle) << 5) * 5;
        self->posY.val -= (rsin(angle) << 5) * 5;
        if (self->facingLeft) {
            self->rotate = angle;
        } else {
            self->rotate = 0x800 - angle;
        }
        self->drawFlags |= ENTITY_ROTATE;
        break;
    }

    prim = &g_PrimBuf[self->primIndex];
    for (i = 0; prim != NULL; i++) {
        if (i != 0) {
            prim->x0 = xPreviousA;
            prim->y0 = yPreviousA;
            prim->x2 = xPreviousB;
            prim->y2 = yPreviousB;
        }
        if (prim->r0 == 0 && i == self->ext.weapon_014.unk9C - 1) {
            angle = self->rotate;
            prim->x1 = self->posX.i.hi + (((rcos(angle) >> 4) * 47) >> 8);
            if (self->facingLeft) {
                prim->x1 = self->posX.i.hi - (((rcos(angle) >> 4) * 47) >> 8);
            }
            prim->y1 = self->posY.i.hi + (((rsin(angle) >> 4) * 47) >> 8);

            prim->x3 = self->posX.i.hi + (rcos(angle) >> 9);
            if (self->facingLeft) {
                prim->x3 = self->posX.i.hi - (rcos(angle) >> 9);
            }
            prim->y3 = self->posY.i.hi + (rsin(angle) >> 9);
            prim->drawMode &= ~DRAW_HIDE;
            prim->r0++;
        }
        xPreviousA = prim->x1;
        yPreviousA = prim->y1;
        xPreviousB = prim->x3;
        yPreviousB = prim->y3;
        if (self->ext.weapon_014.unk9C - 1 >= 0x11 &&
            i < self->ext.weapon_014.unk9C - 0x11) {
            prim->drawMode |= DRAW_HIDE;
        }
        prim = prim->next;
    }

    unk9C = self->ext.weapon_014.unk9C;
    if (self->ext.weapon_014.unk9C != 0) {
        end = (unk9C > 47) ? 47 : unk9C - 1;
        start = unk9C - 16;
        if (start < 0) {
            start = 0;
        }
        if (start > 47) {
            start = 47;
        }
        range = (end - start) + 1;
        if (range == 0) {
            range = 1;
        }

        step = 128 / range;
        prim = &g_PrimBuf[self->primIndex];
        for (i = 0; prim != NULL; i++) {
            if (i >= start && i <= end) {
                prim->u0 = prim->u2 = (i - start) * step;
                prim->u1 = prim->u3 = (i - start + 1) * step;
            }
            prim = prim->next;
        }
    }
    self->ext.weapon_014.unk9C++;
}

s32 func_ptr_80170004(Entity* self) {
    s16 angle;
    u16 baseX, baseY;
    s16 paramsLo;

    if (self->ext.weapon.parent->entityId == 0) {
        DestroyEntity(self);
        return;
    }
    paramsLo = self->params & 0xFF;
    angle = 0;
    if (self->step == 0) {
        self->facingLeft = self->ext.weapon.parent->facingLeft;
        self->flags =
            FLAG_POS_CAMERA_LOCKED | FLAG_KEEP_ALIVE_OFFCAMERA | FLAG_UNK_20000;
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        self->enemyId = self->ext.weapon.parent->enemyId;
        self->hitboxWidth = 4;
        self->hitboxHeight = 4;
        self->step++;
    }

    if (self->ext.weapon.parent->drawFlags & ENTITY_ROTATE) {
        angle = self->ext.weapon.parent->rotate;
    }
    if (self->facingLeft) {
        angle = 0x800 - angle;
    }
    switch (paramsLo) {
    case 0:
        baseX = ((rcos(angle) >> 4) * 5) >> 7;
        baseY = ((rsin(angle) >> 4) * 5) >> 7;
        break;
    case 1:
        baseX = ((rcos(angle) >> 4) * 5) >> 6;
        baseY = ((rsin(angle) >> 4) * 5) >> 6;
        break;
    case 2:
        baseX = ((rcos(angle) >> 4) * 0xF) >> 7;
        baseY = ((rsin(angle) >> 4) * 0xF) >> 7;
        break;
    case 3:
        baseX = ((rcos(angle) >> 4) * 5) >> 5;
        baseY = ((rsin(angle) >> 4) * 5) >> 5;
        break;
    }
    self->posX.i.hi = baseX + self->ext.weapon.parent->posX.i.hi;
    self->posY.i.hi = baseY + self->ext.weapon.parent->posY.i.hi;
}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 14; }

void EntityWeaponShieldSpell(Entity* self) {}

void func_ptr_80170024(Entity* self) {}

void func_ptr_80170028(Entity* self) {}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo7.h"

extern EInit g_EInitCerberos;
extern EInit D_us_8018046C;
extern EInit D_us_80180478;
extern s32 D_us_80180848;

// clang-format off
static s16 D_us_801806D8[] = {0, 32, 0, 4, 8, -4, -16, 0};
static u16 D_us_801806E8[] = {0x2E4, 0x2EA, 0x2E9};
static Point16 D_us_801806F0[] = {{-24, 1}, {-23, -20}, {-13, -8}};
static u8 D_us_801806FC[] = {18, 3, 16, 2, 22, 1, 16, 2, 0, 0};
static u8 D_us_80180708[] = {18, 3, 6, 4, 4, 5, 6, 6, 18, 7, 6, 6, 4, 5, 6, 4, 0, 0};
static u8 D_us_8018071C[] = {2, 7, 2, 6, 2, 5, 2, 4, 2, 3, 2, 2, 0xFF, 0};
static u8 D_us_8018072C[] = {3, 3, 4, 8, 4, 9, 3, 10, 5, 11, 1, 12, 1, 13, 0, 0};
static u8 D_us_8018073C[] = {16, 3, 2, 10, 24, 11, 2, 12, 3, 13, 0xFF, 0};
static u8 D_us_80180748[] = {8, 17, 5, 18, 2, 19, 2, 20, 32, 21, 0xFF, 0};
static u8 D_us_80180754[] = {8, 3, 6, 22, 6, 23, 26, 17, 0xFF, 0};
static u8 D_us_80180760[] = {8, 17, 6, 23, 6, 22, 8, 3, 0xFF, 0};
static u8 D_us_8018076C[] = {8, 3, 6, 22, 6, 23, 64, 24, 0xFF, 0};
static u8 D_us_80180778[] = {4, 3, 4, 22, 4, 23, 26, 24, 3, 23, 1, 22, 0xFF, 0};
static u8 D_us_80180788[] = {1, 22, 2, 23, 16, 24, 6, 23, 6, 22, 8, 3, 0xFF, 0};
static u8 D_us_80180798[] = {3, 25, 5, 26, 7, 27, 8, 28, 0, 0};
static u8 D_us_801807A4[] = {3, 29, 5, 30, 7, 31, 8, 32, 0, 0};
static u8 D_us_801807B0[] = {3, 33, 5, 34, 7, 35, 8, 36, 0, 0};
static u8* D_us_801807BC[] = {D_us_80180798, D_us_801807A4, D_us_801807B0};
static u8 D_us_801807C8[] = {2, 1, 2, 2, 2, 3, 2, 4, 2, 5, 2, 6, 2, 7, 2, 8, 2, 9, 1, 10, 1, 11, 1, 12, 1, 13, 0xFF, 0};
static s8 D_us_801807E4[][4] = {
    {0, 0, 0, 0},
    {5, 8, 28, 22},
    {4, 8, 18, 24},
    {5, 11, 27, 20},
    {5, 16, 28, 16},
    {-4, 1, 12, 3},
    {-4, 0, 12, 3},
    {-4, 0, 12, 4},
    {-5, 0, 12, 4},
    {-5, 1, 12, 4},
    {-4, 1, 12, 4},
    {-5, 0, 11, 2},
    {-4, -1, 12, 3},
    {-5, 0, 12, 3},
};
// hitbox index for each animCurFrame
static u8 D_us_8018081C[] = {
    0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2,
    1, 3, 4, 5, 6, 7, 8, 6, 6, 9, 10,
    11, 12, 7, 13, 0, 0, 0, 0, 0, 0, 0,
};
// clang-format on

// Donor: src/boss/rbo0/e_boss.c func_us_80194338 (matched).
bool func_us_80194338_from_rbo0(s16* offsets) {
    s32 posY;

    offsets++;
    posY = g_CurrentEntity->posY.i.hi + *offsets + g_Tilemap.scrollY.i.hi;
    posY = 0xD0 - posY;
    if (posY <= 0) {
        g_CurrentEntity->posY.i.hi += posY;
        g_CurrentEntity->velocityX = 0;
        g_CurrentEntity->velocityY = 0;
        return true;
    }
    return false;
}

void func_us_80194D3C(Entity* self) {
    Entity* entity;
    s8* hitbox;
    s32 posX;
    s32 side;
    s32 i;

    if ((self->flags & FLAG_DEAD) && self->step != 8) {
        SetStep(8);
    }

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitCerberos);
        self->hitboxState = 0;
        SetStep(2);
        // fallthrough
    case 2:
        AnimateEntity(D_us_801806FC, self);
        if (D_us_80180848 & 2) {
            self->hitboxState = 3;
            SetStep(3);
        }
        break;

    case 3:
        if (!self->step_s) {
            self->ext.cerberos.timer = 0x40;
            self->step_s++;
        }
        if (!AnimateEntity(D_us_80180708, self)) {
            PlaySfxPositional(SFX_WARG_GROWL);
        }
        if (GetDistanceToPlayerX() < 0x68) {
            self->ext.cerberos.retreat = 1;
        }
        if (GetDistanceToPlayerX() > 0x80) {
            self->ext.cerberos.retreat = 0;
        }
        if (GetDistanceToPlayerX() > 0x30) {
            self->facingLeft = (GetSideToPlayer() & 1) ^ 1;
        }
        MoveEntity();
        if (self->facingLeft == self->ext.cerberos.retreat) {
            self->velocityX = FIX(-0.5);
        } else {
            self->velocityX = FIX(0.5);
        }
        if (!--self->ext.cerberos.timer) {
            posX = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
            SetStep(0xA);
            entity = &PLAYER;
            if (self->facingLeft) {
                posX = 0x200 - posX;
            }
            side = (GetSideToPlayer() & 1) ^ 1;
            if (posX < 0xD0 && self->facingLeft == side) {
                SetStep(9);
            }
            if (abs(posX) > 0x50 && self->facingLeft != side) {
                SetStep(9);
            }
            if (posX > 0x140 && self->facingLeft == side) {
                SetStep(6);
            }
            if (posX > 0x180 && self->facingLeft == side) {
                SetStep(4);
            }
            if ((g_Player.status & PLAYER_STATUS_BAT_FORM) ||
                (entity->posY.i.hi < 0xA0 &&
                 (g_Player.vram_flag & TOUCHING_GROUND))) {
                SetStep(5);
            }
        }
        break;

    case 11:
        switch (self->step_s) {
        case 0:
            if (!AnimateEntity(D_us_8018071C, self)) {
                if (self->facingLeft) {
                    self->velocityX = FIX(-6);
                } else {
                    self->velocityX = FIX(6);
                }
                self->ext.cerberos.timer = 0x40;
                self->step_s++;
            }
            break;

        case 1:
            MoveEntity();
            self->velocityX -= self->velocityX >> 6;
            if (!--self->ext.cerberos.timer) {
                SetStep(3);
            }
            break;
        }
        break;

    case 5:
        switch (self->step_s) {
        case 0:
            if (!AnimateEntity(D_us_80180754, self)) {
                SetSubStep(1);
            }
            break;

        case 1:
            if (!AnimateEntity(D_us_80180748, self)) {
                PlaySfxPositional(SFX_WARG_ATTACK);
                PlaySfxPositional(SFX_SHAFT_FIRE_ATTACK);
                self->ext.cerberos.timer = 0x80;
                SetSubStep(2);
            }
            break;

        case 2:
            if (!(self->ext.cerberos.timer & 3)) {
                for (i = 0; i < 3; i++) {
                    entity = AllocEntity(&g_Entities[128], &g_Entities[224]);
                    if (entity != NULL) {
                        CreateEntityFromEntity(E_UNK_1E, self, entity);
                        if (self->facingLeft) {
                            entity->posX.i.hi -= D_us_801806F0[i].x;
                        } else {
                            entity->posX.i.hi += D_us_801806F0[i].x;
                        }
                        entity->posY.i.hi += D_us_801806F0[i].y;
                        entity->params = i;
                        entity->zPriority = self->zPriority + 1;
                        entity->facingLeft = self->facingLeft;
                    }
                }
            }
            if (!--self->ext.cerberos.timer) {
                self->step_s++;
            }
            break;

        case 3:
            if (AnimateEntity(D_us_80180760, self)) {
                SetStep(3);
            }
            break;
        }
        break;

    case 10:
        if (!AnimateEntity(D_us_8018073C, self)) {
            SetStep(3);
        }
        if (self->pose == 3 && !self->poseTimer) {
            PlaySfxPositional(SFX_B07_STOMP);
            PlaySfxPositional(SFX_WARG_ATTACK);
            entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_UNK_1D, self, entity);
                entity->facingLeft = self->facingLeft;
                if (self->facingLeft) {
                    entity->posX.i.hi += 0x18;
                } else {
                    entity->posX.i.hi -= 0x18;
                }
                entity->params = self->ext.cerberos.flameCount;
                entity->zPriority = self->zPriority + 1;
            }
        }
        break;

    case 9:
        switch (self->step_s) {
        case 0:
            if (!AnimateEntity(D_us_80180778, self)) {
                SetSubStep(1);
            }
            break;

        case 1:
            self->velocityY = FIX(-6);
            if (self->facingLeft) {
                self->velocityX = FIX(-2.5);
            } else {
                self->velocityX = FIX(2.5);
            }
            self->step_s++;
            // fallthrough
        case 2:
            MoveEntity();
            self->velocityY += FIX(7.0 / 32.0);
            if (func_us_80194338_from_rbo0(D_us_801806D8) & 1) {
                PlaySfxPositional(SFX_START_SLAM_B);
                g_api.ShakeCamera(SHAKE_Y_SMALL);
                self->step_s++;
            }
            break;

        case 3:
            if (!AnimateEntity(D_us_80180788, self)) {
                SetStep(3);
            }
            break;
        }
        break;

    case 4:
        switch (self->step_s) {
        case 0:
            if (!AnimateEntity(D_us_80180778, self)) {
                SetSubStep(1);
            }
            break;

        case 1:
            self->velocityY = FIX(-6);
            if (self->facingLeft) {
                self->velocityX = FIX(2.5);
            } else {
                self->velocityX = FIX(-2.5);
            }
            self->step_s++;
            // fallthrough
        case 2:
            MoveEntity();
            self->velocityY += FIX(7.0 / 32.0);
            if (func_us_80194338_from_rbo0(D_us_801806D8) & 1) {
                PlaySfxPositional(SFX_START_SLAM_B);
                g_api.ShakeCamera(SHAKE_Y_SMALL);
                self->step_s++;
            }
            break;

        case 3:
            if (!AnimateEntity(D_us_80180788, self)) {
                SetStep(3);
            }
            break;
        }
        break;

    case 6:
        switch (self->step_s) {
        case 0:
            self->ext.cerberos.howlCount = 8;
            self->step_s++;
            // fallthrough
        case 1:
            if (!AnimateEntity(D_us_8018072C, self)) {
                if (!--self->ext.cerberos.howlCount) {
                    SetStep(3);
                }
            }
            if (self->pose == 5 && !self->poseTimer) {
                PlaySfxPositional(SFX_B07_STOMP);
                PlaySfxPositional(SFX_WARG_ATTACK);
                entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
                if (entity != NULL) {
                    CreateEntityFromEntity(E_UNK_1D, self, entity);
                    entity->facingLeft = self->facingLeft;
                    if (self->facingLeft) {
                        entity->posX.i.hi += 0x18;
                    } else {
                        entity->posX.i.hi -= 0x18;
                    }
                    entity->params = self->ext.cerberos.flameCount;
                    entity->zPriority = self->zPriority + 1;
                }
                self->ext.cerberos.flameCount++;
                if (self->ext.cerberos.flameCount > 2) {
                    self->ext.cerberos.flameCount = 0;
                }
            }
            break;
        }
        break;

    case 8:
        switch (self->step_s) {
        case 0:
            self->hitboxState = 0;
            D_us_80180848 |= 4;
            PlaySfxPositional(SFX_WARG_DEATH_HOWL);
            self->step_s++;
            // fallthrough
        case 1:
            if (!(g_Timer & 7)) {
                PlaySfxPositional(SFX_EXPLODE_B);
                entity = AllocEntity(&g_Entities[192], &g_Entities[256]);
                if (entity != NULL) {
                    CreateEntityFromEntity(E_UNK_20, self, entity);
                    entity->params = 1;
                    entity->zPriority = self->zPriority + 1;
                    entity->posX.i.hi += -0x20 + (Random() & 0x3F);
                    entity->posY.i.hi += -0xC + (Random() & 0x1F);
                }
            }
            if (!AnimateEntity(D_us_8018076C, self)) {
                PlaySfxPositional(SFX_BOSS_LARGE_FLAMES);
                self->ext.cerberos.timer = 0x50;
                self->step_s++;
            }
            break;

        case 2:
            entity = AllocEntity(&g_Entities[192], &g_Entities[256]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_UNK_20, self, entity);
                entity->params = 2;
                entity->zPriority = self->zPriority + 1;
                entity->posX.i.hi += -0x20 + (Random() & 0x3F);
                if (self->facingLeft) {
                    entity->posX.i.hi -= 0xC;
                } else {
                    entity->posX.i.hi += 0xC;
                }
                entity->posY.i.hi += 0x18;
            }
            if (!--self->ext.cerberos.timer) {
                self->animCurFrame = 0;
                self->step_s++;
            }
            break;

        case 3:
            D_us_80180848 |= 8;
            self->step_s++;
            break;

        case 4:
            break;
        }
        break;

    case 0xFF:
#include "../../st/pad2_anim_debug.h"
    }

    posX = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
    if (self->velocityX < 0) {
        if (posX < 0x68) {
            self->posX.i.hi = 0x68 - g_Tilemap.scrollX.i.hi;
        }
    } else {
        if (posX > 0x1A0) {
            self->posX.i.hi = 0x1A0 - g_Tilemap.scrollX.i.hi;
        }
    }

    hitbox = D_us_801807E4[0];
    hitbox += D_us_8018081C[self->animCurFrame] * 4;
    self->hitboxOffX = *hitbox++;
    self->hitboxOffY = *hitbox++;
    self->hitboxWidth = *hitbox++;
    self->hitboxHeight = *hitbox++;
}

void func_us_801959E0(Entity* self) {
    Entity* entity;

    if (D_us_80180848 & 4) {
        DestroyEntity(self);
        return;
    }

    if (self->flags & FLAG_DEAD) {
        entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
        if (entity != NULL) {
            CreateEntityFromEntity(E_EXPLOSION, self, entity);
            entity->params = 1;
        }
        DestroyEntity(self);
        return;
    }

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_8018046C);
        if (self->facingLeft) {
            self->velocityX = FIX(6);
        } else {
            self->velocityX = FIX(-6);
        }
        // fallthrough
    case 1:
        MoveEntity();
        AnimateEntity(D_us_801807BC[self->params], self);
        break;
    }
}

void func_us_80195AF0(Entity* self) {
    Entity* entity;
    s16 angle;

    if (D_us_80180848 & 4) {
        DestroyEntity(self);
        return;
    }

    if (!self->step) {
        angle = -0x680;
        InitializeEntity(D_us_80180478);
        self->drawFlags = ENTITY_SCALEX | ENTITY_ROTATE;
        self->scaleX = 0x80;
        self->palette = D_us_801806E8[self->params];
        self->rotate = ROT(-56.25);
        if (self->facingLeft) {
            angle = -0x180;
        }
        self->velocityX = rcos(angle) * FIX(6) >> 12;
        self->velocityY = rsin(angle) * FIX(6) >> 12;
    }
    MoveEntity();
    if (!AnimateEntity(D_us_801807C8, self)) {
        DestroyEntity(self);
    }
    if (self->pose == 8 && !self->poseTimer) {
        entity = AllocEntity(&g_Entities[128], &g_Entities[224]);
        if (entity != NULL) {
            CreateEntityFromEntity(E_UNK_1E, self, entity);
            entity->params = self->params;
            entity->facingLeft = self->facingLeft;
        }
    }
}

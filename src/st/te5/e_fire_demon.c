// SPDX-License-Identifier: AGPL-3.0-or-later
#include "te5.h"

extern EInit D_us_8018086C;

// the bats either go after the player or in a random direction
static u8 D_us_801818C0 = 0;
static u16 D_us_801818C4[] = {0, 16, 32, 48, 64, 80, 96, 112};
static u8 D_us_801818D4[] = {
    4, 1, 2, 2, 4, 3, 2, 4, 5, 5, 6, 7, 3, 6, 3, 4, 2, 2, 0, 0};
static u8 D_us_801818E8[] = {0x00, 0x20, 0x40, 0x60, 0x80, 0xA0, 0xC0, 0xE0};

// angle the bats turn to
static u8 D_us_801DDCFC;
STATIC_PAD_BSS(107);
static u8 D_us_801DDD68;

void func_us_801CCFC4(Entity* self) {
    self->ext.fireDemonBat.prevX.val -= self->posX.val - self->velocityX;
    self->ext.fireDemonBat.x.val -= self->ext.fireDemonBat.prevX.val;
    self->ext.fireDemonBat.prevY.val -= self->posY.val - self->velocityY;
    self->ext.fireDemonBat.y.val -= self->ext.fireDemonBat.prevY.val;
    self->ext.fireDemonBat.prevX.val = self->posX.val;
    self->ext.fireDemonBat.prevY.val = self->posY.val;
}

u8 func_us_801CD020(void) { return D_us_801818E8[Random() & 7]; }

u8 func_us_801CD050(void) {
    return GetAnglePointToEntityShifted(
        g_CurrentEntity->ext.fireDemonBat.x.i.hi,
        g_CurrentEntity->ext.fireDemonBat.y.i.hi);
}

void func_us_801CD084(void) {
    AnimateEntity(D_us_801818D4, g_CurrentEntity);
    MoveEntity();
    func_us_801CCFC4(g_CurrentEntity);
    g_CurrentEntity->ext.fireDemonBat.angle = AdjustValueWithinThreshold(
        5, g_CurrentEntity->ext.fireDemonBat.angle, D_us_801DDCFC);
    SetEntityVelocityFromAngle(g_CurrentEntity->ext.fireDemonBat.angle, 0x1F);
}

// Swarm of bats, each one spawns the next until there are five of them
void func_us_801CD110(Entity* self) {
    Entity* entity;

    if (++self->ext.fireDemonBat.spawnTimer == 0x11 &&
        self[-8].entityId != E_FD_BAT) {
        self[2].entityId = E_FD_BAT;
        self[2].pfnUpdate = func_us_801CD110;
    }
    if (self->flags & FLAG_DEAD) {
        entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
        if (entity != NULL) {
            CreateEntityFromEntity(E_EXPLOSION, self, entity);
            entity->params = EXPLOSION_SMALL;
        }
        DestroyEntity(self);
        return;
    }

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_8018086C);
        if (self[-1].entityId == E_FD_BAT) {
            self->zPriority = self[-1].zPriority - 1;
        }
        self->drawFlags |= ENTITY_SCALEX | ENTITY_SCALEY;
        self->scaleY = self->scaleX = 0x400;
        self->animCurFrame = 0;
        self->hitboxState = 0;
        self->velocityX = FIX(13.0);
        self->velocityY = FIX(1.75);
        self->ext.fireDemonBat.timer = 0;
        self->posY.i.hi += D_us_801818C4[Random() & 7];
        break;

    case 1:
        if (!GetSideToPlayer() && GetDistanceToPlayerX() > 0x20) {
            self->velocityY = (GetDistanceToPlayerY() << 0x10) / 48;
            if (GetSideToPlayer() >> 1) {
                self->velocityY = -self->velocityY;
            }
            self->step++;
        }
        break;

    case 2:
        if (self->ext.fireDemonBat.timer++ > 0x30) {
            self->step++;
        }
        self->scaleX -= 0x10;
        self->scaleY -= 0x10;
        self->velocityX -= FIX(0.40625);
        if (self->velocityX < FIX(-1.5)) {
            self->velocityX = FIX(-1.5);
        }
        AnimateEntity(D_us_801818D4, self);
        MoveEntity();
        break;

    case 3:
        self->animCurFrame = 1;
        self->hitboxState = 3;
        self->step++;
        break;

    case 4:
        D_us_801DDD68 = 0xF;
        if (D_us_801818C0 ^= 1) {
            D_us_801DDCFC = func_us_801CD020();
        } else {
            D_us_801DDCFC = func_us_801CD050();
        }
        self->step++;
        break;

    case 5:
        AnimateEntity(D_us_801818D4, self);
        if (D_us_801818C0) {
            if (!D_us_801DDD68--) {
                self->step--;
            }
        } else {
            if (!D_us_801DDD68--) {
                self->step--;
            }
            D_us_801DDCFC = func_us_801CD050();
        }
        func_us_801CD084();
        break;
    }
}

#include "../e_fire_demon.h"

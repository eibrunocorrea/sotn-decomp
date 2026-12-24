// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rbo2.h"
#include "sfx.h"

s16 _LimitAngleChange(s16 delta, s16 base, s16 target) {
    s16 diff;
    s16 ret;

    base &= 0xFFF;
    diff = target - base;
    ret = diff;

    if (diff > ROT(180)) {
        ret = diff - ROT(360);
    }

    if (diff < ROT(-180)) {
        ret = diff + ROT(360);
    }

    if (abs(ret) > delta) {
        if (diff < 0) {
            ret = base - delta;
        } else {
            ret = base + delta;
        }
        return ret;
    }

    return target;
}

void func_us_8019B430(void) {
    Entity* entity;
    s32 posX;
    s32 posY;

    if (!(g_Timer & 0xF)) {
        entity = AllocEntity(&g_Entities[160], &g_Entities[168]);
        if (entity != NULL) {
            CreateEntityFromCurrentEntity(E_ID(UNK_17), entity);
            posX = rand() & 0xFF;
            posY = (rand() & 0x3F) + 0x20;
            entity->posX.i.hi = posX;
            entity->posY.i.hi = posY;
        }
    }
}

#include "../../st/approach_s16.h"

extern u8 D_us_8018066C[];
extern u8 D_us_8018067C[];
extern u8 D_us_80180694[];
extern u8 D_us_801806A8[];
extern u8 D_us_801806B0[];
extern u8 D_us_801806B8[];
extern u8 D_us_801806D0[];
extern EInit g_EInitDeath1;
extern s32 g_BossMgrState;
void func_us_8019B430(void);

void func_us_8019B52C(Entity* self) {
    Entity* entity;
    Primitive* prim;
    s32 primIndex;
    s32 posX;
    s32 posY;
    s16 angle;
    s32 count;
    s32 dist;

    if (self->flags & FLAG_DEAD) {
        if (self->step != 9) {
            SetStep(9);
        }
    }

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitDeath1);
        self->hitboxOffY = -5;
        self->hitboxState = 2;
        primIndex = g_api.AllocPrimitives(PRIM_TILE, 3);
        if (primIndex == -1) {
            self->step = 0;
            break;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        prim = &g_PrimBuf[primIndex];
        self->ext.deathBoss.prim = prim;
        while (prim != NULL) {
            prim->u0 = prim->v0 = 0;
            prim->priority = self->zPriority;
            prim->drawMode = DRAW_HIDE | DRAW_UNK02;
            prim = prim->next;
        }
        SetStep(1);
    case 1:
        AnimateEntity(D_us_8018066C, self, entity);
        self->facingLeft = (GetSideToPlayer() & 1) ^ 1;
        self->hitboxState = 0;
        if (g_BossMgrState & BOSS_MGR_DEATH_FIGHT_ON) {
            self->hitboxState = 2;
            SetStep(2);
        }
        break;

    case 2:
        if (self->hitFlags & 3) {
            SetStep(8);
            break;
        }
        switch (self->step_s) {
        case 0:
            self->ext.deathBoss.timer = ((Random() & 3) << 5) + 0x20;
            entity = &PLAYER;
            posX = entity->posX.i.hi;
            posY = entity->posY.i.hi;
            if (self->posX.i.hi > entity->posX.i.hi) {
                posX -= 0x60;
            } else {
                posX += 0x60;
            }
            posY -= Random() & 0x3F;
            posX -= self->posX.i.hi;
            posY -= self->posY.i.hi;
            prim = self->ext.deathBoss.prim;
            prim->x0 = posX;
            prim->y0 = posY;
            self->ext.deathBoss.angle = rand() & 0xFFF;
            self->ext.deathBoss.speed = FIX(1.75);
            self->step_s++;
        case 1:
            AnimateEntity(D_us_8018066C, self, entity);
            MoveEntity();
            prim = self->ext.deathBoss.prim;
            posX = prim->x0;
            posY = prim->y0;
            posX -= self->posX.i.hi;
            posY -= self->posY.i.hi;
            angle = ratan2(posY, posX);
            angle = _LimitAngleChange(0x30, self->ext.deathBoss.angle, angle);
            self->velocityX = (self->ext.deathBoss.speed * rcos(angle)) >> 12;
            self->velocityY = (self->ext.deathBoss.speed * rsin(angle)) >> 12;
            self->ext.deathBoss.angle = angle;
            if (self->ext.deathBoss.speed > FIX(0.875)) {
                self->ext.deathBoss.speed -= self->ext.deathBoss.speed >> 4;
            }
            func_us_8019B430();
            if (!--self->ext.deathBoss.timer) {
                self->step_s--;
            }
            if (!self->ext.deathBoss.unk88) {
                if (self->hitPoints <
                    g_api.enemyDefs[ENEMY_DEATH].hitPoints -
                        g_api.enemyDefs[ENEMY_DEATH].hitPoints / 4) {
                    SetStep(3);
                }
            } else if (
                self->hitPoints < g_api.enemyDefs[ENEMY_DEATH].hitPoints / 2) {
                SetStep(4);
            }
            break;
        }
        break;

    case 3:
        switch (self->step_s) {
        case 0:
            if (!AnimateEntity(D_us_8018067C, self)) {
                SetSubStep(1);
            }
            break;
        case 1:
            entity = self + 1;
            CreateEntityFromEntity(E_ID(UNK_18), self, entity);
            entity->posX.i.hi -= 0x28;
            entity->posY.i.hi -= 0x1C;
            entity->params = 0;
            entity->zPriority = self->zPriority + 1;
            entity->ext.rbo2Ball.parent = self;
            entity = self + 2;
            CreateEntityFromEntity(E_ID(UNK_18), self, entity);
            entity->posX.i.hi += 0x28;
            entity->posY.i.hi -= 0x1C;
            entity->params = 1;
            entity->zPriority = self->zPriority + 1;
            entity->ext.rbo2Ball.parent = self;
            self->ext.deathBoss.timer = 0x80;
            self->step_s++;
        case 2:
            if (!(self->ext.deathBoss.timer & 0xF)) {
                PlaySfxPositional(SFX_RIC_SUC_REVIVE);
            }
            AnimateEntity(D_us_801806A8, self);
            if (!--self->ext.deathBoss.timer) {
                SetSubStep(3);
            }
            break;
        case 3:
            if (!AnimateEntity(D_us_80180694, self)) {
                PlaySfxPositional(SFX_DEATH_BALL_ATTACK);
                self->ext.deathBoss.unk88 = 1;
                self->step_s++;
            }
            break;
        case 4:
            if (!AnimateEntity(D_us_801806B0, self)) {
                SetStep(2);
            }
            break;
        }
        break;

    case 4:
        switch (self->step_s) {
        case 0:
            self->ext.deathBoss.unk89 = 1;
            self->velocityX = 0;
            self->velocityY = 0;
            self->step_s++;
        case 1:
            if (!AnimateEntity(D_us_8018067C, self)) {
                PlaySfxPositional(SFX_DEATH_PAIN_A);
                SetSubStep(2);
            }
            break;
        case 2:
            AnimateEntity(D_us_801806A8, self);
            entity = self + 1;
            if (entity->ext.rbo2Ball.unk8A) {
                entity = self + 2;
                if (entity->ext.rbo2Ball.unk8A) {
                    self->ext.deathBoss.unk8B = 1;
                    SetStep(5);
                }
            }
            break;
        }
        break;

    case 5:
        AnimateEntity(D_us_801806A8, self);
        MoveEntity();
        self->ext.deathBoss.unk94 += ROT(5.625);
        self->velocityY = (rsin(self->ext.deathBoss.unk94) * FIX(0.75)) >> 12;
        if (self->posY.i.hi < 0x68) {
            self->velocityY += FIX(0.0625);
        } else {
            self->velocityY -= FIX(0.0625);
        }
        if (self->posX.i.hi < 0x80) {
            if (self->velocityX < FIX(0.875)) {
                self->velocityX += FIX(0.03125);
            }
        } else if (self->velocityX > FIX(-0.875)) {
            self->velocityX -= FIX(0.03125);
        }
        if (self->hitPoints < g_api.enemyDefs[ENEMY_DEATH].hitPoints / 3) {
            SetStep(6);
        }
        break;

    case 6:
        switch (self->step_s) {
        case 0:
            g_BossMgrState |= 4;
            self->step_s++;
        case 1:
            AnimateEntity(D_us_801806A8, self);
            entity = self + 1;
            if (entity->ext.rbo2Ball.unk8A) {
                entity = self + 2;
                if (entity->ext.rbo2Ball.unk8A) {
                    self->ext.deathBoss.unk8C = 1;
                    self->ext.deathBoss.timer = 0x40;
                    PlaySfxPositional(SFX_DEATH_SCYTHE_ATTACK);
                    self->step_s++;
                }
            }
            break;
        case 2:
            AnimateEntity(D_us_801806A8, self);
            if (!--self->ext.deathBoss.timer) {
                self->ext.deathBoss.unk94 = ROT(45);
                SetStep(7);
            }
            break;
        }
        break;

    case 7:
        switch (self->step_s) {
        case 0:
            AnimateEntity(D_us_8018066C, self);
            entity = self + 1;
            if (entity->ext.rbo2Ball.unk8A) {
                entity = self + 2;
                if (entity->ext.rbo2Ball.unk8A) {
                    SetSubStep(1);
                }
            }
            break;
        case 1:
            if (!AnimateEntity(D_us_801806B8, self)) {
                self->ext.deathBoss.unk8D = 1;
                self->ext.deathBoss.timer = 0x10;
                SetSubStep(2);
            }
            if (!self->poseTimer && self->pose == 4) {
                PlaySfxPositional(SFX_DEATH_ATTACK);
            }
            break;
        case 2:
            self->ext.deathBoss.unk8D = 0;
            if (!--self->ext.deathBoss.timer) {
                SetSubStep(0);
            }
            break;
        }
        MoveEntity();
        entity = &PLAYER;
        angle = self->ext.deathBoss.unk94;
        posX = entity->posX.i.hi + ((rcos(angle) * 0x60) >> 12);
        posY = entity->posY.i.hi - ((rsin(angle) * 0x60) >> 12);
        posX -= self->posX.i.hi;
        posY -= self->posY.i.hi;
        angle = ratan2(posY, posX);
        self->ext.deathBoss.speed = FIX(1.75);
        angle = _LimitAngleChange(0x30, self->ext.deathBoss.angle, angle);
        self->velocityX = (self->ext.deathBoss.speed * rcos(angle)) >> 12;
        self->velocityY = (self->ext.deathBoss.speed * rsin(angle)) >> 12;
        self->ext.deathBoss.angle = angle;
        posX = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
        if (posX > 0x180) {
            self->ext.deathBoss.unk94 = ROT(135);
        }
        if (posX < 0x80) {
            self->ext.deathBoss.unk94 = ROT(45);
        }
        break;

    case 8:
        if (!self->step_s) {
            self->ext.deathBoss.timer = 0x40;
            if (GetSideToPlayer() & 1) {
                self->velocityX = FIX(4);
            } else {
                self->velocityX = FIX(-4);
            }
            self->velocityY = FIX(-4);
            if (Random() & 1) {
                PlaySfxPositional(SFX_DEATH_PAIN_B);
            } else {
                PlaySfxPositional(SFX_DEATH_PAIN_C);
            }
            posX = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
            if (posX > 0x180) {
                self->velocityX = FIX(-7);
            }
            if (posX < 0x80) {
                self->velocityX = FIX(7);
            }
            self->step_s++;
        }
        AnimateEntity(D_us_801806D0, self);
        MoveEntity();
        self->velocityX -= self->velocityX >> 5;
        self->velocityY -= self->velocityY >> 5;
        self->velocityY += FIX(0.0625);
        if (!--self->ext.deathBoss.timer) {
            SetStep(2);
        }
        break;

    case 9:
        switch (self->step_s) {
        case 0:
            self->hitboxState = 0;
            g_BossMgrState |= 8;
            prim = self->ext.deathBoss.prim;
            prim->x0 = 0x90;
            prim->y0 = 0x68;
            PlaySfxPositional(SFX_DEATH_YOURE_STRONG_INDEED);
            self->step_s++;
        case 1:
            AnimateEntity(D_us_8018066C, self);
            MoveEntity();
            prim = self->ext.deathBoss.prim;
            posX = prim->x0 - self->posX.i.hi;
            posY = prim->y0 - self->posY.i.hi;
            angle = ratan2(posY, posX);
            self->velocityX = rcos(angle) * 16;
            self->velocityY = rsin(angle) * 16;
            dist = SquareRoot0(posX * posX + posY * posY);
            if (dist < 8) {
                self->step_s++;
            }
            break;
        case 2:
            self->ext.deathBoss.unk90 = 0x40;
            self->ext.deathBoss.unk98 = 0;
            self->opacity = 0x80;
            self->drawFlags |= ENTITY_OPACITY;
            prim = self->ext.deathBoss.prim;
            prim->type = PRIM_G4;
            prim->x0 = prim->x2 = self->posX.i.hi;
            prim->x1 = prim->x3 = self->posX.i.hi;
            prim->y0 = prim->y1 = 0;
            prim->y2 = prim->y3 = 0x100;
            prim->r0 = prim->g0 = prim->b0 = self->ext.deathBoss.unk90;
            LOW(prim->r1) = LOW(prim->r0);
            LOW(prim->r2) = LOW(prim->r0);
            LOW(prim->r3) = LOW(prim->r0);
            prim->priority = 0xC0;
            prim->drawMode =
                DRAW_TPAGE2 | DRAW_TPAGE | DRAW_UNK02 | DRAW_TRANSP;
            prim = prim->next;
            prim->type = PRIM_G4;
            prim->x0 = prim->x2 = self->posX.i.hi;
            prim->x1 = prim->x3 = self->posX.i.hi;
            prim->y0 = prim->y1 = 0;
            prim->y2 = prim->y3 = 0x100;
            prim->r0 = prim->g0 = prim->b0 = 0;
            LOW(prim->r2) = LOW(prim->r0);
            prim->r1 = prim->g1 = prim->b1 = self->ext.deathBoss.unk90;
            LOW(prim->r3) = LOW(prim->r1);
            prim->priority = 0xC0;
            prim->drawMode =
                DRAW_TPAGE2 | DRAW_TPAGE | DRAW_UNK02 | DRAW_TRANSP;
            prim = prim->next;
            prim->type = PRIM_G4;
            prim->x0 = prim->x2 = self->posX.i.hi;
            prim->x1 = prim->x3 = self->posX.i.hi;
            prim->y0 = prim->y1 = 0;
            prim->y2 = prim->y3 = 0x100;
            prim->r0 = prim->g0 = prim->b0 = self->ext.deathBoss.unk90;
            LOW(prim->r2) = LOW(prim->r0);
            prim->r1 = prim->g1 = prim->b1 = 0;
            LOW(prim->r3) = LOW(prim->r1);
            prim->priority = 0xC0;
            prim->drawMode =
                DRAW_TPAGE2 | DRAW_TPAGE | DRAW_UNK02 | DRAW_TRANSP;
            prim = prim->next;
            self->ext.deathBoss.timer = 0x20;
            PlaySfxPositional(SFX_TELEPORT_BANG_B);
            self->step_s++;
        case 3:
            prim = self->ext.deathBoss.prim;
            prim = prim->next;
            prim->x0 = prim->x2 -= 2;
            prim = prim->next;
            prim->x1 = prim->x3 += 2;
            posX = prim->x1 - self->posX.i.hi;
            if (posX == 0x30) {
                PlaySfxPositional(SFX_DEATH_BUT_NOW_YOU_WILL_DIE);
                self->step_s++;
            }
            break;
        case 4:
            count = 0;
            self->ext.deathBoss.unk98 += 4;
            posX = self->posX.i.hi - self->ext.deathBoss.unk98;
            if (posX < 0) {
                count++;
                posX = 0;
            }
            prim = self->ext.deathBoss.prim;
            prim->x0 = prim->x2 = posX;
            prim = prim->next;
            prim->x0 = prim->x2 = posX - 0x30;
            prim->x1 = prim->x3 = posX;
            posX = self->posX.i.hi + self->ext.deathBoss.unk98;
            if (posX > 0x100) {
                count++;
                posX = 0x100;
            }
            prim = self->ext.deathBoss.prim;
            prim->x1 = prim->x3 = posX;
            prim = prim->next;
            prim = prim->next;
            prim->x0 = prim->x2 = posX;
            prim->x1 = prim->x3 = posX + 0x30;
            if (self->opacity) {
                self->opacity -= 8;
            }
            if (self->ext.deathBoss.unk90 < 0xF0) {
                self->ext.deathBoss.unk90 += 8;
            }
            prim = self->ext.deathBoss.prim;
            prim->r0 = prim->g0 = prim->b0 = self->ext.deathBoss.unk90;
            LOW(prim->r1) = LOW(prim->r0);
            LOW(prim->r2) = LOW(prim->r0);
            LOW(prim->r3) = LOW(prim->r0);
            prim = prim->next;
            prim->r0 = prim->g0 = prim->b0 = 0;
            LOW(prim->r2) = LOW(prim->r0);
            prim->r1 = prim->g1 = prim->b1 = self->ext.deathBoss.unk90;
            LOW(prim->r3) = LOW(prim->r1);
            prim = prim->next;
            prim->r0 = prim->g0 = prim->b0 = self->ext.deathBoss.unk90;
            LOW(prim->r2) = LOW(prim->r0);
            prim->r1 = prim->g1 = prim->b1 = 0;
            LOW(prim->r3) = LOW(prim->r1);
            if (count == 2) {
                self->step_s++;
            }
            break;
        case 5:
            prim = self->ext.deathBoss.prim;
            while (prim != NULL) {
                prim->drawMode = DRAW_HIDE;
                prim = prim->next;
            }
            entity = &g_Entities[96];
            CreateEntityFromEntity(E_ID(UNK_1B), self, entity);
            self->step_s++;
            break;
        case 6:
            self->animCurFrame = 0;
            break;
        }
        break;

    case 0xFF:
#include "../../st/pad2_anim_debug.h"
    }

    posX = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
    posY = self->posY.i.hi + g_Tilemap.scrollY.i.hi;
    if (self->velocityX < 0) {
        if (posX < 0x20) {
            self->posX.i.hi = 0x20 - g_Tilemap.scrollX.i.hi;
        }
    } else if (posX > 0x1E0) {
        self->posX.i.hi = 0x1E0 - g_Tilemap.scrollX.i.hi;
    }
    if (self->velocityY < 0) {
        if (posY < 0x50) {
            self->posY.i.hi = 0x50 - g_Tilemap.scrollY.i.hi;
        }
    } else if (posY > 0xE0) {
        self->posY.i.hi = 0xE0 - g_Tilemap.scrollY.i.hi;
    }
}

extern EInit D_us_801804A0;
extern u8 D_us_801806E0[];
extern u8 D_us_801806F8[];

void func_us_8019C718(Entity* self) {
    s16 angle;
    s32 posX;
    s32 posY;
    Entity* entity;

    if (g_BossMgrState & 8) {
        self->flags |= FLAG_DEAD;
    }
    if ((self->flags & FLAG_DEAD) && self->step != 3) {
        PlaySfxPositional(SFX_METAL_CLANG_C);
        self->hitboxState = 0;
        SetStep(3);
    }
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_801804A0);
        self->facingLeft = Random() & 1;
        self->hitboxState = 0;
        // fallthrough
    case 1:
        if (!AnimateEntity(D_us_801806E0, self)) {
            self->hitboxState = 3;
            self->animCurFrame = 0x4F;
            self->drawFlags = ENTITY_ROTATE;
            SetStep(2);
        }
        break;
    case 2:
        if (!self->step_s) {
            entity = &PLAYER;
            posX = entity->posX.i.hi;
            posY = entity->posY.i.hi;
            posX += (Random() & 0x3F) - 0x20;
            posY += (Random() & 0x3F) - 0x20;
            posX -= self->posX.i.hi;
            posY -= self->posY.i.hi;
            angle = ratan2(posY, posX);
            self->velocityX = (rcos(angle) << 16) >> 12;
            self->velocityY = (rsin(angle) << 16) >> 12;
            PlaySfxPositional(SFX_WEAPON_SCRAPE_ECHO);
            self->step_s++;
        }
        MoveEntity();
        self->rotate += ROT(16.875);
        break;
    case 3:
        if (!AnimateEntity(D_us_801806F8, self)) {
            DestroyEntity(self);
        }
        break;
    }
}

extern EInit D_us_801804AC;
extern u8 D_us_80180708[];
extern u8 D_us_80180718[];
extern u8 D_us_8018072C[];
extern u8 D_us_80180744[];
extern u8 D_us_8018075C[];
extern s32 g_BossMgrState;

void func_us_8019C924(Entity* self) {
    Entity* entity;
    s32 dx;
    s32 dy;
    s16 angle;
    s32 animDone;
    s32 dist;
    EnemyDef* enemyDef;

    FntPrint("ball_step %x\n", self->step);
    if (g_BossMgrState & 8) {
        entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
        if (entity != NULL) {
            CreateEntityFromEntity(E_EXPLOSION, self, entity);
            entity->params = EXPLOSION_BIG;
        }
        DestroyEntity(self);
        return;
    }

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_801804AC);
        self->hitboxState = 0;
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
        self->scaleX = self->scaleY = 0x80;
        self->blendMode = BLEND_TRANSP | BLEND_ADD;
        PlaySfxPositional(SFX_RAPID_SYNTH_BUBBLE_SHORT);
        // fallthrough
    case 1:
        if (!AnimateEntity(D_us_80180708, self)) {
            self->step++;
        }
        // fallthrough
    case 2:
        self->scaleX += 4;
        if (self->scaleX > 0x100) {
            self->hitboxState = 1;
            self->drawFlags = ENTITY_DEFAULT;
            SetStep(3);
        }
        self->scaleY = self->scaleX;
        break;

    case 3:
        AnimateEntity(D_us_80180718, self);
        entity = self->ext.rbo2Ball.parent;
        if (entity->ext.rbo2Ball.unk88) {
            self->ext.rbo2Ball.angle = ROT(90);
            SetStep(4);
        }
        break;

    case 4:
        AnimateEntity(D_us_80180718, self);
        MoveEntity();
        entity = &PLAYER;
        dx = entity->posX.i.hi;
        dy = entity->posY.i.hi;
        dx += (Random() & 0x3F) - 0x20;
        dy += (Random() & 0x3F) - 0x20;
        dx -= self->posX.i.hi;
        dy -= self->posY.i.hi;
        angle = ratan2(dy, dx);
        angle = LimitAngleChange(0x40, self->ext.rbo2Ball.angle, angle);
        self->velocityX = (rcos(angle) * FIX(0.4375)) >> 12;
        self->velocityY = (rsin(angle) * FIX(0.4375)) >> 12;
        self->ext.rbo2Ball.angle = angle;
        entity = self->ext.rbo2Ball.parent;
        if (entity->ext.rbo2Ball.unk89) {
            SetStep(5);
        }
        break;

    case 5:
        AnimateEntity(D_us_80180718, self);
        MoveEntity();
        entity = self->ext.rbo2Ball.parent;
        if (!self->params) {
            dx = entity->posX.i.hi - 0x20;
        } else {
            dx = entity->posX.i.hi + 0x20;
        }
        dy = entity->posY.i.hi - 0x1C;
        dx -= self->posX.i.hi;
        dy -= self->posY.i.hi;
        angle = ratan2(dy, dx);
        self->velocityX = (rcos(angle) * FIX(1.75)) >> 12;
        self->velocityY = (rsin(angle) * FIX(1.75)) >> 12;
        dist = SquareRoot0(dx * dx + dy * dy);
        if (dist < 4) {
            self->ext.rbo2Ball.unk8A = 1;
            self->step++;
        }
        break;

    case 6:
        switch (self->step_s) {
        case 0:
            self->hitboxState = 0;
            AnimateEntity(D_us_80180718, self);
            entity = self->ext.rbo2Ball.parent;
            if (entity->ext.rbo2Ball.unk8B) {
                self->ext.rbo2Ball.unk8A = 0;
                SetSubStep(1);
            }
            break;
        case 1:
            if (!AnimateEntity(D_us_8018072C, self)) {
                SetStep(7);
            }
            break;
        }
        break;

    case 7:
        switch (self->step_s) {
        case 0:
            entity = AllocEntity(&g_Entities[176], &g_Entities[184]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_19), self, entity);
                entity->ext.rbo2Ball.parent = self;
                if (!self->params) {
                    entity->ext.rbo2Ball.unkA0 = self + 1;
                } else {
                    entity->ext.rbo2Ball.unkA0 = self - 1;
                }
                entity->facingLeft = self->params;
                entity->zPriority = self->zPriority + 1;
                self->ext.rbo2Ball.unk8C = 0;
                PlaySfxPositional(SFX_LOW_SYNTH_BUBBLES);
                self->step_s++;
            }
            break;
        case 1:
            self->ext.rbo2Ball.timer = 0x60;
            self->step_s++;
            break;
        case 2:
            if (!--self->ext.rbo2Ball.timer) {
                self->step_s = 0;
            }
            break;
        }
        if (g_Timer & 1) {
            self->animCurFrame = 0x39;
        } else {
            self->animCurFrame = 0;
        }
        MoveEntity();
        entity = self->ext.rbo2Ball.parent;
        dy = entity->posY.i.hi - 0x1C;
        if (!self->params) {
            dx = entity->posX.i.hi - 0x50;
        } else {
            dx = entity->posX.i.hi + 0x50;
        }
        dx -= self->posX.i.hi;
        dy -= self->posY.i.hi;
        angle = ratan2(dy, dx);
        self->velocityX = (rcos(angle) * FIX(0.875)) >> 12;
        self->velocityY = (rsin(angle) * FIX(0.875)) >> 12;
        dist = SquareRoot0(dx * dx + dy * dy);
        if (dist < 3) {
            self->velocityX = 0;
            self->velocityY = 0;
        }
        if (g_BossMgrState & 4) {
            SetStep(8);
        }
        break;

    case 8:
        switch (self->step_s) {
        case 0:
            animDone = AnimateEntity(D_us_80180744, self);
            MoveEntity();
            entity = self->ext.rbo2Ball.parent;
            if (!self->params) {
                dx = entity->posX.i.hi - 0x20;
            } else {
                dx = entity->posX.i.hi + 0x20;
            }
            dy = entity->posY.i.hi - 0x1C;
            dx -= self->posX.i.hi;
            dy -= self->posY.i.hi;
            angle = ratan2(dy, dx);
            self->velocityX = (rcos(angle) * FIX(1.75)) >> 12;
            self->velocityY = (rsin(angle) * FIX(1.75)) >> 12;
            dist = SquareRoot0(dx * dx + dy * dy);
            if (dist < 4 && !animDone) {
                self->ext.rbo2Ball.unk8A = 1;
                SetSubStep(1);
            }
            break;
        case 1:
            AnimateEntity(D_us_80180718, self);
            entity = self->ext.rbo2Ball.parent;
            if (entity->ext.rbo2Ball.unk8C) {
                self->facingLeft = self->params;
                SetSubStep(2);
            }
            break;
        case 2:
            if (!AnimateEntity(D_us_8018075C, self)) {
                enemyDef = &g_api.enemyDefs[ENEMY_DEATH_UNK_168];
                self->attackElement = enemyDef->attackElement;
                self->attack = enemyDef->attack;
                self->hitboxWidth = enemyDef->hitboxWidth;
                self->hitboxHeight = enemyDef->hitboxHeight;
                self->hitboxState = 1;
                self->blendMode = BLEND_NO;
                self->drawFlags = ENTITY_ROTATE;
                SetStep(9);
            }
            break;
        }
        break;

    case 9:
        switch (self->step_s) {
        case 0:
            self->ext.rbo2Ball.unk8A = 1;
            self->step_s++;
            // fallthrough
        case 1:
            MoveEntity();
            func_801CDC80(&self->rotate, 0, 0x40);
            entity = self->ext.rbo2Ball.parent;
            dy = entity->posY.i.hi - 0x10;
            if (!self->params) {
                dx = entity->posX.i.hi - 0x20;
            } else {
                dx = entity->posX.i.hi + 0x20;
            }
            dx -= self->posX.i.hi;
            dy -= self->posY.i.hi;
            angle = ratan2(dy, dx);
            self->velocityX = (rcos(angle) * FIX(0.875)) >> 12;
            self->velocityY = (rsin(angle) * FIX(0.875)) >> 12;
            dist = SquareRoot0(dx * dx + dy * dy);
            if (dist < 3) {
                self->velocityX = 0;
                self->velocityY = 0;
            }
            entity = self->ext.rbo2Ball.parent;
            if (entity->ext.rbo2Ball.unk8D) {
                self->ext.rbo2Ball.unk8A = 0;
                self->step_s++;
            }
            break;
        case 2:
            entity = &PLAYER;
            dx = entity->posX.i.hi - self->posX.i.hi;
            dy = entity->posY.i.hi - self->posY.i.hi;
            angle = ratan2(dy, dx);
            self->ext.rbo2Ball.angle = angle;
            self->ext.rbo2Ball.speed = FIX(6);
            self->step_s++;
            // fallthrough
        case 3:
            MoveEntity();
            self->rotate -= ROT(22.5);
            if (!(self->rotate & 0xF00)) {
                PlaySfxPositional(SFX_DEATH_SCYTHE_SWISH);
            }
            angle = self->ext.rbo2Ball.angle;
            self->velocityX = (self->ext.rbo2Ball.speed * rcos(angle)) >> 12;
            self->velocityY = (self->ext.rbo2Ball.speed * rsin(angle)) >> 12;
            self->ext.rbo2Ball.speed -= self->ext.rbo2Ball.speed >> 4;
            if (self->ext.rbo2Ball.speed < FIX(0.25)) {
                self->ext.rbo2Ball.timer = 0x20;
                self->step_s++;
            }
            if (!(g_Timer & 3)) {
                entity = AllocEntity(&g_Entities[208], &g_Entities[256]);
                if (entity != NULL) {
                    CreateEntityFromEntity(E_ID(UNK_1A), self, entity);
                    entity->params = self->animCurFrame;
                    entity->facingLeft = self->facingLeft;
                    entity->rotate = self->rotate;
                }
            }
            break;
        case 4:
            self->rotate -= ROT(45);
            self->rotate &= 0xFFF;
            if (!(self->rotate & 0xF00)) {
                PlaySfxPositional(SFX_DEATH_SCYTHE_SWISH);
            }
            if (!--self->ext.rbo2Ball.timer) {
                self->step_s++;
            }
            break;
        case 5:
            MoveEntity();
            func_801CDC80(&self->rotate, 0, 0x40);
            entity = self->ext.rbo2Ball.parent;
            dy = entity->posY.i.hi - 0x10;
            if (!self->params) {
                dx = entity->posX.i.hi - 0x20;
            } else {
                dx = entity->posX.i.hi + 0x20;
            }
            dx -= self->posX.i.hi;
            dy -= self->posY.i.hi;
            angle = ratan2(dy, dx);
            dist = SquareRoot0(dx * dx + dy * dy);
            if (dist > 0x20) {
                angle = LimitAngleChange(0x60, self->ext.rbo2Ball.angle, angle);
            }
            self->velocityX = (rcos(angle) * FIX(3)) >> 12;
            self->velocityY = (rsin(angle) * FIX(3)) >> 12;
            self->ext.rbo2Ball.angle = angle;
            if (dist < 8) {
                self->step_s = 0;
            }
            break;
        }
        break;
    }
}

extern EInit D_us_801804B8;
extern u8 D_us_80180770[];

void func_us_8019D4CC(Entity* self) {
    Entity* entity;
    s32 posX;
    s16 angle;
    s32 posY;
    s32 distance;

    FntPrint("skull_step %x\n", self->step);
    if (g_BossMgrState & 8) {
        entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
        if (entity != NULL) {
            CreateEntityFromEntity(E_EXPLOSION, self, entity);
            entity->params = 1;
        }
        DestroyEntity(self);
        return;
    }
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_801804B8);
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
        self->blendMode = BLEND_ADD | BLEND_TRANSP;
        self->scaleX = self->scaleY = 0;
        // fallthrough
    case 1:
        entity = self->ext.et_8019D4CC.parent;
        self->posX.i.hi = entity->posX.i.hi;
        self->posY.i.hi = entity->posY.i.hi;
        AnimateEntity(D_us_80180770, self);
        self->scaleX += 12;
        if (self->scaleX > 0x100) {
            self->hitboxState = 1;
            self->drawFlags = ENTITY_DEFAULT;
            self->ext.et_8019D4CC.unk80 = 0x80;
            self->ext.et_8019D4CC.unk82 = ROT(90);
            self->step++;
        }
        self->scaleY = self->scaleX;
        if (g_BossMgrState & 4) {
            DestroyEntity(self);
        }
        break;
    case 2:
        AnimateEntity(D_us_80180770, self);
        MoveEntity();
        entity = &PLAYER;
        posX = entity->posX.i.hi;
        posY = entity->posY.i.hi;
        posX -= self->posX.i.hi;
        posY -= self->posY.i.hi;
        angle = ratan2(posY, posX);
        angle =
            LimitAngleChange(ROT(2.8125), self->ext.et_8019D4CC.unk82, angle);
        self->velocityX = (rcos(angle) * FIX(3)) >> 12;
        self->velocityY = (rsin(angle) * FIX(3)) >> 12;
        self->ext.et_8019D4CC.unk82 = angle;
        self->ext.et_8019D4CC.unk80--;
        posX = entity->posX.i.hi - self->posX.i.hi;
        if (self->facingLeft) {
            posX = -posX;
        }
        if (!self->ext.et_8019D4CC.unk80 || posX < 0 ||
            (self->hitFlags & 0x80)) {
            self->step++;
        }
        if (!(g_Timer & 3)) {
            entity = AllocEntity(&g_Entities[208], &g_Entities[256]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1A), self, entity);
                entity->params = self->animCurFrame;
                entity->facingLeft = self->facingLeft;
            }
        }
        if (g_BossMgrState & 4) {
            SetStep(5);
        }
        break;
    case 3:
        AnimateEntity(D_us_80180770, self);
        MoveEntity();
        entity = self->ext.et_8019D4CC.unkA0;
        posX = entity->posX.i.hi;
        posY = entity->posY.i.hi;
        posX -= self->posX.i.hi;
        posY -= self->posY.i.hi;
        angle = ratan2(posY, posX);
        distance = SquareRoot0(posX * posX + posY * posY);
        if (distance > 32) {
            angle = LimitAngleChange(
                ROT(8.4375), self->ext.et_8019D4CC.unk82, angle);
        }
        self->velocityX = (rcos(angle) * FIX(3)) >> 12;
        self->velocityY = (rsin(angle) * FIX(3)) >> 12;
        self->ext.et_8019D4CC.unk82 = angle;
        if (distance < 4) {
            self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
            self->scaleX = self->scaleY = 0x100;
            self->hitboxState = 0;
            self->step++;
        }
        if (!(g_Timer & 3)) {
            entity = AllocEntity(&g_Entities[208], &g_Entities[256]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1A), self, entity);
                entity->params = self->animCurFrame;
                entity->facingLeft = self->facingLeft;
            }
        }
        if (g_BossMgrState & 4) {
            SetStep(5);
        }
        break;
    case 4:
        AnimateEntity(D_us_80180770, self);
        entity = self->ext.et_8019D4CC.unkA0;
        self->posX.i.hi = entity->posX.i.hi;
        self->posY.i.hi = entity->posY.i.hi;
        self->scaleY = self->scaleX -= 16;
        if (!self->scaleX) {
            entity->ext.et_8019C924.unk8C = 1;
            DestroyEntity(self);
            break;
        }
        if (g_BossMgrState & 4) {
            DestroyEntity(self);
        }
        break;
    case 5:
        self->flags |= FLAG_DESTROY_IF_OUT_OF_CAMERA;
        MoveEntity();
        break;
    }
}

extern EInit D_us_801804C4;

void func_us_8019D950(Entity* self) {
    s32 params;
    s32 rotate;

    if (g_BossMgrState & 8) {
        DestroyEntity(self);
        return;
    }
    if (!self->step) {
        InitializeEntity(D_us_801804C4);
        params = self->params;
        rotate = self->rotate;
        self->drawFlags = ENTITY_OPACITY;
        self->blendMode = BLEND_ADD | BLEND_TRANSP;
        self->opacity = 0x60;
        self->animCurFrame = params;
        if (rotate) {
            self->drawFlags |= ENTITY_ROTATE;
        }
    }
    self->opacity -= 8;
    if (!self->opacity) {
        DestroyEntity(self);
    }
}

typedef struct {
    s16 eArrayOffset;
    s16 eArrayParentOffset;
    u16 length;
    u16 animCurFrame;
    u16 zOffset;
    u16 rotate;
} unkStr_092650E0;

extern EInit g_EInitDeath2;
extern unkStr_092650E0 D_us_8018078C[];
extern s32 D_us_80180784;
extern s32 D_us_80180788;
extern EInit D_us_801804E8;
extern s16 D_us_8018081C[];
extern s16 D_us_80180834[];
extern s16 D_us_80180844[];
extern s16 D_us_80180A9C[];
extern unkStr_801CDD80 D_us_801808A4[];
extern unkStr_801CDD80 D_us_801808E4[];
extern unkStr_801CDD80 D_us_8018095C[];
extern unkStr_801CDD80 D_us_801809E4[];
extern unkStr_801CDD80 D_us_80180A34[];
extern unkStr_801CDD80 D_us_80180A84[];
extern unkStr_801CDD80 D_us_80180AB8[];
void func_801CE1E8(s32 step);
void func_801CDF1C(s16* entIndices, unkStr_801CDD80* arg1, s32 arg2);
void polarPlacePartsWithAngvel(s16* entOffsets);
void polarPlacePartsList(s16* offsets);

void func_us_8019DA04(Entity* self) {
    Entity* entity;
    s16* offsets;
    unkStr_092650E0* parts;
    Entity* part;
    s32 i;
    s32 posX;
    s32 angle;
    s32 posY;
    s32 facingLeft;
    s32 index;
    s16 newAngle;
    s32 pad[10];

    if ((self->flags & FLAG_DEAD) && self->step != 6) {
        func_801CE1E8(6);
    }
    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitDeath2);
        self->animCurFrame = 2;
        self->hitboxHeight = 12;
        self->facingLeft = (GetSideToPlayer() & 1) ^ 1;
        for (parts = D_us_8018078C, part = self, i = 0; parts->eArrayOffset;
             parts++, i++) {
            entity = self + parts->eArrayOffset;
            CreateEntityFromCurrentEntity(E_ID(UNK_1C), entity);
            entity->ext.GH_Props.length = parts->length;
            entity->ext.GH_Props.parent = self + parts->eArrayParentOffset;
            entity->ext.GH_Props.unkAC = parts->rotate;
            entity->params = i;
            entity->zPriority = self->zPriority + parts->zOffset;
            entity->parent = self;
            entity->nextPart = part;
            part = entity;
        }
        self->parent = NULL;
        self->nextPart = part;
        polarPlacePartsList(D_us_8018081C);
        self->ext.skullLord.unk84 = ROT(45);
        func_801CE1E8(1);
        // fallthrough
    case 1:
        offsets = D_us_80180844;
        func_801CDF1C(offsets, D_us_801808A4, 0);
        polarPlacePartsWithAngvel(offsets);
        if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
            func_801CE1E8(2);
        }
        break;
    case 2:
        if (!self->step_s) {
            self->ext.GH_Props.timer = ((Random() & 3) << 5) + 0x40;
            self->step_s++;
        }
        MoveEntity();
        facingLeft = (GetSideToPlayer() & 1) ^ 1;
        if (self->facingLeft != facingLeft) {
            if (self->facingLeft) {
                self->posX.i.hi += 12;
            } else {
                self->posX.i.hi -= 12;
            }
            self->facingLeft = facingLeft;
        }
        entity = &PLAYER;
        angle = self->ext.skullLord.unk84;
        posX = entity->posX.i.hi + ((rcos(angle) * 96) >> 12);
        posY = entity->posY.i.hi - ((rsin(angle) * 96) >> 12);
        posX -= self->posX.i.hi;
        posY -= self->posY.i.hi;
        angle = ratan2(posY, posX);
        newAngle =
            _LimitAngleChange(ROT(4.21875), self->ext.skullLord.unk82, angle);
        self->velocityX = (rcos(newAngle) << 16) >> 12;
        self->velocityY = (rsin(newAngle) << 16) >> 12;
        self->ext.skullLord.unk82 = newAngle;
        posX = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
        if (posX > 0x180) {
            self->ext.skullLord.unk84 = ROT(135);
        }
        if (posX < 0x80) {
            self->ext.skullLord.unk84 = ROT(45);
        }
        offsets = D_us_80180834;
        func_801CDF1C(offsets, D_us_801808E4, 0);
        polarPlacePartsWithAngvel(offsets);
        offsets = D_us_80180A9C;
        func_801CDF1C(offsets, D_us_80180AB8, 1);
        polarPlacePartsWithAngvel(offsets);
        polarPlacePartsList(D_us_8018081C);
        if (!self->ext.GH_Props.timer) {
            facingLeft = (GetSideToPlayer() & 1) ^ 1;
            if (facingLeft == self->facingLeft && GetDistanceToPlayerX() > 80) {
                func_801CE1E8(4);
            } else {
                func_801CE1E8(3);
            }
        } else {
            self->ext.GH_Props.timer--;
            if (self->hitFlags & 3) {
                func_801CE1E8(5);
            }
        }
        break;
    case 3:
        if (!self->step_s) {
            self->velocityX = 0;
            self->velocityY = 0;
            self->step_s++;
        }
        MoveEntity();
        self->velocityY -= self->velocityY / 16;
        offsets = D_us_80180834;
        func_801CDF1C(offsets, D_us_8018095C, 0);
        polarPlacePartsWithAngvel(offsets);
        offsets = D_us_80180A9C;
        func_801CDF1C(offsets, D_us_80180AB8, 1);
        polarPlacePartsWithAngvel(offsets);
        polarPlacePartsList(D_us_8018081C);
        index = self->ext.GH_Props.unkB0[0];
        if (index >= 2 && index < 5) {
            D_us_80180788 = 1;
        } else {
            D_us_80180788 = 0;
        }
        if (!self->ext.GH_Props.unkB4[0] && self->ext.GH_Props.unkB0[0] == 2) {
            self->velocityY = FIX(4);
            PlaySfxPositional(SFX_BONE_SWORD_SWISH_A);
        }
        if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
            func_801CE1E8(2);
        }
        break;
    case 4:
        switch (self->step_s) {
        case 0:
            offsets = D_us_80180834;
            func_801CDF1C(offsets, D_us_801809E4, 0);
            polarPlacePartsWithAngvel(offsets);
            if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
                self->step_s++;
            }
            if (!self->ext.GH_Props.unkB4[0] &&
                self->ext.GH_Props.unkB0[0] == 3) {
                D_us_80180784 = 1;
            }
            break;
        case 1:
            if (!D_us_80180784) {
                func_801CE1E8(2);
            }
            break;
        }
        offsets = D_us_80180A9C;
        func_801CDF1C(offsets, D_us_80180AB8, 1);
        polarPlacePartsWithAngvel(offsets);
        polarPlacePartsList(D_us_8018081C);
        break;
    case 5:
        if (!self->step_s) {
            if (GetSideToPlayer() & 1) {
                self->velocityX = FIX(2);
            } else {
                self->velocityX = FIX(-2);
            }
            self->velocityY = 0;
            self->step_s++;
        }
        MoveEntity();
        self->velocityX -= self->velocityX >> 4;
        offsets = D_us_80180834;
        func_801CDF1C(offsets, D_us_80180A34, 0);
        polarPlacePartsWithAngvel(offsets);
        polarPlacePartsList(D_us_8018081C);
        if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
            func_801CE1E8(2);
            facingLeft = (GetSideToPlayer() & 1) ^ 1;
            if (facingLeft == self->facingLeft && GetDistanceToPlayerX() > 80) {
                func_801CE1E8(4);
            } else {
                func_801CE1E8(3);
            }
        }
        break;
    case 6:
        switch (self->step_s) {
        case 0:
            g_BossMgrState |= 0x10;
            self->hitboxState = 0;
            if (GetSideToPlayer() & 1) {
                self->velocityX = FIX(2);
            } else {
                self->velocityX = FIX(-2);
            }
            self->velocityY = 0;
            self->step_s++;
            // fallthrough
        case 1:
            MoveEntity();
            self->velocityX -= self->velocityX >> 4;
            offsets = D_us_80180834;
            func_801CDF1C(offsets, D_us_80180A34, 0);
            polarPlacePartsWithAngvel(offsets);
            polarPlacePartsList(D_us_8018081C);
            if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
                self->step_s++;
            }
            break;
        case 2:
            offsets = D_us_80180844;
            func_801CDF1C(offsets, D_us_80180A84, 0);
            polarPlacePartsWithAngvel(offsets);
            if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
                self->ext.GH_Props.timer = 0x40;
                g_BossMgrState |= 0x20;
                self->velocityX = 0;
                self->step_s++;
            }
            break;
        case 3:
            if (!--self->ext.GH_Props.timer) {
                self->step_s++;
                self->ext.GH_Props.timer = 0x80;
                g_api.PlaySfx(SFX_BOSS_LARGE_FLAMES);
            }
            break;
        case 4:
            entity = AllocEntity(&g_Entities[64], &g_Entities[256]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1F), self, entity);
                entity->params = 1;
                entity->posY.i.hi = 0xF0;
                entity->posX.i.hi += (rand() & 0x1F) - 0x10;
                entity->zPriority =
                    self->zPriority + 8 - (self->ext.GH_Props.timer >> 4);
            }
            if (!--self->ext.GH_Props.timer) {
                self->animCurFrame = 0;
                self->hitboxState = 0;
                g_BossMgrState |= 0x40;
                self->step_s++;
            }
            break;
        case 5:
            break;
        }
        break;
    case 0xFF:
        FntPrint("charal %x\n", self->animCurFrame);
        if (g_pads[1].pressed & PAD_SQUARE) {
            if (self->params) {
                break;
            }
            self->animCurFrame++;
            self->params |= 1;
        } else {
            self->params = 0;
        }
        if (g_pads[1].pressed & PAD_CIRCLE) {
            if (!self->step_s) {
                self->animCurFrame--;
                self->step_s |= 1;
            }
        } else {
            self->step_s = 0;
        }
        break;
    }
    offsets = D_us_8018081C;
    while (*offsets) {
        entity = self + *offsets;
        entity->facingLeft = self->facingLeft;
        entity->ext.GH_Props.unkA8 = 0;
        offsets++;
    }
    posX = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
    posY = self->posY.i.hi + g_Tilemap.scrollY.i.hi;
    if (self->velocityX < 0) {
        if (posX < 0x20) {
            self->posX.i.hi = 0x20 - g_Tilemap.scrollX.i.hi;
        }
    } else if (posX > 0x1E0) {
        self->posX.i.hi = 0x1E0 - g_Tilemap.scrollX.i.hi;
    }
    if (self->velocityY < 0) {
        if (posY < 0x30) {
            self->posY.i.hi = 0x30 - g_Tilemap.scrollY.i.hi;
        }
    } else if (posY > 0xB0) {
        self->posY.i.hi = 0xB0 - g_Tilemap.scrollY.i.hi;
    }
}

void func_us_8019E558(Entity* self) {
    u32 pad[10];
    Entity* entity;
    s16 angle;
    unkStr_092650E0* parts;

    switch (self->step) {
    case 0:
        if (self->params == 3 || self->params == 6) {
            InitializeEntity(D_us_801804E8);
        } else {
            InitializeEntity(g_EInitDeath2);
        }
        parts = &D_us_8018078C[self->params];
        self->animCurFrame = parts->animCurFrame;
        self->drawFlags |= ENTITY_ROTATE;
        // fallthrough
    case 1:
        self->rotate = self->ext.GH_Props.rotate;
        if (g_BossMgrState & 0x10) {
            self->step = 2;
        }
        break;
    case 2:
        self->rotate = self->ext.GH_Props.rotate;
        if (!(Random() & 0x3F)) {
            PlaySfxPositional(SFX_EXPLODE_A);
            entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1F), self, entity);
                entity->params = 0;
                entity->zPriority = self->zPriority + 1;
            }
        }
        if (g_BossMgrState & 0x40) {
            self->animCurFrame = 0;
            self->step = 3;
        }
        break;
    case 3:
        self->animCurFrame = 0;
        self->hitboxState = 0;
        return;
    }
    switch (self->params) {
    case 3:
        switch (self->step_s) {
        case 0:
            self->animCurFrame = 10;
            if (D_us_80180784) {
                entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
                if (entity != NULL) {
                    CreateEntityFromEntity(E_ID(UNK_1D), self, entity);
                    entity->facingLeft = self->facingLeft;
                    entity->ext.et_8019E920.parent = self;
                    self->ext.GH_Props.unk90 = 0;
                    self->step_s++;
                } else {
                    D_us_80180784 = 0;
                }
            }
            break;
        case 1:
            self->animCurFrame = 9;
            if (self->ext.GH_Props.unk90) {
                D_us_80180784 = 0;
                self->step_s = 0;
            }
            break;
        }
        if ((g_BossMgrState & 0x20) && self->animCurFrame == 10) {
            entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1D), self, entity);
                entity->facingLeft = self->facingLeft;
                entity->rotate = self->rotate;
                entity->zPriority = self->zPriority;
                self->animCurFrame = 9;
                self->step_s = 8;
            }
        }
        // fallthrough
    case 6:
        angle = self->rotate;
        self->hitboxOffX = (rsin(angle) * -12) >> 12;
        self->hitboxOffY = (rcos(angle) * 12) >> 12;
        if (D_us_80180788) {
            self->hitboxState = 1;
        } else {
            self->hitboxState = 0;
        }
        if ((g_BossMgrState & 0x20) && self->animCurFrame == 14) {
            entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1D), self, entity);
                entity->facingLeft = self->facingLeft;
                entity->rotate = self->rotate;
                entity->zPriority = self->zPriority;
                self->animCurFrame = 13;
            }
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        self->hitboxState = 0;
        break;
    }
}

void func_us_8019E920(Entity* self) {
    Entity* entity;
    s16 angle;
    s32 posX;
    s32 posY;
    s32 distance;

    if ((g_BossMgrState & 0x10) && self->step != 3) {
        self->hitboxState = 0;
        if (self->step) {
            SetStep(3);
        }
    }
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_801804E8);
        self->animCurFrame = 15;
        self->drawFlags = ENTITY_ROTATE;
        if (self->facingLeft) {
            self->ext.et_8019E920.unk82 = 0;
        } else {
            self->ext.et_8019E920.unk82 = ROT(180);
        }
        self->ext.et_8019E920.unk8C = FIX(8);
        // fallthrough
    case 1:
        MoveEntity();
        self->rotate -= ROT(22.5);
        if (!(g_Timer & 7)) {
            PlaySfxPositional(SFX_BONE_SWORD_SWISH_C);
        }
        entity = &PLAYER;
        posX = entity->posX.i.hi;
        posY = entity->posY.i.hi;
        posX -= self->posX.i.hi;
        posY -= self->posY.i.hi;
        angle = ratan2(posY, posX);
        angle =
            LimitAngleChange(ROT(1.40625), self->ext.et_8019E920.unk82, angle);
        self->velocityX = (self->ext.et_8019E920.unk8C * rcos(angle)) >> 12;
        self->velocityY = (self->ext.et_8019E920.unk8C * rsin(angle)) >> 12;
        angle = self->ext.et_8019E920.unk82;
        if (!(g_Timer & 3)) {
            entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1E), self, entity);
                entity->params = self->animCurFrame;
                entity->facingLeft = self->facingLeft;
                entity->rotate = self->rotate;
            }
        }
        self->ext.et_8019E920.unk8C -= self->ext.et_8019E920.unk8C >> 4;
        if (self->ext.et_8019E920.unk8C < FIX(0.25)) {
            self->ext.et_8019E920.unk80 = 0x20;
            self->step++;
        }
        break;
    case 2:
        MoveEntity();
        self->rotate -= ROT(22.5);
        if (!(g_Timer & 7)) {
            PlaySfxPositional(SFX_BONE_SWORD_SWISH_C);
        }
        entity = self->ext.et_8019E920.parent;
        posY = entity->posY.i.hi;
        posX = entity->posX.i.hi;
        posX -= self->posX.i.hi;
        posY -= self->posY.i.hi;
        angle = ratan2(posY, posX);
        distance = SquareRoot0(posX * posX + posY * posY);
        if (distance > 32) {
            angle = LimitAngleChange(
                ROT(8.4375), self->ext.et_8019E920.unk82, angle);
        } else {
            angle = LimitAngleChange(
                ROT(4.21875), self->ext.et_8019E920.unk82, angle);
        }
        self->velocityX = (rcos(angle) << 18) >> 12;
        self->velocityY = (rsin(angle) << 18) >> 12;
        self->ext.et_8019E920.unk82 = angle;
        if (distance < 8) {
            PlaySfxPositional(SFX_SWITCH_CLICK);
            entity->ext.GH_Props.unk90 = 1;
            DestroyEntity(self);
        }
        break;
    case 3:
        switch (self->step_s) {
        case 0:
            self->hitboxState = 0;
            self->velocityX = 0;
            self->velocityY = 0;
            self->flags |= FLAG_DESTROY_IF_OUT_OF_CAMERA;
            self->step_s++;
            // fallthrough
        case 1:
            MoveEntity();
            self->velocityY += FIX(0.25);
            self->rotate -= ROT(11.25);
            break;
        }
        break;
    }
}

extern EInit D_us_801804DC;

void func_us_8019ECCC(Entity* self) {
    s32 params;
    s32 rotate;

    if (g_BossMgrState & 0x10) {
        DestroyEntity(self);
        return;
    }
    if (!self->step) {
        InitializeEntity(D_us_801804DC);
        params = self->params;
        rotate = self->rotate;
        self->drawFlags = ENTITY_OPACITY;
        self->blendMode = BLEND_ADD | BLEND_TRANSP;
        self->opacity = 0x60;
        self->animCurFrame = params;
        if (rotate) {
            self->drawFlags |= ENTITY_ROTATE;
        }
    }
    self->opacity -= 8;
    if (!self->opacity) {
        DestroyEntity(self);
    }
}

// variant of polarPlacePart (src/st/giantbro_helpers.h)
void func_us_8019ED80(Entity* self) {
    s16 angle = self->ext.GH_Props.rotate;
    Entity* src;

    angle += self->ext.GH_Props.unkAC;
    if (g_CurrentEntity->facingLeft) {
        angle = -angle;
    }

    src = self->ext.GH_Props.parent;
    self->posX.val = src->posX.val;
    self->posY.val = src->posY.val;
    self->posX.val -= self->ext.GH_Props.length * rsin(angle) * 16;
    self->posY.val += self->ext.GH_Props.length * rcos(angle) * 16;
    self->ext.GH_Props.unkA8 |= 1;
}

void polarPlacePartsWithAngvel(s16* entOffsets) {
    Entity* ent;

    while (*entOffsets) {
        if (*entOffsets != 0xFF) {
            ent = g_CurrentEntity + *entOffsets;
            ent->ext.GH_Props.rotate += ent->ext.GH_Props.rotVel;
            func_us_8019ED80(ent);
        }
        entOffsets++;
    }
}

void func_801CDD00(Entity* entity, s16 arg1, s16 arg2) {
    s16 temp_t0 = arg1 - entity->ext.GH_Props.rotate;

    if (temp_t0 > 0x800) {
        temp_t0 = temp_t0 - 0x1000;
    }

    if (temp_t0 < -0x800) {
        temp_t0 = temp_t0 + 0x1000;
    }

    temp_t0 = temp_t0 / arg2;
    entity->ext.GH_Props.rotVel = temp_t0;
    entity->ext.GH_Props.unkA4 = arg1;
}

void func_801CDD80(s16* entOffsets, unkStr_801CDD80* arg1) {
    Entity* var_s1;
    s16* ptr = arg1->unk4;

    while (*entOffsets) {
        if (*entOffsets != 0xFF) {
            var_s1 = g_CurrentEntity + *entOffsets;
            func_801CDD00(var_s1, *ptr, arg1->unk0);
        }
        ptr++;
        entOffsets++;
    }
}

void func_801CDF1C(s16 entIndices[], unkStr_801CDD80* arg1, s32 arg2) {

    arg1 += (u16)g_CurrentEntity->ext.GH_Props.unkB0[arg2];

    if (!g_CurrentEntity->ext.GH_Props.unkB4[arg2]) {
        func_801CDD80(entIndices, arg1);
        g_CurrentEntity->ext.GH_Props.unkB4[arg2] = arg1->unk0;
    }
    if (!--g_CurrentEntity->ext.GH_Props.unkB4[arg2]) {
        arg1++;
        if (!arg1->unk0) {
            g_CurrentEntity->ext.GH_Props.unkB0[arg2] = 0;
        } else {
            ++g_CurrentEntity->ext.GH_Props.unkB0[arg2];
        }
    }
}

void func_801CE1E8(s32 step) {
    s32 i;

    g_CurrentEntity->step = step;
    g_CurrentEntity->step_s = 0;
    g_CurrentEntity->pose = 0;
    g_CurrentEntity->poseTimer = 0;
    for (i = 0; i < 4; i++) {
        g_CurrentEntity->ext.GH_Props.unkB0[i] = 0;
        g_CurrentEntity->ext.GH_Props.unkB4[i] = 0;
    }
}

void func_801CE228() {
    s32 i;

    for (i = 0; i < 4; i++) {
        g_CurrentEntity->ext.GH_Props.unkB0[i] = 0;
        g_CurrentEntity->ext.GH_Props.unkB4[i] = 0;
    }
}

void polarPlacePartsList(s16* offsets) {
    Entity* entity;

    while (*offsets) {
        entity = g_CurrentEntity + *offsets;
        if (!entity->ext.GH_Props.unkA8) {
            func_us_8019ED80(entity);
        }
        offsets++;
    }
}

// decompiled in src/boss/bo1/e_explosion_flame.c
static void func_us_8019D260_from_rcen(void) {
    s32 i;
    u8 variant;
    s16 angle;
    Entity* newEntity;

    variant = Random() & 0x3;
    angle = ((Random() & 0xF) << 8) - 0x800;

    for (i = 0; i < 6; i++) {
        newEntity = AllocEntity(&g_Entities[224], &g_Entities[256]);
        if (newEntity != NULL) {
            CreateEntityFromEntity(E_UNK_1F, g_CurrentEntity, newEntity);
            newEntity->ext.et_8019D330.unk89 = 6 - i;
            newEntity->ext.et_8019D330.unk88 = variant;
            newEntity->params = 2;
            newEntity->ext.et_8019D330.unk84 = angle;
            newEntity->zPriority = g_CurrentEntity->zPriority + 1;
        }
    }
}

typedef struct {
    u16 animSet;
    u16 unk5A;
    u16 palette;
    u16 blendMode;
    AnimateEntityFrame* anim;
} EInitUnk22;

extern EInitUnk22 D_us_80180B44[];
extern EInit g_EInitParticle;

void func_us_8019F260(Entity* self) {
    EInitUnk22* initEntry;
    Entity* newEntity;
    s32 params;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitParticle);
        params = self->params & 0xF;
        initEntry = &D_us_80180B44[params];
        self->palette = initEntry->palette + PAL_EXPLOSION_FLAME;
        self->blendMode = initEntry->blendMode;
        self->animSet = initEntry->animSet;
        self->unk5A = initEntry->unk5A;
        self->ext.et_801A518C.anim = initEntry->anim;
        self->step = params + 1;
        if (self->params & 0xFF00) {
            self->zPriority = (self->params & 0xFF00) >> 8;
        }
        if (self->params & 0xF0) {
            self->palette = PAL_FLAG(PAL_UNK_19F);
            self->blendMode = BLEND_TRANSP;
            self->facingLeft = 1;
        }
        break;
    case 1:
        if (!self->step_s) {
            self->velocityY = FIX(-0.25);
            self->step_s++;
        }
        MoveEntity();
        if (!AnimateEntity(self->ext.et_801A518C.anim, self)) {
            DestroyEntity(self);
        }
        break;
    case 2:
        if (!self->step_s) {
            self->drawFlags = ENTITY_OPACITY;
            self->opacity = 0x60;
            self->facingLeft = Random() & 1;
            self->velocityX = (Random() << 8) - FIX(0.5);
            self->velocityY = FIX(-2.5);
            self->ext.et_801A518C.acceleration = -(Random() << 4) - FIX(0.0625);
            self->step_s++;
        }
        MoveEntity();
        self->velocityY += (s32)self->ext.et_801A518C.acceleration;
        self->opacity += 0xFF;
        if (self->pose == 8 && !self->poseTimer) {
            newEntity = AllocEntity(&g_Entities[64], &g_Entities[256]);
            if (newEntity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1F), self, newEntity);
                newEntity->params = 1;
                newEntity->zPriority = self->zPriority - 1;
            }
        }
        if (!AnimateEntity(self->ext.et_801A518C.anim, self)) {
            DestroyEntity(self);
        }
        break;
    }
}

extern EInit g_EInitInteractable;
extern s32 g_BossMgrState;
extern u32 g_CutsceneFlags;

void EntityBossFightManager(Entity* self) {
    Entity* entity;
    u32 posX;
    s32 posY;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitInteractable);
        self->flags |= FLAG_UNK_10000;
        // fallthrough

    case 1:
        posX = PLAYER.posX.i.hi + g_Tilemap.scrollX.i.hi;
        if ((posX - 0x41) < 0x17F) {
            g_BossMgrState |= BOSS_MGR_ROOM_ENTERED;
            self->step++;
        }
        break;

    case 2:
        if (g_CastleFlags[DEATH_FIGHT_CS] ||
            (g_PlayableCharacter != PLAYER_ALUCARD) ||
            (g_DemoMode != Demo_None)) {
            posX = PLAYER.posX.i.hi + g_Tilemap.scrollX.i.hi;
            if ((posX - 0x81) >= 0xFF) {
                break;
            }
        } else if (!(g_CutsceneFlags & 2)) {
            break;
        }
        g_api.TimeAttackController(
            TIMEATTACK_EVENT_DEATH_DEFEAT, TIMEATTACK_SET_VISITED);
        stopMusicFlag = true;
        currentMusicId = MU_DEATH_BALLAD;
        g_BossMgrState |= BOSS_MGR_DEATH_FIGHT_ON;
        self->step++;
        break;

    case 3:
        if (g_api.func_80131F68() == false) {
            stopMusicFlag = false;
            g_api.PlaySfx(currentMusicId);
            self->step++;
        }
        // fallthrough

    case 4:
        if (g_BossMgrState & BOSS_MGR_DEATH_DEFEAT) {
            g_api.TimeAttackController(
                TIMEATTACK_EVENT_DEATH_DEFEAT, TIMEATTACK_SET_RECORD);
            g_api.PlaySfx(SET_UNK_90);
            currentMusicId = MU_ABANDONED_PIT;
            self->step++;
        }
        break;

    case 5:
        if (g_BossMgrState & BOSS_MGR_DEATH_REWARD_READY) {
            self->step++;
        }
        break;

    case 6:
        posX = 0x100 - g_Tilemap.scrollX.i.hi;
        posY = 0x80 - g_Tilemap.scrollY.i.hi;
        entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
        if (entity != NULL) {
            CreateEntityFromEntity(E_LIFE_UP_SPAWN, self, entity);
            entity->posX.i.hi = posX;
            entity->posY.i.hi = posY;
            entity->params = 0x15;
            stopMusicFlag = true;
            currentMusicId = MU_ABANDONED_PIT;
            g_BossMgrState |= BOSS_MGR_DEATH_REWARD_SPAWNED;
            self->step++;
        }
        break;

    case 7:
        if (g_api.func_80131F68() == false) {
            stopMusicFlag = false;
            g_api.PlaySfx(currentMusicId);
            self->step++;
        }
        break;
    }

    FntPrint("set_step %x\n", self->step);
    FntPrint("boss_flag %x\n", g_BossMgrState);
}

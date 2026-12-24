// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo7.h"

extern EInit g_EInitParticle;
extern EInit g_EInitInteractable;
extern EInit g_EInitCerberos;
extern EInit D_us_8018046C;
extern EInit D_us_80180478;
extern s16 D_us_801806D8[];
extern u16 D_us_801806E8[];
extern Point16 D_us_801806F0[];
extern u8 D_us_801806FC[];
extern u8 D_us_80180708[];
extern u8 D_us_8018071C[];
extern u8 D_us_8018072C[];
extern u8 D_us_8018073C[];
extern u8 D_us_80180748[];
extern u8 D_us_80180754[];
extern u8 D_us_80180760[];
extern u8 D_us_8018076C[];
extern u8 D_us_80180778[];
extern u8 D_us_80180788[];
extern u8* D_us_801807BC[];
extern u8 D_us_801807C8[];
extern s8 D_us_801807E4[][4];
extern u8 D_us_8018081C[];
extern s32 D_us_80180848;
extern EntityConfig D_us_801808A4[];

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
        self->rotate = -0x280;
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

void func_us_80195C50(Entity* self) {
    RECT clipRect;
    DRAWENV drawEnv;
    Primitive* prim;
    Entity* entity;
    s32 primIndex;
    s32 i;
    s32 x;
    s32 y;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitInteractable);
        self->flags |= FLAG_UNK_10000;
        primIndex = g_api.AllocPrimitives(PRIM_GT4, 7);
        if (primIndex == -1) {
            self->step = 0;
            return;
        }
        prim = &g_PrimBuf[primIndex];
        self->primIndex = primIndex;
        self->flags |= FLAG_HAS_PRIMS;
        if (!g_api.func_800EDB08((POLY_GT4*)prim)) {
            goto fail;
        }
        prim->type = PRIM_ENV;
        prim->drawMode = DRAW_HIDE;
        prim = prim->next;
        g_api.func_800EDB08((POLY_GT4*)prim);
        if (!prim) {
        fail:
            g_api.FreePrimitives(primIndex);
            self->step = 0;
            self->flags &= ~FLAG_HAS_PRIMS;
            return;
        }
        prim->type = PRIM_ENV;
        prim->drawMode = DRAW_HIDE;
        prim = prim->next;

        self->ext.prim = prim;
        prim->type = PRIM_G4;
        prim->r0 = prim->g0 = prim->b0 = 0;
        LOW(prim->r1) = LOW(prim->r0);
        prim->x1 = prim->x3 = 0x42;
        prim->y2 = prim->y3 = 0xB0;
        prim->r2 = 0xFF;
        prim->g2 = prim->b2 = 0;
        LOW(prim->r3) = LOW(prim->r2);
        prim->x0 = prim->x2 = 0;
        prim->y0 = prim->y1 = 0;
        prim->priority = 0xF;
        prim->drawMode = DRAW_DEFAULT;
        prim = prim->next;

        for (i = 0; i < 4; i++) {
            prim->tpage = 0x110;
            if (i & 1) {
                prim->u0 = prim->u2 = 0x3F;
                prim->u1 = prim->u3 = 0;
            } else {
                prim->u0 = prim->u2 = 0;
                prim->u1 = prim->u3 = 0x3F;
            }
            prim->x0 = prim->x2 = i * 0x40;
            prim->v0 = prim->v1 = 0x10;
            prim->v2 = prim->v3 = 0xF0;
            prim->x1 = prim->x3 = i * 0x40 + 0x40;
            prim->y0 = prim->y1 = 0x10;
            prim->y2 = prim->y3 = 0xF0;
            prim->priority = 0x13;
            prim->drawMode = DRAW_DEFAULT;
            prim = prim->next;
        }
        g_api.PlaySfx(SFX_BOSS_LARGE_FLAMES);
        // fallthrough
    case 1:
        x = PLAYER.posX.i.hi + g_Tilemap.scrollX.i.hi;
        if (x > 0x40 && x < 0x1C0) {
            D_us_80180848 |= 1;
            self->step++;
        }
        if (!(g_Timer % 0x5F)) {
            g_api.PlaySfx(SFX_BOSS_LARGE_FLAMES);
        }
        break;

    case 2:
        if (!(g_Timer % 0x5F)) {
            g_api.PlaySfx(SFX_BOSS_LARGE_FLAMES);
        }
        x = PLAYER.posX.i.hi + g_Tilemap.scrollX.i.hi;
        if (x > 0x80 && x < 0x180) {
            g_api.TimeAttackController(
                TIMEATTACK_EVENT_CERBERUS_DEFEAT, TIMEATTACK_SET_VISITED);
            stopMusicFlag = true;
            currentMusicId = MU_FESTIVAL_OF_SERVANTS;
            D_us_80180848 |= 2;
            self->step++;
        }
        break;

    case 3:
        if (g_api.func_80131F68() == false) {
            stopMusicFlag = false;
            g_api.PlaySfx(currentMusicId);
            self->step++;
        }
        // fallthrough
    case 4:
        if (D_us_80180848 & 4) {
            g_api.TimeAttackController(
                TIMEATTACK_EVENT_CERBERUS_DEFEAT, TIMEATTACK_SET_RECORD);
            g_api.PlaySfx(SET_UNK_90);
            currentMusicId = MU_ABANDONED_PIT;
            self->step++;
        }
        break;

    case 5:
        if (D_us_80180848 & 8) {
            self->step++;
        }
        break;

    case 6:
        x = 0x100 - g_Tilemap.scrollX.i.hi;
        y = 0x80 - g_Tilemap.scrollY.i.hi;
        entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
        if (entity != NULL) {
            CreateEntityFromEntity(E_LIFE_UP_SPAWN, self, entity);
            entity->posX.i.hi = x;
            entity->posY.i.hi = y;
            entity->params = 5;
            stopMusicFlag = true;
            currentMusicId = MU_ABANDONED_PIT;
            D_us_80180848 |= 0x10;
            self->step++;
        }
        // fallthrough
    case 7:
        if (g_api.func_80131F68() == false) {
            stopMusicFlag = false;
            g_api.PlaySfx(currentMusicId);
            self->step++;
        }
        break;
    }

    prim = &g_PrimBuf[self->primIndex];
    drawEnv = g_CurrentBuffer->draw;
    drawEnv.isbg = 1;
    drawEnv.r0 = 0;
    drawEnv.g0 = 0;
    drawEnv.b0 = 0;
    clipRect.x = 0;
    clipRect.y = 0x100;
    clipRect.w = 0x7F;
    clipRect.h = 0xFF;
    drawEnv.clip = clipRect;
    drawEnv.ofs[0] = 0;
    drawEnv.ofs[1] = 0x100;
    SetDrawEnv(PRIM_DR_ENV(prim), &drawEnv);
    prim->priority = 0xE;
    prim->drawMode = DRAW_DEFAULT;
    prim = prim->next;
    prim->priority = 0x11;
    prim->drawMode = DRAW_UNK_800;

    prim = self->ext.prim;
    self->rotate += 0x100;
    if (D_us_80180848 & 4) {
        PrimDecreaseBrightness(prim, 4);
    } else {
        prim->g2 = abs((rcos(self->rotate) << 7) >> 12);
        LOW(prim->r3) = LOW(prim->r2);
    }

    if (!(D_us_80180848 & 4) && !(g_Timer & 3)) {
        entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
        if (entity != NULL) {
            CreateEntityFromCurrentEntity(E_UNK_20, entity);
            entity->posX.i.hi = (Random() & 0x3F) + 0xA;
            entity->posY.i.hi = 0xB0;
            entity->zPriority = 0x10;
            entity->params = 0;
        }
    }
}

void func_us_801963D8(Entity* self) {
    s32 params;
    EntityConfig* obj;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitParticle);
        params = self->params & 0xF;
        obj = &D_us_801808A4[params];
        self->palette = obj->palette + 0x2E0;
        self->blendMode = obj->blendMode;
        self->animSet = obj->animSet;
        self->unk5A = obj->unk5A;
        self->ext.e_80192998.anim = obj->animData;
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
            self->drawFlags = ENTITY_OPACITY;
            self->opacity = 0x50;
            self->flags &= ~FLAG_POS_CAMERA_LOCKED;
            self->facingLeft = Random() & 1;
            self->velocityX = (Random() << 8) - FIX(0.5);
            self->velocityY = FIX(-1.5);
            self->ext.e_80192998.accelY = -(Random() * 16) - FIX(1.0 / 16.0);
            self->step_s++;
        }
        MoveEntity();
        self->velocityY += self->ext.e_80192998.accelY;
        self->opacity -= 1;
        if (!AnimateEntity(self->ext.e_80192998.anim, self)) {
            DestroyEntity(self);
        }
        break;

    case 2:
        if (!self->step_s) {
            self->velocityY = FIX(-0.25);
            self->step_s++;
        }
        MoveEntity();
        if (!AnimateEntity(self->ext.e_80192998.anim, self)) {
            DestroyEntity(self);
        }
        break;

    case 3:
        if (!self->step_s) {
            self->drawFlags = ENTITY_OPACITY;
            self->opacity = 0xC0;
            self->facingLeft = Random() & 1;
            self->velocityX = (Random() << 8) - FIX(0.5);
            self->velocityY = FIX(-0.75);
            self->ext.e_80192998.accelY = -(Random() * 16) - FIX(0.25);
            self->step_s++;
        }
        MoveEntity();
        self->velocityY += self->ext.e_80192998.accelY;
        self->opacity -= 1;
        if (!AnimateEntity(self->ext.e_80192998.anim, self)) {
            DestroyEntity(self);
        }
        break;
    }
}

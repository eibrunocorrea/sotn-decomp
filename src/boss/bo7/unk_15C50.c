// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo7.h"

extern EInit g_EInitParticle;
extern EInit g_EInitInteractable;

s32 D_us_80180848 = 0;

// clang-format off
static u8 D_us_8018084C[] = {3, 1, 3, 2, 3, 3, 3, 4, 3, 5, 3, 6, 3, 7, 3, 8, 3, 9, 3, 10, 3, 11, 3, 12, 3, 13, 0xFF, 0};
// unused
static u8 D_us_80180868[] = {3, 1, 3, 2, 3, 3, 3, 4, 3, 5, 3, 6, 3, 7, 3, 8, 3, 9, 3, 10, 3, 11, 3, 12, 3, 13, 0, 0};
static u8 D_us_80180884[] = {2, 1, 2, 2, 2, 3, 2, 4, 2, 5, 2, 6, 2, 7, 2, 8, 2, 9, 2, 10, 2, 11, 2, 12, 2, 13, 2, 14, 0, 0};
static EntityConfig D_us_801808A4[] = {
    {ANIMSET_OVL(4), 0x50, 1, BLEND_TRANSP | BLEND_ADD, D_us_8018084C},
    {ANIMSET_OVL(3), 0x53, 3, BLEND_TRANSP | BLEND_ADD, D_us_80180884},
    {ANIMSET_OVL(4), 0x50, 3, BLEND_TRANSP | BLEND_ADD, D_us_8018084C},
};
// clang-format on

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
    self->rotate += ROT(22.5);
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

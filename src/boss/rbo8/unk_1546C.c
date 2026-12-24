// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rbo8.h"

extern EInit g_EInitBreakable;

static u8 anim_1[] = {4, 1, 4, 2, 0};
static u8 anim_2[] = {4, 7, 4, 8, 4, 9, 0};
static u8 anim_3[] = {4, 29, 4, 30, 4, 31, 0};
static u8 anim_4[] = {4, 1, 4, 2, 0};
static u8 anim_5[] = {4, 1, 4, 2, 0};
static u8 anim_6[] = {4, 1, 4, 2, 0};
static u8 anim_7[] = {4, 1, 4, 2, 0};
static u8 anim_8[] = {4, 1, 4, 2, 0};
static u8 anim_9[] = {4, 1, 4, 2, 0};
static u8* g_eBreakableAnimations[] = {
    anim_1, anim_2, anim_3, anim_4, anim_5, anim_6, anim_7, anim_8};
static u8 g_eBreakableHitboxes[] = {8, 8, 8, 8, 8, 8, 8, 8};
static u8 g_eBreakableExplosionTypes[] = {0, 0, 0, 0, 0, 0, 0, 0};
static u16 g_eBreakableAnimSets[] = {
    ANIMSET_DRA(3), ANIMSET_OVL(1), ANIMSET_OVL(1), ANIMSET_DRA(3),
    ANIMSET_DRA(3), ANIMSET_DRA(3), ANIMSET_DRA(3), ANIMSET_DRA(3)};
static u8 g_eBreakableBlendModes[] = {
    BLEND_SUB | BLEND_ADD | BLEND_TRANSP,
    BLEND_ADD | BLEND_TRANSP,
    BLEND_ADD | BLEND_TRANSP,
    BLEND_ADD | BLEND_TRANSP,
    BLEND_ADD | BLEND_TRANSP,
    BLEND_ADD | BLEND_TRANSP,
    BLEND_ADD | BLEND_TRANSP,
    BLEND_ADD | BLEND_TRANSP};
static u8 unused[] = {0, 0, 0, 0, 0, 0, 0, 0};

void EntityBreakable(Entity* self) {
    Entity* entity;
    u16 breakableType;

    breakableType = self->params >> 12;
    if (self->step) {
        AnimateEntity(g_eBreakableAnimations[breakableType], self);
        if (self->hitParams) {
            g_api.PlaySfx(SFX_CANDLE_HIT);
            entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
            if (entity != NULL) {
                CreateEntityFromCurrentEntity(E_EXPLOSION, entity);
                entity->params = g_eBreakableExplosionTypes[breakableType];
            }
            ReplaceBreakableWithItemDrop(self);
        }
    } else {
        InitializeEntity(g_EInitBreakable);
        self->zPriority = g_unkGraphicsStruct.g_zEntityCenter - 20;
        self->blendMode = g_eBreakableBlendModes[breakableType];
        self->hitboxHeight = g_eBreakableHitboxes[breakableType];
        self->animSet = g_eBreakableAnimSets[breakableType];
    }
}

#include "func_us_801955a0.h"

s32 func_us_801955F8(Entity* self, s32 facing) {
    Collider collider; // unused
    s32 x;
    s32 ret;

    x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
    ret = 0;
    if (facing) {
        x += 0x50;
    } else {
        x -= 0x50;
    }
    if (x < 0x30 || x > 0x1F0) {
        ret |= 2;
    }
    return ret;
}

void func_801CE1E8(s32 step) {
    s32 i;

    g_CurrentEntity->step = (u16)step;
    g_CurrentEntity->step_s = 0;
    g_CurrentEntity->pose = 0;
    g_CurrentEntity->poseTimer = 0;
    for (i = 0; i < 4; i++) {
        g_CurrentEntity->ext.GH_Props.unkB0[i] = 0;
        g_CurrentEntity->ext.GH_Props.unkB4[i] = 0;
    }
}

void func_801CE228(void) {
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
            polarPlacePart(entity);
        }
        offsets++;
    }
}

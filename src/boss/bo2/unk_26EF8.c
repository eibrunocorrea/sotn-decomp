// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo2.h"

extern EInit g_EInitSpawner;
extern EInit g_EInitCommon;
extern u32 g_CutsceneFlags;
extern s32 g_SkipCutscene;
extern AnimateEntityFrame D_us_80180C28[];
extern AnimateEntityFrame D_us_80180C30[];
extern AnimateEntityFrame D_us_80180C50[];

INCLUDE_ASM("boss/bo2/nonmatchings/unk_26EF8", func_us_801A6EF8);

// Actor shown during the intro cutscene
void func_us_801A7340(Entity* self) {
    if (g_SkipCutscene && self->step >= 3 && self->step < 6) {
        SetStep(6);
    }

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitCommon);
        self->animSet = ANIMSET_OVL(5);
        self->animCurFrame = 1;
        self->unk5A = 0x5A;
        self->palette = 0x22A;
        self->drawFlags = ENTITY_OPACITY;
        self->opacity = 0;
        break;
    case 1:
        if (g_CutsceneFlags & 0x80) {
            SetStep(2);
        }
        break;
    case 2:
        if (self->opacity < 0x80) {
            self->opacity++;
        }
        AnimateEntity(D_us_80180C28, self);
        if (g_CutsceneFlags & 4) {
            self->animCurFrame = 1;
            SetStep(3);
        }
        break;
    case 3:
        if (g_CutsceneFlags & 8) {
            SetStep(4);
        }
        break;
    case 4:
        AnimateEntity(D_us_80180C30, self);
        if (g_CutsceneFlags & 0x20) {
            SetStep(5);
        }
        break;
    case 5:
        AnimateEntity(D_us_80180C50, self);
        if (g_CutsceneFlags & 0x100) {
            self->animCurFrame = 1;
            SetStep(6);
        }
        break;
    case 6:
        AnimateEntity(D_us_80180C28, self);
        if (self->opacity > 8) {
            self->opacity--;
        } else {
            self->step = 7;
            self->palette = 0x15F;
            self->blendMode = BLEND_SUB | BLEND_TRANSP;
            self->opacity = 0x60;
        }
        break;
    case 7:
        AnimateEntity(D_us_80180C28, self);
        if (self->opacity) {
            self->opacity += 0xFE;
        } else {
            DestroyEntity(self);
        }
        break;
    }
}

// Debug spawner: the second controller triggers the cutscene
void func_us_801A75B4(Entity* self) {
    Entity* entity;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitSpawner);
        break;
    case 1:
        if (g_pads[1].tapped & PAD_TRIANGLE) {
            entity = &g_Entities[200];
            CreateEntityFromCurrentEntity(E_CUTSCENE_DIALOGUE, entity);
            entity->params = 1;
            entity = &g_Entities[96];
            CreateEntityFromCurrentEntity(E_UNK_26, entity);
            entity->params = 1;
            self->step++;
        }
        break;
    }
}

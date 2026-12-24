// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rbo1.h"

extern EInit g_EInitParticle;

static u8 anim_1[] = {
    3, 1, 3, 2, 3, 3,  3, 4,  3, 5,  3, 6,  3,    7,
    3, 8, 3, 9, 3, 10, 3, 11, 3, 12, 3, 13, 0xFF, 0,
};
static u8 anim_2[] = {
    2, 1, 2, 2, 2,  3, 2,  4, 2,  5, 2,  6, 2,  7,    2,
    8, 2, 9, 2, 10, 2, 11, 2, 12, 2, 13, 2, 14, 0xFF, 0,
};
static u8 anim_3[] = {
    3, 1, 3, 2, 3, 3,  3, 4,  3, 5,  3, 6,  3,    7,
    3, 8, 3, 9, 3, 10, 3, 11, 3, 12, 3, 13, 0xFF, 0,
};

static EntityConfig D_us_8018094C[] = {
    {ANIMSET_DRA(14), 0x79, PAL_NONE, BLEND_TRANSP | BLEND_ADD, anim_1},
    {ANIMSET_OVL(4), 0x54, PAL_NONE, BLEND_NO, anim_2},
    {ANIMSET_OVL(4), 0x54, 0x0003, BLEND_TRANSP | BLEND_ADD, anim_2},
    {ANIMSET_OVL(5), 0x55, 0x0003, BLEND_TRANSP | BLEND_ADD, anim_3},
    {ANIMSET_OVL(5), 0x55, 0x0003, BLEND_TRANSP | BLEND_ADD, anim_3},
};

// opaque explosion puff, variant of src/st/e_explosion_puff_opaque.h
void func_us_801947E4(Entity* self) {
    EntityConfig* obj;
    s16 rotate;
    s32 params;
    s32 speed;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitParticle);
        params = self->params & 0xF;
        obj = &D_us_8018094C[params];
        self->palette = obj->palette + PAL_PUFF_OPAQUE_OFFSET;
        self->blendMode = obj->blendMode;
        self->animSet = obj->animSet;
        self->unk5A = obj->unk5A;
        self->ext.opaquePuff.anim = obj->animData;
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
        MoveEntity();
        self->velocityY = FIX(-1);
        if (AnimateEntity(self->ext.opaquePuff.anim, self) == 0) {
            DestroyEntity(self);
        }
        break;

    case 2:
        if (AnimateEntity(self->ext.opaquePuff.anim, self) == 0) {
            DestroyEntity(self);
        }
        break;

    case 3:
        if (!self->step_s) {
            self->drawFlags |= ENTITY_ROTATE;
            switch (self->ext.opaquePuff.puffStyle) {
            case 1:
                if (self->ext.opaquePuff.speed > 3) {
                    self->ext.opaquePuff.speed -= 3;
                    self->ext.opaquePuff.angle =
                        self->ext.opaquePuff.angle - ROT(180);
                }
                break;

            case 2:
                self->ext.opaquePuff.angle +=
                    (self->ext.opaquePuff.speed * 0xC0);
                break;
            }
            self->ext.opaquePuff.angle &= 0xFFF;
            self->rotate = self->ext.opaquePuff.angle;
            speed = self->ext.opaquePuff.speed * 0x140 / 28;
            self->velocityX = speed * rsin(self->ext.opaquePuff.angle);
            self->velocityY = -(speed * rcos(self->ext.opaquePuff.angle));
            self->step_s++;
        }

        if (self->pose > 12) {
            self->velocityX -= self->velocityX / 4;
            self->velocityY -= self->velocityY / 4;
        }
        MoveEntity();
        if (AnimateEntity(self->ext.opaquePuff.anim, self) == 0) {
            DestroyEntity(self);
        }
        break;

    case 4:
        if (!self->step_s) {
            self->drawFlags = ENTITY_OPACITY | ENTITY_ROTATE;
            self->opacity = 0x80;
            self->facingLeft = Random() & 1;
            rotate = self->rotate;
            if (self->facingLeft) {
                rotate = -rotate;
            }
            self->velocityX = rsin(rotate) * 0x28;
            self->velocityY = rcos(rotate) * -0x28;
            self->ext.opaquePuff.unk8C = Random() * 0x10 + 0x1000;
            self->step_s++;
        }
        MoveEntity();
        rotate = self->rotate;
        self->opacity -= 1;
        if (self->facingLeft) {
            rotate = -rotate;
        }
        self->velocityX += self->ext.opaquePuff.unk8C * rsin(rotate) >> 0xC;
        self->velocityY += -self->ext.opaquePuff.unk8C * rcos(rotate) >> 0xC;
        if (AnimateEntity(self->ext.opaquePuff.anim, self) == 0) {
            DestroyEntity(self);
        }
        break;

    case 5:
        if (!self->step_s) {
            self->drawFlags = ENTITY_OPACITY;
            self->opacity = 0x80;
            self->facingLeft = Random() & 1;
            self->velocityX = (Random() << 9) + FIX(-1);
            self->velocityY = FIX(-2.5);
            self->ext.opaquePuff.accelY = -(Random() * 0x10) - 0x1000;
            self->step_s++;
        }
        MoveEntity();
        self->velocityY += self->ext.opaquePuff.accelY;
        self->opacity -= 1;
        if (AnimateEntity(self->ext.opaquePuff.anim, self) == 0) {
            DestroyEntity(self);
        }
        break;
    }
}

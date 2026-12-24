// SPDX-License-Identifier: AGPL-3.0-or-later

#include "bo2.h"

extern EInit D_us_80180524;

static AnimateEntityFrame D_us_80180B60[] = {
    {5, 4}, {5, 5}, {5, 6}, {5, 7}, {5, 8}, POSE_LOOP(0)};
static s16 D_us_80180B6C[] = {0x100, 0xC8, 0xA4, 0};

void EntityBossTorch(Entity* self) {
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180524);

        self->drawFlags = ENTITY_SCALEY | ENTITY_SCALEX;
        self->scaleX = self->scaleY = D_us_80180B6C[self->params];

        // fallthrough
    case 1:
        AnimateEntity(D_us_80180B60, self);

        if (g_Timer & 4) {
            self->palette = (self->params * 2) + PAL_FLAG(PAL_TORCH_A);
        } else {
            self->palette = (self->params * 2) + PAL_FLAG(PAL_TORCH_B);
        }
        break;

    case 0xFF:
#include "../../st/pad2_anim_debug.h"
    }
}

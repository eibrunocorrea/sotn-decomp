// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo2.h"

extern EInit g_EInitSpawner;

INCLUDE_ASM("boss/bo2/nonmatchings/unk_26EF8", func_us_801A6EF8);

INCLUDE_ASM("boss/bo2/nonmatchings/unk_26EF8", func_us_801A7340);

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

// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rbo8.h"

extern EInit g_EInitInteractable;
extern s32 D_us_80181754;
extern s32 D_us_801817B8;

void func_us_8019953C(Entity* self) {
    Entity* entity;
    s32 x;
    s32 y;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitInteractable);
        CreateEntityFromCurrentEntity(E_ID(UNK_16), &g_Entities[80]);
        g_Entities[80].posX.i.hi = 0x190 - g_Tilemap.scrollX.i.hi;
        g_Entities[80].posY.i.hi = 0x1A3 - g_Tilemap.scrollY.i.hi;
        /* fall through */
    case 1:
        entity = &PLAYER;
        x = entity->posX.i.hi + g_Tilemap.scrollX.i.hi;
        if (x > 0x100) {
            D_us_80181754 |= 1;
        }
        if (D_us_80181754 & 1) {
            D_us_801817B8 = 1;
            g_api.TimeAttackController(
                TIMEATTACK_EVENT_GALAMOTH_DEFEAT, TIMEATTACK_SET_VISITED);
            stopMusicFlag = true;
            currentMusicId = MU_DEATH_BALLAD;
            self->step++;
        }
        break;

    case 2:
        if (g_api.func_80131F68() == false) {
            stopMusicFlag = false;
            g_api.PlaySfx(currentMusicId);
            self->step++;
        }
        break;

    case 3:
        if (D_us_80181754 & 2) {
            g_api.TimeAttackController(
                TIMEATTACK_EVENT_GALAMOTH_DEFEAT, TIMEATTACK_SET_RECORD);
            g_api.PlaySfx(SET_UNK_90);
            currentMusicId = MU_CURSE_ZONE;
            self->step++;
        }
        break;

    case 4:
        if (D_us_80181754 & 4) {
            self->step++;
        }
        break;

    case 5:
        x = 0x100 - g_Tilemap.scrollX.i.hi;
        y = 0x180 - g_Tilemap.scrollY.i.hi;
        entity = AllocEntity(&g_Entities[0xA0], &g_Entities[0xC0]);
        if (entity == NULL) {
            break;
        }
        CreateEntityFromEntity(E_ID(LIFE_UP_SPAWN), self, entity);
        entity->params = 5;
        entity->posX.i.hi = x;
        entity->posY.i.hi = y;
        stopMusicFlag = true;
        D_us_801817B8 = 0;
        currentMusicId = MU_CURSE_ZONE;
        self->step++;
        break;

    case 6:
        if (g_api.func_80131F68() == false) {
            stopMusicFlag = false;
            g_api.PlaySfx(currentMusicId);
            self->step++;
        }
        break;
    }
}

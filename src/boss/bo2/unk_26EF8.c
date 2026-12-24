// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo2.h"

extern EInit g_EInitSpawner;
extern EInit g_EInitCommon;
extern u32 g_CutsceneFlags;
extern s32 g_SkipCutscene;
extern s32 D_us_80180AAC;
extern s32 D_us_80180B74;
static AnimateEntityFrame D_us_80180C28[] = {{7, 1}, {7, 2}, POSE_LOOP(0)};
static AnimateEntityFrame D_us_80180C30[] = {
    {16, 1}, {4, 3}, {4, 4}, {4, 5}, {4, 6}, {4, 12}, {64, 13}, {144, 14},
    {4, 12}, {4, 6}, {4, 5}, {4, 4}, {4, 3}, {32, 1}, POSE_END};
static AnimateEntityFrame D_us_80180C50[] = {
    {16, 1}, {4, 3},  {4, 4},  {4, 5},  {4, 7},  {4, 8},   {48, 9}, {80, 10},
    {7, 11}, {7, 10}, {7, 11}, {7, 10}, {7, 11}, {7, 10},  {7, 11}, {7, 10},
    {7, 11}, {7, 10}, {7, 11}, {7, 10}, {7, 11}, {16, 10}, {12, 9}, {4, 8},
    {4, 7},  {4, 5},  {4, 4},  {4, 3},  {32, 1}, POSE_END};
static AnimateEntityFrame D_us_80180C8C[] = {
    {4, 187}, {4, 188}, {4, 189}, {4, 191}, POSE_END};
static AnimateEntityFrame D_us_80180C98[] = {
    {4, 192}, {4, 193}, {4, 194}, {4, 195}, POSE_END};

// Walks the player in, runs the intro cutscene and hands the control back
void func_us_801A6EF8(Entity* self) {
    Tilemap* tilemap = &g_Tilemap;
    Entity* player = &PLAYER;
    s16 x = player->posX.i.hi + tilemap->scrollX.i.hi;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitSpawner);
        self->animSet = ANIMSET_DRA(0);
        break;
    case 1:
        if (x > 0x60 || self->params) {
            if (!self->params) {
                D_us_80180B74 = 1;
                player->posX.i.hi = 0x60;
            }
            g_PauseAllowed = false;
            g_unkGraphicsStruct.pauseEnemies = 1;
            if (g_Player.status & PLAYER_STATUS_BAT_FORM) {
                g_Player.padSim = PAD_R1;
            } else if (g_Player.status & PLAYER_STATUS_MIST_FORM) {
                g_Player.padSim = PAD_L1;
            } else if (g_Player.status & PLAYER_STATUS_WOLF_FORM) {
                g_Player.padSim = PAD_R2;
            } else {
                g_Player.padSim = PAD_NONE;
            }
            g_Player.demo_timer = 1;
            if (self->params) {
                self->step = 6;
            } else {
                g_CutsceneFlags |= 1;
                self->step++;
            }
        }
        break;
    case 2:
        g_Player.padSim = PAD_NONE;
        if (g_Player.status & PLAYER_STATUS_WOLF_FORM) {
            if (g_Timer & 1) {
                g_Player.padSim = PAD_R2;
            }
        } else if (g_CutsceneFlags & 0x80) {
            g_Player.padSim = PAD_RIGHT;
            self->step++;
        }
        g_Player.demo_timer = 1;
        break;
    case 3:
        if (x < 0xE8) {
            g_Player.padSim = PAD_RIGHT;
        } else {
            g_Player.padSim = PAD_NONE;
            player->posX.i.hi = 0xE8 - tilemap->scrollX.i.hi;
            if (g_Status.wornEquipment[1] != ITEM_AXE_LORD_ARMOR) {
                AnimateEntity(D_us_80180C8C, self);
                player->animCurFrame = self->animCurFrame;
            }
            self->step = 4;
        }
        g_Player.demo_timer = 1;
        break;
    case 4:
        if (g_Status.wornEquipment[1] != ITEM_AXE_LORD_ARMOR) {
            AnimateEntity(D_us_80180C8C, self);
            player->animCurFrame = self->animCurFrame;
        }
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 1;
        if (g_CutsceneFlags & 0x40) {
            SetStep(5);
        }
        break;
    case 5:
        if (!AnimateEntity(D_us_80180C98, self)) {
            g_PauseAllowed = true;
            g_unkGraphicsStruct.pauseEnemies = 0;
            D_us_80180AAC = 1;
            DestroyEntity(self);
            break;
        }
        if (g_Status.wornEquipment[1] != ITEM_AXE_LORD_ARMOR) {
            player->animCurFrame = self->animCurFrame;
        }
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 1;
        break;
    case 6:
        if (g_Player.status & PLAYER_STATUS_WOLF_FORM && g_Timer & 1) {
            g_Player.padSim = PAD_R2;
        }
        if (g_Player.vram_flag & TOUCHING_GROUND) {
            g_CutsceneFlags |= 1;
            self->step++;
        }
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 1;
        break;
    case 7:
        if (g_Player.status & PLAYER_STATUS_WOLF_FORM && g_Timer & 1) {
            g_Player.padSim = PAD_R2;
        }
        if (g_CutsceneFlags & 0x1000) {
            g_PauseAllowed = true;
            g_unkGraphicsStruct.pauseEnemies = 0;
            DestroyEntity(self);
            break;
        }
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 1;
        break;
    }
}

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
            self->palette = PAL_FILL_WHITE;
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

// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo2.h"

extern s32 D_us_80180AB0;
extern EInit g_EInitMinotaurus;
extern s32 D_us_80180AAC;

static u8 D_us_80180668[] = {4, 1, 4, 2, 0, 0};
static u8 D_us_80180670[] = {4, 0, 4, 0, 0, 0};
static u8* g_eBreakableAnimations[8] = {D_us_80180668, D_us_80180670};
static u8 g_eBreakableHitboxes[] = {8, 8, 0, 0, 0, 0, 0, 0};
static u8 g_eBreakableExplosionTypes[] = {0, 0, 0, 0, 0, 0, 0, 0};
static u16 g_eBreakableanimSets[] = {
    ANIMSET_DRA(3), ANIMSET_DRA(3), 0, 0, 0, 0, 0, 0};
static u8 blend_modes[16] = {
    BLEND_TRANSP | BLEND_ADD, BLEND_TRANSP | BLEND_ADD};

#include "../../st/e_breakable.h"

static s16 D_us_801806C8[] = {0, 0x28, 0x10, 0};
static s16 D_us_801806D0[] = {0, 0x28, 0, 4, 0x10, -4, -0x20, 0};
static u8 D_us_801806E0[] = {
    6, 1, 0xE, 0x4C, 9, 2, 0xA, 3, 9, 4, 6, 0x49, 6, 4, 8, 3, 7, 2, 0, 0};
static u8 D_us_801806F4[] = {0xA, 5, 9, 6, 7, 7, 0xA, 8, 9, 7, 7, 6, 0, 0};
static u8 D_us_80180704[] = {
    7, 0xA, 5, 0xB, 6, 0xC, 5, 0x4A, 0x1A, 0x4B, 3, 0x50, 0x31, 0xD, 0xFF, 0};
static u8 D_us_80180714[] = {
    6, 0xE, 2, 0xF, 2, 0x10, 3, 0x11, 3, 0x51, 0x43, 0x11, 0xFF, 0};
static u8 D_us_80180724[] = {
    6, 0x13, 5, 0x14, 1, 0x4D, 0x1C, 0x58, 3, 0x4E, 3, 0x15, 1, 0x4F, 0xFF, 0};
static u8 D_us_80180734[] = {6, 0x16, 6, 0x17, 0x20, 0x18, 0xFF, 0};
static u8 D_us_8018073C[] = {6, 0x2C, 6, 0x2D, 6, 0x2E, 6, 0x2D, 0, 0};
// unused
static u8 D_us_80180748[] = {0xD, 0x1A, 0xC, 0x1B, 0xC, 0x1C, 0, 0};
static u8 D_us_80180750[] = {
    4,    1,    6, 0x1D, 0x15, 0x1E, 4, 0x1F, 3,    0x20,
    0xC,  0x21, 6, 0x22, 4,    0x23, 3, 0x24, 1,    0x52,
    0x16, 0x24, 6, 0x23, 5,    0x25, 4, 9,    0xFF, 0};
static u8 D_us_80180770[] = {4, 1, 4, 0x1D, 6, 0x1E, 1, 0x1F, 0xFF, 0};
static u8 D_us_8018077C[] = {2,    0x20, 4, 0x22, 3, 0x23, 3, 0x24, 1,    0x52,
                             0x16, 0x24, 6, 0x23, 5, 0x25, 4, 9,    0xFF, 0};
static u8 D_us_80180790[] = {4, 0x26, 0x10, 0x27, 4, 0x26, 0xFF, 0};
static u8 D_us_80180798[] = {0x10, 1, 0x10, 0x11, 8,    0x51, 4,    6,    4,
                             5,    3, 0x12, 3,    0x53, 0x31, 0x12, 0xFF, 0};
static u8 D_us_801807AC[] = {2, 0x28, 6, 0x29, 6, 0x28, 0, 0};
static u8 D_us_801807B4[] = {
    6,    0x2F, 6,    0x30, 6,    0x31, 1,    0x32, 1,    0x54, 1,    0x32, 1,
    0x54, 1,    0x32, 1,    0x54, 1,    0x32, 1,    0x54, 0x31, 0x32, 0xFF, 0};
static u8 D_us_801807D0[] = {
    4, 8,    4, 9,    4, 0xA,  6, 0x31, 6,    0x30, 6, 0x2F,
    6, 0x33, 6, 0x34, 7, 0x35, 4, 0x36, 4,    0x37, 4, 0x38,
    4, 0x39, 4, 0x33, 4, 0x56, 4, 0x57, 0xFF, 0};
static u8 D_us_801807F4[] = {1, 0x3A, 1, 0x3B, 0, 0};
static u8 D_us_801807FC[] = {5, 0x3C, 4, 0x3D, 3, 0x3E, 1, 0x3F, 0xFF, 0};
static u8 D_us_80180808[] = {1, 0x3F, 1, 0x55, 0, 0};
static u8 D_us_80180810[] = {1, 0x3F, 1, 0x40, 0, 0};
static u8 D_us_80180818[] = {
    4, 0x31, 4, 0x30, 4, 0x31, 4, 0x32, 4, 0x31, 0xFF, 0};
static u8 D_us_80180824[] = {0x18, 0x41, 8, 0x43, 8,    0x44, 8,    0x45,
                             8,    0x46, 8, 0x47, 0x18, 0x48, 0xFF, 0};
static u8 anim_spit[] = {
    1,   9, 1,    0xA, 1,    0xB, 1,    0xC, 1,    0xD, 1,    0xE,  1,
    0xF, 1, 0x10, 1,   0x11, 1,   0x12, 1,   0x13, 1,   0x14, 0xFF, 0};
static u8 D_us_80180850[] = {3, 0xA, 3, 0xB, 4, 0xC, 0xFF, 0};
static u8 D_us_80180858[] = {2, 0xB, 2, 0xE, 2, 0xF, 2, 0x49, 2, 0x11, 0xFF, 0};
static u8 anim_death_puff[] = {
    3, 1, 3, 2, 3, 3,   3, 4,   3, 5,   3, 6,   3,    7,
    3, 8, 3, 9, 3, 0xA, 3, 0xB, 3, 0xC, 3, 0xD, 0xFF, 0};
static s8 D_us_80180880[][4] = {
    {0, 0, 0, 0},      {0, 4, 16, 33},     {0, 8, 16, 28},
    {-4, 3, 15, 33},   {1, 4, 15, 33},     {12, 8, 12, 28},
    {0, 0, 16, 29},    {-2, -4, 13, 33},   {-3, 3, 13, 32},
    {0, -3, 16, 31},   {-5, 6, 14, 31},    {1, 4, 17, 33},
    {3, 1, 16, 35},    {-1, 6, 17, 30},    {1, 8, 18, 29},
    {-2, 13, 16, 25},  {-14, 14, 16, 25},  {-5, 7, 16, 16},
    {-9, 3, 16, 25},   {0, 1, 17, 31},     {0, 10, 16, 25},
    {-3, 14, 16, 25},  {-13, 15, 15, 21},  {-12, 14, 16, 23},
    {0, 3, 16, 31},    {-1, 9, 18, 27},    {0, -1, 16, 33},
    {-64, -88, 0, 0},  {2, -3, 17, 12},    {-16, 17, 16, 20},
    {-24, -8, 16, 16}, {-19, -21, 16, 22}, {-13, -31, 14, 35},
    {4, 1, 16, 35},
};
static u8 D_us_80180908[] = {
    0,    1,    1,    1,    1,    1,    1,    1,    1,    2,    3,    4,
    5,    6,    7,    8,    9,    1,    0xA,  0xB,  0xC,  0xD,  0xE,  0xF,
    0x10, 0x11, 0x12, 0x12, 0x13, 1,    1,    0x14, 0x15, 0x16, 0x17, 0x18,
    1,    0x19, 1,    0x1A, 1,    1,    1,    1,    0x1C, 0x1C, 0x1C, 1,
    0xB,  0xC,  0xC,  1,    1,    1,    1,    1,    1,    1,    0x1D, 0x1D,
    0xF,  0x1E, 0x1F, 0x20, 0x20, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B,
    0x1B, 1,    5,    5,    1,    0xC,  0xB,  0xD,  6,    1,    1,    0xA,
    0xC,  0x20, 0xF,  0x10, 0x21, 0,    0,    0};
static s8 minotaur_attack_hitboxes[][4] = {
    {0, 0, 0, 0},       {-38, -18, 17, 12}, {-34, -16, 17, 12},
    {-35, -15, 17, 11}, {-37, -15, 17, 11}, {-39, -16, 17, 12},
    {-36, -18, 17, 12}, {-8, -52, 11, 21},  {33, -31, 12, 11},
    {50, 7, 10, 11},    {33, -8, 14, 12},   {27, -36, 14, 12},
    {-5, -56, 10, 26},  {-44, -25, 24, 40}, {-34, 30, 17, 11},
    {-46, 11, 28, 10},  {-36, -5, 17, 11},  {-33, -14, 13, 13},
    {-64, -88, 0, 0},   {-48, -104, 0, 0},  {-8, -32, 12, 9},
    {-40, -15, 14, 13}, {-44, -16, 10, 11}, {-40, -26, 12, 11},
    {-30, -30, 11, 11}, {-23, -31, 12, 13}, {-8, -29, 12, 16},
    {-9, -25, 11, 18},  {-7, -27, 11, 17},  {13, -21, 11, 11},
    {20, -22, 11, 11},  {-21, -31, 11, 13}, {-30, -6, 17, 11},
    {-19, 20, 12, 12},  {-26, -30, 13, 13}, {-38, -17, 13, 13},
    {-25, -30, 13, 13}, {-45, 8, 13, 13},   {-30, 2, 13, 13},
};
static u8 minotaur_attack_hitbox_indices[] = {
    0,    1,    1,    1,    1,    2,    3,    4,    5,    6,    7,    8,
    9,    0xA,  0xB,  0xC,  0xD,  0xE,  0xF,  0x10, 0x11, 0x11, 0x26, 0x26,
    0x25, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D,
    0x1E, 0x1F, 0x20, 0x21, 0x12, 0x12, 3,    0,    0x13, 0x13, 0x13, 0x12,
    0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12,
    0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12,
    0x12, 1,    9,    9,    1,    0x22, 0x23, 0x11, 0xA,  0xE,  0x1E, 0xF,
    0x12, 0x12, 0x12, 0x12, 0x24, 0,    0,    0};
static s32 fireball_config[][2] = {
    {0x60000, 0x100}, {0x60000, 0x180}, {0x60000, 0x200}, {0x60000, 0x280},
    {0x60000, 0x300}, {0x60000, 0x380}, {0x60000, 0x400}, {0x60000, 0x480},
    {0x60000, 0x500}, {0x60000, 0x580},
};

void func_us_801A2610(void) {
    s32 posX;

    posX = g_CurrentEntity->posX.i.hi + g_Tilemap.scrollX.i.hi;
    if (g_CurrentEntity->velocityX > 0) {
        posX += 0x10;
        if (posX > 0x1B0) {
            g_CurrentEntity->posX.i.hi = 0x1A0 - g_Tilemap.scrollX.i.hi;
        }
    }
    if (g_CurrentEntity->velocityX < 0) {
        posX -= 0x10;
        if (posX < 0x50) {
            g_CurrentEntity->posX.i.hi = 0x60 - g_Tilemap.scrollX.i.hi;
        }
    }
}

void func_us_801A269C(Entity* self) {
    Entity* entity;
    s32 i;
    s8* ptr;
    s32 playerVelocityX;
    s32 arrived;

    if (self->flags & FLAG_DEAD && self->step < 0x40) {
        SetStep(0x40);
    }

    FntPrint("mino_step %x\n", self->step);
    FntPrint("mino_set_step %x\n", self->ext.minotaur.nextStep);
    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitMinotaurus);
        self->hitboxState = 0;
        entity = self + 1;
        CreateEntityFromCurrentEntity(E_MINOTAUR_ATTACK_HITBOX, entity);
        // fallthrough
    case 1:
        AnimateEntity(D_us_801806F4, self);
        self->facingLeft = (GetSideToPlayer() & 1) ^ 1;
        UnkCollisionFunc3(D_us_801806D0);
        switch (self->step_s) {
        case 0:
            self->palette = PAL_FLAG(PAL_FILL_WHITE);
            self->blendMode = BLEND_SUB | BLEND_TRANSP;
            self->opacity = 0;
            self->drawFlags |= ENTITY_OPACITY;
            self->step_s++;
            // fallthrough
        case 1:
            self->opacity += 4;
            if (self->opacity == 0x80) {
                self->palette = g_EInitMinotaurus[3];
                self->blendMode = BLEND_NO;
                self->opacity = 0;
                self->step_s++;
            }
            break;
        case 2:
            self->opacity += 4;
            if (self->opacity == 0x80) {
                self->drawFlags = ENTITY_DEFAULT;
                D_us_80180AB0 = 1;
                self->step_s++;
            }
            break;
        case 3:
            if (D_us_80180AAC) {
                self->hitboxState = 3;
                SetStep(2);
            }
            break;
        }
        break;
    case 2:
        if (!self->step_s) {
            if (!self->ext.minotaur.moveTimer) {
                self->ext.minotaur.moveTimer = 0x20;
            }
            self->ext.minotaur.isReady = false;
            self->step_s++;
        }

        AnimateEntity(D_us_801806F4, self);
        self->facingLeft = (GetSideToPlayer() & 1) ^ 1;
        if (self->ext.minotaur.moveTimer) {
            self->ext.minotaur.moveTimer--;
        } else {
            self->ext.minotaur.isReady = true;
        }

        if (self->ext.minotaur.deathPuffPosX) {
            self->ext.minotaur.isReady = false;
            SetStep(7);
        } else if (self->ext.minotaur.hasNextStep) {
            self->ext.minotaur.hasNextStep = false;
            self->ext.minotaur.isReady = false;
            SetStep(self->ext.minotaur.nextStep);
        } else {
            entity = &PLAYER;
            playerVelocityX = entity->velocityX;
            if (self->facingLeft) {
                playerVelocityX = -playerVelocityX;
            }
            if (self->facingLeft == entity->facingLeft) {
                if (GetDistanceToPlayerX() > 0x48 &&
                    GetDistanceToPlayerX() < 0x60 &&
                    g_Player.status & PLAYER_STATUS_UNK400 &&
                    playerVelocityX > 0) {
                    self->ext.minotaur.isReady = false;
                    SetStep(0x12);
                }
                if (self->facingLeft == entity->facingLeft &&
                    g_Player.status & PLAYER_STATUS_SUBWPN) {
                    self->ext.minotaur.isReady = false;
                    SetStep(0x10);
                }
            }
        }
        break;
    case 7:
        if (!self->step_s) {
            i = self->ext.minotaur.deathPuffPosX;
            if (self->posX.i.hi > PLAYER.posX.i.hi) {
                i += PLAYER.posX.i.hi;
                i += g_Tilemap.scrollX.i.hi;
                if (i > 0x190) {
                    i = 0x190;
                }
            } else {
                i = PLAYER.posX.i.hi - i;
                i += g_Tilemap.scrollX.i.hi;
                if (i < 0x70) {
                    i = 0x70;
                }
            }
            self->ext.minotaur.deathPuffPosX = i;
            i = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
            i = self->ext.minotaur.deathPuffPosX - i;
            if (i > 0) {
                self->velocityX = FIX(1.0);
            } else {
                self->velocityX = FIX(-1.0);
            }
            self->step_s++;
        }
        self->facingLeft = (GetSideToPlayer() & 1) ^ 1;
        AnimateEntity(D_us_801806E0, self);
        UnkCollisionFunc2(D_us_801806C8);
        arrived = false;
        i = self->posX.i.hi + g_Tilemap.scrollX.i.hi -
            self->ext.minotaur.deathPuffPosX;
        if (self->velocityX > 0) {
            if (i > 0) {
                arrived = true;
            }
        } else if (i < 0) {
            arrived = true;
        }
        if (arrived) {
            self->ext.minotaur.deathPuffPosX = 0;
            SetStep(2);
        }
        break;
    case 0xB:
        switch (self->step_s) {
        case 0:
            if (!AnimateEntity(D_us_80180724, self)) {
                self->step_s++;
            }
            break;
        case 1:
            (self - 3)->ext.werewolf.signal = true;
            self->ext.minotaur.timer = 0x40;
            PlaySfxPositional(SFX_MINOTAUR_BREATH_ATTACK);
            self->step_s++;
            // fallthrough
        case 2:
            if (!(g_Timer & 3)) {
                entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
                if (entity != NULL) {
                    CreateEntityFromEntity(
                        E_MINOTAUR_SPIT_LIQUID, self, entity);
                    if (self->facingLeft) {
                        entity->posX.i.hi += 0x26;
                    } else {
                        entity->posX.i.hi -= 0x26;
                    }
                    entity->posY.i.hi -= 4;
                    entity->facingLeft = self->facingLeft;
                    entity->rotate = ROT(-112.5);
                    entity->zPriority = self->zPriority + 1;
                }
            }
            if (!--self->ext.minotaur.timer) {
                SetStep(7);
            }
            break;
        }
        break;
    case 0xC:
        switch (self->step_s) {
        case 0:
            if (!AnimateEntity(D_us_80180734, self)) {
                (self - 3)->ext.werewolf.signal = true;
                SetSubStep(1);
            }
            break;
        case 1:
            if (self->facingLeft) {
                self->velocityX = FIX(4.5);
            } else {
                self->velocityX = FIX(-4.5);
            }
            self->velocityY = 0;
            self->animCurFrame = 0x19;
            PlaySfxPositional(SFX_SCRAPE_A);
            self->step_s++;
            // fallthrough
        case 2:
            if (UnkCollisionFunc2(D_us_801806C8) & 0xF0) {
                self->ext.minotaur.timer = 1;
                self->step_s++;
            }
            break;
        case 3:
            AnimateEntity(D_us_8018073C, self);
            if (!--self->ext.minotaur.timer) {
                SetSubStep(4);
            }
            break;
        case 4:
            SetStep(7);
            break;
        }
        break;
    case 0xE:
        if (!AnimateEntity(D_us_80180750, self)) {
            SetStep(7);
        }
        if (!self->poseTimer && self->pose == 8) {
            for (i = 0; i < 8; i++) {
                entity = AllocEntity(
                    &g_Entities[224], &g_Entities[TOTAL_ENTITY_COUNT]);
                if (entity != NULL) {
                    CreateEntityFromEntity(E_MINOTAUR_FIREBALL, self, entity);
                    entity->posY.i.hi += 0x28;
                    entity->facingLeft = self->facingLeft;
                    entity->params = i;
                }
            }
        }
        break;
    case 0x22:
        switch (self->step_s) {
        case 0:
            entity = self - 3;
            self->ext.minotaur.signal = false;
            if (self->posX.i.hi > entity->posX.i.hi) {
                self->facingLeft = 0;
            } else {
                self->facingLeft = 1;
            }
            if (entity->flags & FLAG_DEAD) {
                SetStep(0x12);
                return;
            }
            self->step_s++;
            // fallthrough
        case 1:
            if (!AnimateEntity(D_us_80180770, self)) {
                SetSubStep(2);
            }
            break;
        case 2:
            if (self->ext.minotaur.signal) {
                PlaySfxPositional(SFX_MINOTAUR_ATTACK);
                self->step_s++;
            }
            if ((self - 3)->flags & FLAG_DEAD) {
                SetSubStep(3);
                return;
            }
            break;
        case 3:
            if (!AnimateEntity(D_us_8018077C, self)) {
                SetStep(7);
            }
            break;
        }
        break;
    case 0x10:
        if (!AnimateEntity(D_us_80180790, self)) {
            SetStep(2);
        }
        break;
    case 0x12:
        if (!self->step_s) {
            self->velocityX = 0;
            self->velocityY = 0;
            self->facingLeft = (GetSideToPlayer() & 1) ^ 1;
            self->step_s++;
        }
        UnkCollisionFunc2(D_us_801806C8);
        if (!AnimateEntity(D_us_80180798, self)) {
            SetStep(2);
        }
        if ((self - 3)->flags & FLAG_DEAD) {
            self->velocityX -= self->velocityX / 8;
            if (!self->poseTimer && self->pose == 7) {
                PlaySfxPositional(SFX_MINOTAUR_ATTACK);
                if (self->facingLeft) {
                    self->velocityX = FIX(4.0);
                } else {
                    self->velocityX = FIX(-4.0);
                }
            }
        }
        break;
    case 8:
        switch (self->step_s) {
        case 0:
            self->velocityY = FIX(-6.5);
            if (self->facingLeft) {
                self->velocityX = FIX(3.0);
            } else {
                self->velocityX = FIX(-3.0);
            }
            self->ext.minotaur.signal = false;
            self->step_s++;
            // fallthrough
        case 1:
            AnimateEntity(D_us_80180704, self);
            UnkCollisionFunc3(D_us_801806D0);
            if (self->velocityY > 0) {
                PlaySfxPositional(SFX_BOSS_WING_FLAP);
                SetSubStep(2);
            }
            break;
        case 2:
            AnimateEntity(D_us_80180714, self);
            if (UnkCollisionFunc3(D_us_801806D0) & 1) {
                if (!((self - 3)->flags & FLAG_DEAD) &&
                    (self - 3)->ext.werewolf.signal) {
                    if (self->posX.i.hi > (self - 3)->posX.i.hi) {
                        self->facingLeft = 0;
                    } else {
                        self->facingLeft = 1;
                    }
                    SetSubStep(3);
                } else {
                    SetStep(7);
                }
            }
            break;
        case 3:
            if (!AnimateEntity(D_us_80180850, self)) {
                SetSubStep(4);
            }
            break;
        case 4:
            if (self->ext.minotaur.signal) {
                if (!AnimateEntity(D_us_80180858, self)) {
                    SetStep(7);
                }
            }
            break;
        }
        break;
    case 0x14:
        if (!AnimateEntity(D_us_801807AC, self)) {
            SetStep(0x18);
        }
        break;
    case 0x18:
        if (!AnimateEntity(D_us_801807B4, self)) {
            SetStep(0x16);
        }
        break;
    case 0x16:
        switch (self->step_s) {
        case 0:
            if (!AnimateEntity(D_us_801807D0, self)) {
                SetSubStep(1);
            }
            if (!self->poseTimer && self->pose == 5) {
                PlaySfxPositional(SFX_UNK_BO2_789);
            }
            if (!self->poseTimer && self->pose == 3) {
                (self + 1)->ext.minotaur.axeThrown = true;
                self->ext.minotaur.axeThrown = false;
                self->ext.minotaur.attack = self->attack;
                self->attack *= 2;
            }
            break;
        case 1:
            if (self->facingLeft) {
                self->velocityX = FIX(2.5);
            } else {
                self->velocityX = FIX(-2.5);
            }
            self->velocityY = 0;
            self->step_s++;
            // fallthrough
        case 2:
            AnimateEntity(D_us_801807F4, self);
            if (UnkCollisionFunc2(D_us_801806C8) & 0xF0) {
                (self - 3)->ext.werewolf.signal = true;
                SetSubStep(3);
                break;
            }
            if (GetDistanceToPlayerX() < 8) {
                (self - 3)->ext.werewolf.signal = true;
                PlaySfxPositional(SFX_MINOTAURUS_JUMP_ATTACK);
                SetSubStep(3);
            }
            break;
        case 3:
            if (!AnimateEntity(D_us_801807FC, self)) {
                self->velocityX = 0;
                self->velocityY = FIX(-7.0);
                SetSubStep(4);
            }
            break;
        case 4:
            if (self->velocityY < 0) {
                AnimateEntity(D_us_80180808, self);
            } else {
                AnimateEntity(D_us_80180810, self);
            }
            if (UnkCollisionFunc3(D_us_801806D0) & 1) {
                PlaySfxPositional(SFX_STOMP_HARD_A);
                (self + 1)->ext.minotaur.axeThrown = false;
                self->attack = self->ext.minotaur.attack;
                SetSubStep(5);
            }
            break;
        case 5:
            AnimateEntity(D_us_80180818, self);
            if (self->ext.minotaur.axeThrown) {
                SetStep(7);
            }
            break;
        }
        break;
    case 0x21:
        switch (self->step_s) {
        case 0:
            self->animCurFrame = 0x2B;
            self->step_s++;
            break;
        case 1:
            self->facingLeft ^= 1;
            self->step_s++;
            break;
        case 2:
            self->animCurFrame = 1;
            SetStep(7);
            break;
        }
        break;
    case 0x40:
        self->ext.minotaur.isReady = true;
        (self - 3)->ext.werewolf.signal = true;
        switch (self->step_s) {
        case 0:
            self->hitboxState = 0;
            self->velocityX = 0;
            self->velocityY = 0;
            self->step_s++;
            // fallthrough
        case 1:
            if (UnkCollisionFunc3(D_us_801806D0) & 1) {
                self->ext.minotaur.deathPuffPosX = -0x10;
                self->ext.minotaur.timer = 0;
                PlaySfxPositional(SFX_EXPLODE_A);
                self->step_s++;
            }
            break;
        case 2:
            if (!AnimateEntity(D_us_80180824, self)) {
                self->step_s = 3;
            }
            self->ext.minotaur.timer &= 1;
            // fallthrough
        case 3:
            if (self->ext.minotaur.timer & 1) {
                entity = AllocEntity(
                    &g_Entities[224], &g_Entities[TOTAL_ENTITY_COUNT]);
                if (entity != NULL) {
                    CreateEntityFromEntity(E_MINOTAUR_DEATH_PUFF, self, entity);
                    entity->posX.i.hi += self->ext.minotaur.deathPuffPosX;
                    entity->posY.i.hi += 0x20;
                    entity->zPriority = self->zPriority + 1;
                    entity->params = abs(self->ext.minotaur.deathPuffPosX) +
                                     (self->ext.minotaur.timer >> 1);
                }
                self->ext.minotaur.deathPuffPosX += 8;
                if (self->ext.minotaur.deathPuffPosX > 0x10) {
                    self->ext.minotaur.deathPuffPosX = -0x10;
                }
            }
            if (!(g_Timer & 0x1F)) {
                PlaySfxPositional(SFX_FIREBALL_SHOT_B);
            }
            if (self->ext.minotaur.timer++ > 0x40) {
                self->step_s++;
            }
            break;
        case 4:
            self->animCurFrame = 0;
            self->ext.minotaur.deathPuffPosX = 0;
            break;
        }
        break;
    case 0xFF:
#include "../../st/pad2_anim_debug.h"
    }

    ptr = *D_us_80180880;
    ptr += D_us_80180908[self->animCurFrame] * 4;
    self->hitboxOffX = *ptr++;
    self->hitboxOffY = *ptr++;
    self->hitboxWidth = *ptr++;
    self->hitboxHeight = *ptr++;
    func_us_801A2610();
}

#include "e_minotaur.h"

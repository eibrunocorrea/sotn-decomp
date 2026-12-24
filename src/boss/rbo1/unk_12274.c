// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rbo1.h"

typedef struct {
    /* 0x0 */ s16 eArrayOffset;
    /* 0x2 */ s16 eArrayParentOffset;
    /* 0x4 */ u16 length;
    /* 0x6 */ u16 animCurFrame;
    /* 0x8 */ u16 zOffset;
    /* 0xA */ u16 unkAC;
} BeelzebubPart;

typedef struct {
    /* 0x0 */ s16 part;
    /* 0x2 */ s16 offsetX;
    /* 0x4 */ s16 offsetY;
    /* 0x6 */ s16 anchorX;
    /* 0x8 */ s16 anchorY;
} BeelzebubChain;

static s32 D_us_80180630 = 0;
static s32 D_us_80180634 = 0;
static s32 D_us_80180638 = 0;

static BeelzebubPart D_us_8018063C[] = {
    {2, 0, -48, 18, -2, 0x200},
    {1, 0, 24, 27, 2, 0x100},
    {4, 0, 28, 0, 2, 0x600},
    {5, 4, 36, 23, -1, 0x3E0},
    {6, 5, 44, 24, 1, 0x20},
    {7, 0, 48, 0, 2, 0xFB40},
    {8, 7, 56, 25, -1, 0},
    {9, 8, 40, 26, 1, 0},
    {10, 1, 64, 28, 1, 0x200},
    {11, 10, 64, 29, 2, 0xFF00},
    {12, 1, 64, 30, 1, 0},
    {13, 12, 64, 31, 2, 0},
    {0},
};
static s16 D_us_801806D8[] = {
    0, 300, 0, 100, 500, 0, 200, 600, 400, 800, 700, 900};
static s16 D_us_801806F0[] = {2, 4, 5, 6, 7, 8, 9, 1, 10, 11, 12, 13, 0, 0};
static s16 D_us_8018070C[] = {2, 4, 7, 5, 6, 8, 9, 1, 10, 11, 12, 13, 0, 0};

// target angles for each part, in the order of D_us_8018070C
static s16 D_us_80180728[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
static s16 D_us_80180740[] = {
    -64, 0, 0, 128, 256, -256, 256, -64, -64, 128, 0, -32};
static s16 D_us_80180758[] = {
    -96, 0, 0, 160, 304, -64, 384, -72, -32, 160, -32, -64};
static unkStr_801CDD80 D_us_80180770[] = {
    {0x10, D_us_80180728}, {0x40, D_us_80180740}, {0x30, D_us_80180758},
    {0x20, D_us_80180740}, {0x80, D_us_80180728}, {0},
};
static s16 D_us_801807A0[] = {
    -16, 0, 0, -16, -32, -16, 32, 0, -16, -16, 16, -16};
static s16 D_us_801807B8[] = {8, 0, 0, 8, -40, 8, 16, 0, 8, -8, 0, 8};
static unkStr_801CDD80 D_us_801807D0[] = {
    {0x10, D_us_80180728},
    {0x10, D_us_801807A0},
    {0x10, D_us_80180728},
    {0x08, D_us_801807B8},
    {0},
};

static BeelzebubChain D_us_801807F8[] = {
    {2, -22, -46, 592, 60}, {0, -18, -50, 544, 60}, {0, 62, -32, 704, 60},
    {5, -18, -36, 448, 60}, {1, -40, -28, 368, 60}, {10, -34, -24, 336, 60},
    {12, 26, -52, 800, 60},
};

static u8 D_us_80180840[] = {16, 20, 16, 21, 16, 22, 16, 21, 0, 0};
static u8 D_us_8018084C[] = {16, 18, 16, 19, 0, 0};
static u8 D_us_80180854[] = {2, 1, 2, 2, 2, 3, 2, 2, 0, 0};
static u8 D_us_80180860[] = {4, 4, 4, 5, 0, 0};
static u8 D_us_80180868[] = {4, 6, 4, 7, 0, 0};
static u8 D_us_80180870[] = {2, 8, 2, 9, 0, 0};
static u8 D_us_80180878[] = {
    4, 10, 4, 11, 4, 12, 4, 13, 4, 14, 4, 15, 4, 16, 4, 17, 0, 0};

// hitboxes: offX, offY, width, height
static u8 D_us_8018088C[][4] = {
    {0x00, 0x00, 0x00, 0x00}, {0x00, 0xFC, 0x14, 0x0F},
    {0xD4, 0xE0, 0x00, 0x00}, {0xFC, 0xFC, 0x00, 0x00},
    {0x00, 0xFF, 0x04, 0x04}, {0xFB, 0xFD, 0x10, 0x15},
    {0x09, 0xF6, 0x24, 0x14}, {0x10, 0xFB, 0x18, 0x0C},
    {0xFD, 0x00, 0x05, 0x1E}, {0x00, 0xEB, 0x05, 0x17},
    {0x00, 0xFE, 0x05, 0x21}, {0xFF, 0xFF, 0x17, 0x12},
    {0x06, 0xF6, 0x0F, 0x13}, {0xFB, 0x03, 0x06, 0x32},
    {0x02, 0xE7, 0x08, 0x1E}, {0x00, 0xFC, 0x08, 0x30},
    {0xFC, 0xF8, 0x00, 0x00},
};
// hitbox index for each animCurFrame
static u8 D_us_801808D0[] = {
    0, 1, 1, 1, 2, 2, 2, 2, 3, 3,  4,  4,  4,  4,  4,  4,  4,
    4, 5, 5, 6, 6, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
};

extern s32 g_BossMgrState;
extern EInit g_EInitBeezelbub;

void polarPlacePartsWithAngvel(s16* entOffsets);
void func_801CDF1C(s16 entIndices[], unkStr_801CDD80* arg1, s32 arg2);
void func_801CE1E8(s32 step);
void polarPlacePartsList(s16* offsets);
static void func_us_8019D260_from_rcen(void);

void func_us_801923A8(Entity* self) {
    Collider collider; // unused
    BeelzebubPart* part;
    Entity* entity;
    Entity* prevEntity;
    s16* indices;
    u8* hitbox;
    s32 value;
    s32 y;
    s32 i;

    FntPrint("boss_life %x\n", D_us_80180630);
    if (self->flags & FLAG_DEAD) {
        if (self->step != 4) {
            func_801CE1E8(4);
        }
    }

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitBeezelbub);
        part = D_us_8018063C;
        prevEntity = self;
        self->animCurFrame = 0x14;
        self->ext.beelzebub.prevHitPoints = self->hitPoints;
        D_us_80180634 = 0;
        D_us_80180630 = self->hitPoints;
        hitbox = D_us_8018088C[0];
        hitbox += D_us_801808D0[self->animCurFrame] * 4;
        self->hitboxOffX = (s8)hitbox[0];
        self->hitboxOffY = (s8)hitbox[1];
        self->hitboxWidth = hitbox[2];
        self->hitboxHeight = hitbox[3];
        for (i = 0; part->eArrayOffset; part++, i++) {
            entity = self + part->eArrayOffset;
            CreateEntityFromCurrentEntity(E_UNK_17, entity);
            entity->ext.GH_Props.length = part->length;
            entity->ext.GH_Props.parent = self + part->eArrayParentOffset;
            entity->ext.GH_Props.unkAC = part->unkAC;
            entity->params = i;
            entity->zPriority = self->zPriority + part->zOffset;
            entity->nextPart = prevEntity;
            prevEntity = entity;
        }
        self->nextPart = prevEntity;
        entity = self + 24;
        CreateEntityFromCurrentEntity(E_UNK_18, entity);
        entity->ext.GH_Props.parent = self;
        func_801CE1E8(1);
        // fallthrough
    case 1:
        polarPlacePartsList(D_us_801806F0);
        if (g_BossMgrState & BOSS_MGR_FIGHT_ON) {
            func_801CE1E8(2);
        }
        break;

    case 2:
    case 3:
        if (!self->ext.beelzebub.timer) {
            g_api.PlaySfx(SFX_BEELZEBUB_FLY_BUZZ);
            self->ext.beelzebub.timer = 0x180;
            value = D_us_80180634 + 2;
            for (i = 0; i < value; i++) {
                entity = AllocEntity(&g_Entities[128], &g_Entities[152]);
                if (entity != NULL) {
                    CreateEntityFromCurrentEntity(E_UNK_19, entity);
                    entity->params = i & 1;
                    entity->ext.GH_Props.parent = self;
                    entity->posY.i.hi = (i / 2) << 6;
                    entity->rotate = (0x1000 / value) * i;
                    if (i & 1) {
                        entity->posX.i.hi = self->posX.i.hi + 0xC0;
                    } else {
                        entity->posX.i.hi = self->posX.i.hi - 0xC0;
                    }
                    entity->zPriority = self->zPriority;
                }
            }
        }
        indices = D_us_8018070C;
        self->ext.beelzebub.timer--;
        switch (self->step) {
        case 2:
            AnimateEntity(D_us_80180840, self);
            func_801CDF1C(indices, D_us_801807D0, 0);
            polarPlacePartsWithAngvel(indices);
            polarPlacePartsList(D_us_801806F0);
            if (self->hitFlags & 3) {
                g_api.PlaySfx(SFX_BEELZEBUB_PAIN);
                func_801CE1E8(3);
            }
            break;

        case 3:
            func_801CDF1C(indices, D_us_80180770, 0);
            polarPlacePartsWithAngvel(indices);
            polarPlacePartsList(D_us_801806F0);
            if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
                func_801CE1E8(2);
            }
            break;
        }
        break;

    case 4:
        switch (self->step_s) {
        case 0:
            D_us_80180630 = -1;
            self->hitboxState = 0;
            g_BossMgrState |= BOSS_MGR_DEFEAT;
            self->step_s++;
            self->drawFlags |= ENTITY_ROTATE;
            // fallthrough
        case 1:
            MoveEntity();
            self->velocityY += FIX(1.0 / 64);
            self->rotate += 1;
            if (!(g_Timer & 7)) {
                PlaySfxPositional(SFX_EXPLODE_A);
            }
            if (!(g_Timer & 3)) {
                entity = AllocEntity(&g_Entities[80], &g_Entities[248]);
                if (entity != NULL) {
                    CreateEntityFromEntity(E_UNK_1D, self, entity);
                    entity->posY.i.hi -= Random() & 0xF;
                    entity->posX.i.hi += (Random() & 0x3F) - 0x20;
                    entity->zPriority = self->zPriority + 1;
                }
                func_us_8019D260_from_rcen();
            }
            y = g_Tilemap.scrollY.i.hi + 0x18;
            if (self->posY.i.hi + y > 0x1C0) {
                self->ext.beelzebub.timer = 0x80;
                PlaySfxPositional(SFX_BOSS_LARGE_FLAMES);
                self->step_s++;
            }
            break;

        case 2:
            if (!(g_Timer & 7)) {
                PlaySfxPositional(SFX_EXPLODE_A);
                for (i = 0; i < 12; i++) {
                    entity = AllocEntity(&g_Entities[80], &g_Entities[248]);
                    if (entity != NULL) {
                        CreateEntityFromEntity(E_UNK_1D, self, entity);
                        entity->rotate = ((Random() & 0x7F) * 0x10) - 0x400;
                        entity->zPriority = self->zPriority + 1;
                        entity->params = 3;
                    }
                }
            }
            if (!--self->ext.beelzebub.timer) {
                self->ext.beelzebub.timer = 0x40;
                self->step_s++;
            }
            break;

        case 3:
            if (self->ext.beelzebub.timer < 0x30) {
                self->animCurFrame = 0;
            }
            entity = AllocEntity(&g_Entities[80], &g_Entities[248]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_UNK_1D, self, entity);
                entity->zPriority = self->zPriority + 1;
                entity->params = 4;
                entity->posY.i.hi += 0x10;
            }
            if (!--self->ext.beelzebub.timer) {
                self->step_s++;
            }
            break;

        case 4:
            g_BossMgrState |= BOSS_MGR_TERMINATED;
            break;
        }
        break;

    case 0xFF:
        FntPrint("charal %x\n", self->animCurFrame);
        if (g_pads[1].pressed & PAD_SQUARE) {
            if (self->params) {
                break;
            }
            self->animCurFrame++;
            self->params |= 1;
        } else {
            self->params = 0;
        }
        if (g_pads[1].pressed & PAD_CIRCLE) {
            if (!self->step_s) {
                self->animCurFrame--;
                self->step_s |= 1;
            }
        } else {
            self->step_s = 0;
        }
        break;
    }

    for (indices = D_us_801806F0; *indices;) {
        entity = self + *indices++;
        entity->ext.GH_Props.unkA8 = 0;
    }

    if (!(self->flags & FLAG_DEAD)) {
        if (D_us_80180630 < 0) {
            D_us_80180630 = 1;
        }
        if (D_us_80180630 != self->ext.beelzebub.prevHitPoints &&
            self->step != 3) {
            func_801CE1E8(3);
        }
        value = self->hitPoints - self->ext.beelzebub.prevHitPoints;
        D_us_80180630 += value;
        self->ext.beelzebub.prevHitPoints = self->hitPoints = D_us_80180630;
    }
}

extern EInit g_EInitBeezelbub801804A0;

void func_us_80192C5C(Entity* self) {
    Collider collider; // unused
    Entity* newEntity;
    BeelzebubPart* part;
    u8* hitbox;
    s32 value;
    s32 i;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitBeezelbub801804A0);
        self->ext.beelzebub.prevHitPoints = self->hitPoints;
        part = &D_us_8018063C[self->params];
        self->animCurFrame = part->animCurFrame;
        self->drawFlags |= ENTITY_ROTATE;
        hitbox = D_us_8018088C[0];
        hitbox += D_us_801808D0[self->animCurFrame] * 4;
        self->hitboxOffX = (s8)hitbox[0];
        self->hitboxOffY = (s8)hitbox[1];
        self->hitboxWidth = hitbox[2];
        self->hitboxHeight = hitbox[3];
        for (i = 0; i < 3; i++) {
            newEntity = AllocEntity(&g_Entities[216], &g_Entities[248]);
            if (newEntity != NULL) {
                CreateEntityFromEntity(E_UNK_1A, self, newEntity);
                newEntity->ext.beelzebub.parent = self;
                newEntity->zPriority = self->zPriority;
            }
        }
        break;

    case 1:
        self->rotate = self->ext.GH_Props.rotate;
        if (!(Random() & 0x3F)) {
            newEntity = AllocEntity(&g_Entities[112], &g_Entities[128]);
            if (newEntity != NULL) {
                CreateEntityFromEntity(E_UNK_1B, self, newEntity);
                newEntity->zPriority = self->zPriority + 1;
                newEntity->ext.beelzebub.parent = self;
                newEntity->posX.i.hi += (Random() & 0xF) - 8;
                newEntity->posY.i.hi += (Random() & 0xF) - 8;
            }
        }
        value = self->hitPoints - self->ext.beelzebub.prevHitPoints;
        D_us_80180630 += value;
        self->ext.beelzebub.prevHitPoints = self->hitPoints;
        value = D_us_801806D8[self->params];
        if (D_us_80180630 < value) {
            newEntity = self->ext.beelzebub.parent;
            if ((newEntity->flags & FLAG_DEAD) || (self->hitFlags & 3)) {
                D_us_80180634++;
                SetStep(2);
            }
        }
        break;

    case 2:
        newEntity = AllocEntity(&g_Entities[192], &g_Entities[248]);
        if (newEntity != NULL) {
            CreateEntityFromEntity(E_UNK_1C, self, newEntity);
            newEntity->params = self->animCurFrame;
            newEntity->zPriority = self->zPriority;
            newEntity->rotate = self->rotate;
        }
        self->animCurFrame = 0;
        self->hitboxState = 0;
        self->flags |= FLAG_DEAD;
        self->step++;
        return;

    case 3:
        return;
    }

    if (!self->params) {
        AnimateEntity(D_us_8018084C, self);
    }
}

extern EInit g_EInitInteractable;

void func_us_80192F84(Entity* self) {
    s32 i;
    s32 primIndex;
    s16* length;
    BeelzebubChain* chain;
    Primitive* prim;
    Entity* part;
    s32 j;
    s32 dist;
    s32 sin, cos;
    s32 endX, endY;
    s32 anchorX, anchorY;
    s32 x, y;
    s16 angle;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitInteractable);
        primIndex = g_api.func_800EDB58(PRIM_SPRT | 0x10, 0x100);
        if (primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        self->primIndex = primIndex;
        self->flags |= FLAG_HAS_PRIMS;
        prim = &g_PrimBuf[primIndex];
        self->ext.beelzebubChains.prim = prim;
        while (prim != NULL) {
            prim->tpage = 0x12;
            prim->clut = 0x200;
            prim->u0 = 0xD0;
            prim->v0 = 0x70;
            prim->u1 = prim->v1 = 8;
            prim->priority = self->zPriority;
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        break;

    case 1:
        chain = D_us_801807F8;
        length = self->ext.beelzebubChains.lengths;
        for (i = 0; i < 7; i++, chain++, length++) {
            part = self->ext.beelzebubChains.parent;
            part += chain->part;
            angle = part->rotate;
            x = chain->offsetX;
            y = chain->offsetY;
            sin = rsin(angle);
            cos = rcos(angle);
            endX = (x * cos - y * sin) >> 0xC;
            endY = (x * sin + y * cos) >> 0xC;
            endX += part->posX.i.hi;
            endY += part->posY.i.hi;
            anchorX = chain->anchorX - g_Tilemap.scrollX.i.hi;
            anchorY = chain->anchorY - g_Tilemap.scrollY.i.hi;
            x = anchorX - endX;
            y = anchorY - endY;
            j = SquareRoot0(x * x + y * y);
            *length = j / 6 + 2;
        }
        self->step++;
        // fallthrough
    case 2:
        chain = D_us_801807F8;
        prim = self->ext.beelzebubChains.prim;
        primIndex = 0;
        length = self->ext.beelzebubChains.lengths;
        for (i = 0; i < 7; i++, chain++, length++) {
            part = self->ext.beelzebubChains.parent;
            part += chain->part;
            if (part->flags & FLAG_DEAD) {
                if (!(D_us_80180638 & (1 << i))) {
                    g_api.PlaySfx(SFX_RIC_WHIP_RATTLE_A);
                    D_us_80180638 |= 1 << i;
                }
                anchorX = chain->anchorX - g_Tilemap.scrollX.i.hi;
                anchorY = chain->anchorY - g_Tilemap.scrollY.i.hi;
                anchorX <<= 8;
                anchorY <<= 8;
                for (j = 0; j < *length; j++) {
                    x = prim->x0 << 8;
                    y = prim->y0 << 8;
                    x |= prim->x1;
                    y |= prim->y1;
                    x -= anchorX;
                    y -= anchorY;
                    y += 0x800;
                    angle = ratan2(y, x);
                    dist = x * x + y * y;
                    if (dist > 0x240000) {
                        x = rcos(angle) * 6 >> 4;
                        y = rsin(angle) * 6 >> 4;
                    }
                    anchorX += x;
                    anchorY += y;
                    x = prim->x0 = anchorX >> 8;
                    y = prim->y0 = anchorY >> 8;
                    prim->x1 = anchorX & 0xFF;
                    prim->y1 = anchorY & 0xFF;
                    prim->drawMode = DRAW_UNK02;
                    if (x < 0 || x > 0x100 || y < 0x10 || y > 0xF0) {
                        prim->drawMode |= DRAW_HIDE;
                    }
                    prim = prim->next;
                }
            } else {
                angle = part->rotate;
                x = chain->offsetX;
                y = chain->offsetY;
                sin = rsin(angle);
                cos = rcos(angle);
                endX = (x * cos - y * sin) >> 0xC;
                endY = (x * sin + y * cos) >> 0xC;
                endX += part->posX.i.hi;
                endY += part->posY.i.hi;
                anchorX = chain->anchorX - g_Tilemap.scrollX.i.hi;
                anchorY = chain->anchorY - g_Tilemap.scrollY.i.hi;
                x = anchorX - endX;
                y = anchorY - endY;
                angle = ratan2(-y, -x);
                sin = rsin(angle);
                cos = rcos(angle);
                for (j = 0; j < *length;) {
                    j++;
                    x = anchorX + (cos * (j * 6) >> 0xC);
                    y = anchorY + (sin * (j * 6) >> 0xC);
                    prim->x0 = x;
                    prim->y0 = y;
                    prim->drawMode = DRAW_UNK02;
                    if (x < 0 || x > 0x100 || y < 0x10 || y > 0xF0) {
                        prim->drawMode |= DRAW_HIDE;
                    }
                    if (y > endY) {
                        prim->drawMode |= DRAW_HIDE;
                    }
                    primIndex++;
                    prim = prim->next;
                }
            }
        }
        FntPrint("used_work %x\n", primIndex);
        while (prim->next != NULL) {
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        prim->tpage = 0x12;
        prim->clut = 0x200;
        prim->x0 = prim->y0 = 0;
        prim->drawMode = DRAW_UNK02;
        break;
    }
}

extern EInit D_us_801804AC;

void func_us_801936FC(Entity* self) {
    Entity* newEntity;
    s16 angle;
    s32 x, y;
    s32 dx, dy;
    s32 dist;

    self->rotate += ROT(1.40625);
    if (g_BossMgrState & BOSS_MGR_DEFEAT) {
        self->flags |= FLAG_DEAD;
    }

    if (self->flags & FLAG_DEAD) {
        PlaySfxPositional(SFX_QUICK_STUTTER_EXPLODE_A);
        newEntity = AllocEntity(&g_Entities[192], &g_Entities[248]);
        if (newEntity != NULL) {
            CreateEntityFromEntity(E_EXPLOSION, self, newEntity);
            newEntity->params = 3;
            newEntity->zPriority = self->zPriority;
        }
        DestroyEntity(self);
        return;
    }

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_801804AC);
        self->animCurFrame = 0;
        self->hitboxState = 0;
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
        if (self->params) {
            self->step = 3;
            self->zPriority += 6;
        } else {
            self->step = 2;
            self->zPriority -= 6;
        }
        break;

    case 2:
        AnimateEntity(D_us_80180860, self);
        angle = self->rotate;
        newEntity = self->ext.beelzebub.parent;
        x = newEntity->posX.i.hi;
        y = newEntity->posY.i.hi;
        x += rcos(angle) * 0x60 >> 0xC;
        y += rsin(angle) * 0x60 >> 0xC;
        dx = x - self->posX.i.hi;
        dy = y - self->posY.i.hi;
        angle = ratan2(dy, dx);
        dist = SquareRoot0((dx * dx) + (dy * dy));
        dist -= 3;
        self->posX.i.hi = x - (dist * rcos(angle) >> 0xC);
        self->posY.i.hi = y - (dist * rsin(angle) >> 0xC);
        self->scaleX = 0x100 - dist;
        if (self->scaleX < 0x40) {
            self->scaleX = 0x40;
        }
        self->scaleY = self->scaleX;
        if (dist < 2) {
            self->drawFlags = ENTITY_DEFAULT;
            self->zPriority += 0xC;
            SetStep(4);
        }
        break;

    case 3:
        AnimateEntity(D_us_80180868, self);
        angle = self->rotate;
        newEntity = self->ext.beelzebub.parent;
        x = newEntity->posX.i.hi;
        y = newEntity->posY.i.hi;
        x += rcos(angle) * 0x60 >> 0xC;
        y += rsin(angle) * 0x60 >> 0xC;
        dx = x - self->posX.i.hi;
        dy = y - self->posY.i.hi;
        angle = ratan2(dy, dx);
        dist = SquareRoot0((dx * dx) + (dy * dy));
        dist -= 3;
        self->posX.i.hi = x - (dist * rcos(angle) >> 0xC);
        self->posY.i.hi = y - (dist * rsin(angle) >> 0xC);
        self->scaleX = dist + 0x100;
        if (self->scaleX > 0x1C0) {
            self->scaleX = 0x1C0;
        }
        self->scaleY = self->scaleX;
        if (dist < 2) {
            self->drawFlags = ENTITY_DEFAULT;
            SetStep(4);
        }
        break;

    case 4:
        if (!self->step_s) {
            self->ext.beelzebub.timer = 0x80;
            self->hitboxState = 3;
            self->step_s++;
        }
        if (!AnimateEntity(D_us_80180854, self)) {
            self->facingLeft = GetSideToPlayer() & 1;
        }
        angle = self->rotate;
        newEntity = self->ext.beelzebub.parent;
        dx = newEntity->posX.i.hi;
        dy = newEntity->posY.i.hi;
        dx += rcos(angle) * 0x60 >> 0xC;
        dy += rsin(angle) * 0x60 >> 0xC;
        self->posX.i.hi = dx;
        self->posY.i.hi = dy;
        if (!--self->ext.beelzebub.timer) {
            SetStep(5);
        }
        break;

    case 5:
        angle = GetAngleBetweenEntities(self, &PLAYER);
        self->velocityX = rcos(angle) * FIX(2.5) >> 0xC;
        self->velocityY = rsin(angle) * FIX(2.5) >> 0xC;
        if (self->velocityX > 0) {
            self->facingLeft = 0;
        } else {
            self->facingLeft = 1;
        }
        self->flags |= FLAG_DESTROY_IF_OUT_OF_CAMERA;
        self->step++;
        // fallthrough
    case 6:
        MoveEntity();
        AnimateEntity(D_us_80180854, self);
        break;
    }
}

extern EInit D_us_801804C4;

void func_us_80193C2C(Entity* self) {
    Entity* parent;
    u16 angle;
    s32 x, y;

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_801804C4);
        self->ext.beelzebub.angle = Random() * 0x10;
        self->pose = Random() & 1;
        self->poseTimer = Random() & 1;
        Random();
        self->zPriority = 0x92;
        // fallthrough
    case 1:
        parent = self->ext.beelzebub.parent;
        if (parent->flags & FLAG_DEAD) {
            parent = self->ext.beelzebub.parent = parent->ext.beelzebub.parent;
        }
        x = parent->posX.i.hi;
        y = parent->posY.i.hi;
        angle = ratan2(y - self->posY.i.hi, x - self->posX.i.hi);
        self->rotate = angle;
        self->ext.beelzebub.timer = (Random() & 0x1F) + 0x10;
        self->step++;
        // fallthrough
    case 2:
        AnimateEntity(D_us_80180870, self);
        MoveEntity();
        angle = LimitAngleChange(0x18, self->ext.beelzebub.angle, self->rotate);
        self->velocityX = rcos((s16)angle) * 0x18;
        self->velocityY = rsin((s16)angle) * 0x18;
        self->ext.beelzebub.angle = angle;
        if (!--self->ext.beelzebub.timer) {
            self->step--;
        }
        if (g_BossMgrState & BOSS_MGR_DEFEAT) {
            self->step = 3;
        }
        break;

    case 3:
        MoveEntity();
        self->velocityY = FIX(-1.5);
        if (self->posY.i.hi < 0) {
            DestroyEntity(self);
        }
        break;
    }
}

extern EInit D_us_801804B8;

void func_us_80193E24(Entity* self) {
    Collider collider; // unused
    Entity* parent;
    u16 angle;
    s32 x, y;

    if (g_BossMgrState & BOSS_MGR_DEFEAT) {
        self->flags |= FLAG_DEAD;
    }

    if (self->flags & FLAG_DEAD) {
        self->step = 0;
        self->drawFlags = ENTITY_DEFAULT;
        self->pfnUpdate = EntityExplosion;
        self->params = 0;
        return;
    }

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_801804B8);
        self->animCurFrame = 10;
        self->drawFlags = ENTITY_ROTATE;
        self->zPriority = 0x90;
        // fallthrough
    case 1:
        parent = self->ext.beelzebub.parent;
        if (parent->flags & FLAG_DEAD) {
            self->step = 2;
        }
        if (!self->step_s) {
            x = parent->posX.i.hi;
            y = parent->posY.i.hi;
            angle = ratan2(y - self->posY.i.hi, x - self->posX.i.hi);
            self->ext.beelzebub.angle = angle;
            self->ext.beelzebub.timer = (Random() & 0xF) + 4;
            self->step_s++;
        }
        AnimateEntity(D_us_80180878, self);
        MoveEntity();
        angle = LimitAngleChange(0x20, self->rotate, self->ext.beelzebub.angle);
        self->velocityX = rcos((s16)angle) * 4;
        self->velocityY = rsin((s16)angle) * 4;
        self->rotate = angle;
        if (!--self->ext.beelzebub.timer) {
            self->step_s = 0;
            if (!(Random() & 0x7F)) {
                self->step = 2;
            }
        }
        break;

    case 2:
        self->flags |= FLAG_DESTROY_IF_BARELY_OUT_OF_CAMERA;
        MoveEntity();
        self->velocityY += FIX(1.0 / 32);
        if (self->posY.i.hi + g_Tilemap.scrollY.i.hi + 1 > 0x1C0) {
            self->drawFlags = ENTITY_DEFAULT;
            self->velocityX = 0;
            self->velocityY = 0;
            self->posY.i.hi = 0x1BF - g_Tilemap.scrollY.i.hi;
            self->facingLeft = GetSideToPlayer() & 1;
            self->step++;
        }
        break;

    case 3:
        AnimateEntity(D_us_80180878, self);
        MoveEntity();
        if (self->facingLeft) {
            self->velocityX = FIX(-0.25);
        } else {
            self->velocityX = FIX(0.25);
        }
        x = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
        if (self->velocityX > 0) {
            if (x > 0x3D0) {
                x = 0;
            }
        } else if (x < 0xC0) {
            x = 0;
        }
        if (!x) {
            DestroyEntity(self);
        }
        break;
    }
}

extern EInit D_us_801804D0;
// sprite bank 3, see gen/us/sprites.c
extern SpriteParts* sprites_rbo1_2[];

void func_us_80194108(Entity* self) {
    Entity* newEntity;
    SpriteParts* frame;
    s32 bottom;

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_801804D0);
        self->drawFlags = ENTITY_ROTATE;
        self->animCurFrame = self->params;
        self->ext.beelzebub.rotVel = (Random() & 3) + 2;
        PlaySfxPositional(SFX_BO1_UNK_7C7);
        // fallthrough
    case 1:
        MoveEntity();
        self->velocityY += FIX(1.0 / 16);
        self->rotate += self->ext.beelzebub.rotVel;
        frame = sprites_rbo1_2[self->animCurFrame];
        bottom = frame->parts[0].offsety;
        bottom += frame->parts[0].height;
        if (!(g_Timer & 7)) {
            newEntity = AllocEntity(&g_Entities[192], &g_Entities[248]);
            if (newEntity != NULL) {
                CreateEntityFromEntity(E_UNK_1D, self, newEntity);
                newEntity->posY.i.hi +=
                    frame->parts[0].offsety + frame->parts[0].height / 2;
                newEntity->posX.i.hi += (Random() & 0xF) - 8;
                newEntity->params = 1;
                newEntity->zPriority = self->zPriority + 1;
            }
        }
        bottom += self->posY.i.hi + g_Tilemap.scrollY.i.hi;
        if (bottom > 0x1C0) {
            newEntity = AllocEntity(&g_Entities[192], &g_Entities[248]);
            if (newEntity != NULL) {
                CreateEntityFromEntity(E_EXPLOSION, self, newEntity);
                newEntity->posY.i.hi +=
                    frame->parts[0].offsety + frame->parts[0].height / 2;
                newEntity->params = 3;
            }
            func_us_8019D260_from_rcen();
            DestroyEntity(self);
        }
        break;
    }
}

// same as polarPlacePart (src/st/giantbro_helpers.h), without the debug print
void func_us_8019ED80_from_rbo2(Entity* self) {
    s16 angle = self->ext.GH_Props.rotate;
    Entity* src;

    angle += self->ext.GH_Props.unkAC;
    if (g_CurrentEntity->facingLeft) {
        angle = -angle;
    }

    src = self->ext.GH_Props.parent;
    self->posX.val = src->posX.val;
    self->posY.val = src->posY.val;
    self->posX.val -= self->ext.GH_Props.length * rsin(angle) * 16;
    self->posY.val += self->ext.GH_Props.length * rcos(angle) * 16;
    self->ext.GH_Props.unkA8 |= 1;
}

void polarPlacePartsWithAngvel(s16* entOffsets) {
    Entity* ent;

    while (*entOffsets) {
        if (*entOffsets != 0xFF) {
            ent = g_CurrentEntity + *entOffsets;
            ent->ext.GH_Props.rotate += ent->ext.GH_Props.rotVel;
            func_us_8019ED80_from_rbo2(ent);
        }
        entOffsets++;
    }
}

void func_801CDD00(Entity* entity, s16 arg1, s16 arg2) {
    s16 temp_t0 = arg1 - entity->ext.GH_Props.rotate;

    if (temp_t0 > 0x800) {
        temp_t0 = temp_t0 - 0x1000;
    }

    if (temp_t0 < -0x800) {
        temp_t0 = temp_t0 + 0x1000;
    }

    temp_t0 = temp_t0 / arg2;
    entity->ext.GH_Props.rotVel = temp_t0;
    entity->ext.GH_Props.unkA4 = arg1;
}

void func_801CDD80(s16* entOffsets, unkStr_801CDD80* arg1) {
    Entity* var_s1;
    s16* ptr = arg1->unk4;

    while (*entOffsets) {
        if (*entOffsets != 0xFF) {
            var_s1 = g_CurrentEntity + *entOffsets;
            func_801CDD00(var_s1, *ptr, arg1->unk0);
        }
        ptr++;
        entOffsets++;
    }
}

void func_801CDF1C(s16 entIndices[], unkStr_801CDD80* arg1, s32 arg2) {

    arg1 += (u16)g_CurrentEntity->ext.GH_Props.unkB0[arg2];

    if (!g_CurrentEntity->ext.GH_Props.unkB4[arg2]) {
        func_801CDD80(entIndices, arg1);
        g_CurrentEntity->ext.GH_Props.unkB4[arg2] = arg1->unk0;
    }
    if (!--g_CurrentEntity->ext.GH_Props.unkB4[arg2]) {
        arg1++;
        if (!arg1->unk0) {
            g_CurrentEntity->ext.GH_Props.unkB0[arg2] = 0;
        } else {
            ++g_CurrentEntity->ext.GH_Props.unkB0[arg2];
        }
    }
}

void func_801CE1E8(s32 step) {
    s32 i;

    g_CurrentEntity->step = step;
    g_CurrentEntity->step_s = 0;
    g_CurrentEntity->pose = 0;
    g_CurrentEntity->poseTimer = 0;
    for (i = 0; i < 4; i++) {
        g_CurrentEntity->ext.GH_Props.unkB0[i] = 0;
        g_CurrentEntity->ext.GH_Props.unkB4[i] = 0;
    }
}

void func_801CE228() {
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
            func_us_8019ED80_from_rbo2(entity);
        }
        offsets++;
    }
}

static void func_us_8019D260_from_rcen(void) {
    s32 i;
    u8 variant;
    s16 angle;
    Entity* newEntity;

    variant = Random() & 0x3;
    angle = ((Random() & 0xF) << 8) - 0x800;

    for (i = 0; i < 6; i++) {
        newEntity = AllocEntity(&g_Entities[224], &g_Entities[256]);
        if (newEntity != NULL) {
            CreateEntityFromEntity(E_UNK_1D, g_CurrentEntity, newEntity);
            newEntity->ext.et_8019D330.unk89 = 6 - i;
            newEntity->ext.et_8019D330.unk88 = variant;
            newEntity->params = 2;
            newEntity->ext.et_8019D330.unk84 = angle;
            newEntity->zPriority = g_CurrentEntity->zPriority + 1;
        }
    }
}

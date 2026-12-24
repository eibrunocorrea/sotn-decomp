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

extern s32 D_us_80180630;
extern s32 D_us_80180634;
extern BeelzebubPart D_us_8018063C[];
extern s16 D_us_801806F0[];
extern s16 D_us_8018070C[];
extern unkStr_801CDD80 D_us_80180770[];
extern unkStr_801CDD80 D_us_801807D0[];
extern u8 D_us_80180840[];
extern u8 D_us_8018088C[][4];
extern u8 D_us_801808D0[];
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

INCLUDE_ASM("boss/rbo1/nonmatchings/unk_12274", func_us_80192C5C);

INCLUDE_ASM("boss/rbo1/nonmatchings/unk_12274", func_us_80192F84);

extern EInit D_us_801804AC;
extern u8 D_us_80180854[];
extern u8 D_us_80180860[];
extern u8 D_us_80180868[];

void func_us_801936FC(Entity* self) {
    Entity* newEntity;
    s16 angle;
    s32 x, y;
    s32 dx, dy;
    s32 dist;

    self->rotate += 0x10;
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
extern u8 D_us_80180870[];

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
            parent = self->ext.beelzebub.parent =
                parent->ext.beelzebub.parent;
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
        angle =
            LimitAngleChange(0x18, self->ext.beelzebub.angle, self->rotate);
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
extern u8 D_us_80180878[];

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
        angle =
            LimitAngleChange(0x20, self->rotate, self->ext.beelzebub.angle);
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
extern SpriteParts* D_us_801915F0[];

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
        frame = D_us_801915F0[self->animCurFrame];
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

extern EInit g_EInitParticle;
extern EntityConfig D_us_8018094C[];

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

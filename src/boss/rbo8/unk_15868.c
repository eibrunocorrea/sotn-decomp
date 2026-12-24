// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rbo8.h"

void func_801CE3FC(s16* offsets) {
    Entity* entity;
    s32 i;

    for (i = 0; i < 4; i++) {
        entity = g_CurrentEntity + offsets[i];
        polarPlacePart(entity);
    }
    offsets += 4;

    while (*offsets) {
        if (*offsets != 0xFF) {
            entity = g_CurrentEntity + *offsets;
            polarPlacePart(entity);
        }
        offsets++;
    }
}

static void func_us_80195938(void) {
    Primitive* prim;
    Entity* entity;
    s16 angle;
    u16 drawMode;

    prim = g_CurrentEntity->ext.galamoth.prim;
    entity = g_CurrentEntity + 1;
    prim->x0 = entity->posX.i.hi;
    prim->y0 = entity->posY.i.hi;
    entity = g_CurrentEntity + 12;
    prim->x1 = entity->posX.i.hi;
    prim->y1 = entity->posY.i.hi;
    entity = g_CurrentEntity + 15;
    prim->x2 = entity->posX.i.hi;
    prim->y2 = entity->posY.i.hi;
    angle = entity->ext.galamoth.rotate;
    if (g_CurrentEntity->facingLeft) {
        prim->x2 -= (rcos(angle) * 11) >> 12;
    } else {
        prim->x2 += (rcos(angle) * 11) >> 12;
    }
    prim->y2 += (rsin(angle) * 10) >> 12;
    drawMode = prim->drawMode & ~DRAW_COLORS;
    prim->clut = g_CurrentEntity->palette & 0xFFF;
    prim->drawMode = drawMode;
    if (g_CurrentEntity->facingLeft) {
        if (prim->x1 < prim->x2) {
            prim->drawMode = drawMode | DRAW_COLORS;
        }
    } else {
        if (prim->x1 > prim->x2) {
            prim->drawMode = drawMode | DRAW_COLORS;
        }
    }
}

static void func_801D0B40(void) {
    Entity* ent;
    Entity* parent;

    ent = g_CurrentEntity + 7;
    parent = ent->ext.GH_Props.parent;
    ent->ext.GH_Props.rotate = parent->ext.GH_Props.rotate + 0x100;

    ent = g_CurrentEntity + 11;
    parent = ent->ext.GH_Props.parent;
    ent->ext.GH_Props.rotate = parent->ext.GH_Props.rotate + 0x180;
}

extern s32 abs(s32 value);

#include "func_us_80195ad8.h"

s32 func_us_801955F8(Entity* self, s32 facing);
extern EInit g_EInitInteractable;
extern EInit g_EInitGalamothLvl50;
extern s32 D_us_80180C0C;
extern s16 D_us_80180C10[];
extern s8 D_us_80180C88[];
extern largeEnemyBodyParts D_us_80180CD0[];
extern s16 D_us_80180D70[];
extern s16 D_us_80180D90[];
extern s16 D_us_80180DB0[];
extern s16 D_us_80180DD0[];
extern s16 D_us_80180DE8[];
extern s16 D_us_80180E00[];
extern s16 D_us_80180E10[];
extern unkStr_801CDD80 D_us_80180EBC[];
extern unkStr_801CDD80 D_us_80180ECC[];
extern unkStr_801CDD80 D_us_80180F10[];
extern s16 D_us_80180F28[];
extern unkStr_801CDD80 D_us_80180F40[];
extern unkStr_801CDD80 D_us_80181014[];
extern unkStr_801CDD80 D_us_801810E8[];
extern unkStr_801CDD80 D_us_80181120[];
extern unkStr_801CDD80 D_us_801811A8[];
extern s16 D_us_801811D8[];
extern unkStr_801CDD80 D_us_80181208[];
extern unkStr_801CDD80 D_us_80181258[];
extern unkStr_801CDD80 D_us_801812B0[];
extern unkStr_801CDD80 D_us_801812C8[];
extern unkStr_801CDD80 D_us_80181318[];
extern unkStr_801CDD80 D_us_80181378[];
extern unkStr_801CDD80 D_us_801813B0[];
extern unkStr_801CDD80 D_us_801814A8[];
extern unkStr_801CDD80 D_us_801814C8[];
extern unkStr_801CDD80 D_us_80181518[];
extern unkStr_801CDD80 D_us_80181588[];
extern unkStr_801CDD80 D_us_801815DC[];
extern unkStr_801CDD80 D_us_801816D4[];
extern unkStr_801CDD80 D_us_801816EC[];
extern unkStr_801CDD80 D_us_80181714[];
extern unkStr_801CDD80 D_us_80181734[];
extern unkStr_801CDD80 D_us_80181744[];
extern s32 D_us_80181754;

void func_us_80195D80(Entity* self) {
    Entity* ent;
    s16* ptr;
    largeEnemyBodyParts* parts;
    Primitive* prim;
    Entity* part;
    s16 angle;
    s8* hitbox;
    s32 var;
    s32 primIndex;
    s32 dx;
    s32 dy;
    Collider collider;

    FntPrint("step %x\n", self->step);
    FntPrint("step_s %x\n", self->step_s);
    if ((self->step & 1) && (self->hitFlags & 3)) {
        func_801CE1E8(24);
    }
    if ((self->flags & FLAG_DEAD) && (self->step < 32)) {
        for (ptr = D_us_80180D70; *ptr; ptr++) {
            ent = self + *ptr;
            ent->hitboxState = 0;
        }
        self->hitboxState = 0;
        D_us_80180C0C = 1;
        ent = self + 16;
        part = self + 13;
        if (ent->ext.galamoth.hitFloor || part->ext.galamoth.hitFloor) {
            func_801CE1E8(32);
        }
    }

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitGalamothLvl50);
        self->animCurFrame = 7;
        hitbox = D_us_80180C88;
        hitbox += self->animCurFrame * 4;
        self->hitboxOffX = hitbox[0];
        self->hitboxOffY = hitbox[1];
        self->hitboxWidth = hitbox[2];
        self->hitboxHeight = hitbox[3];
        primIndex = g_api.AllocPrimitives(PRIM_GT3, 1);
        if (primIndex == -1) {
            self->step = 0;
            return;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        prim = &g_PrimBuf[primIndex];
        self->ext.galamoth.prim = prim;
        prim->tpage = 0x12;
        prim->clut = 0x200;
        prim->u0 = 0xF9;
        prim->v0 = 2;
        prim->u1 = 0xD1;
        prim->v1 = 0x2B;
        prim->u2 = 0xF9;
        prim->v2 = 0x2B;
        prim->r0 = prim->g0 = prim->b0 = 0x10;
        prim->r1 = prim->g1 = prim->b1 = 0x40;
        prim->r2 = prim->g2 = prim->b2 = 0x40;
        prim->priority = self->zPriority;
        prim->drawMode = DRAW_UNK02;
        /* fallthrough */
    case 1:
        if (UnkCollisionFunc3(D_us_80180C10) & 1) {
            self->facingLeft = (GetSideToPlayer() & 1) ^ 1;
            self->step++;
        }
        break;
    case 2:
        for (parts = D_us_80180CD0, part = self; parts->eArrayOffset; parts++) {
            ent = self + parts->eArrayOffset;
            CreateEntityFromCurrentEntity(E_ID(UNK_17), ent);
            ent->ext.galamoth.length = parts->length;
            ent->ext.galamoth.parent = self + parts->eArrayParentOffset;
            ent->params = parts->params;
            ent->zPriority = self->zPriority + parts->zOffset;
            ent->parent = self;
            ent->nextPart = part;
            part = ent;
        }
        self->nextPart = part;
        self->parent = NULL;
        self->step++;
        /* fallthrough */
    case 3:
        func_801CE228();
        self->ext.galamoth.unk84 = 0;
        func_801CE1E8(4);
        break;
    case 4:
        ptr = D_us_80180DB0;
        self->ext.galamoth.unk8B = 0;
        switch (self->step_s) {
        case 0:
            func_801CDF1C(ptr, D_us_80180EBC, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            polarPlacePartsList(D_us_80180D70);
            self->step_s++;
            break;
        case 1:
            if (self->hitFlags || (D_us_80181754 & 1)) {
                self->step_s++;
            }
            break;
        case 2:
            D_us_80181754 |= 1;
            self->step_s++;
            break;
        case 3:
            func_801CDF1C(ptr, D_us_80180ECC, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            polarPlacePartsList(D_us_80180D70);
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                func_us_80195AD8();
            }
            break;
        }
        break;
    case 5:
        self->ext.galamoth.unk8B = 0;
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180DD0;
        } else {
            ptr = D_us_80180DE8;
        }
        func_801CDF1C(ptr, D_us_80181378, 0);
        func_801CDE10(ptr);
        func_801D0A00(ptr);
        func_801D0B40();
        polarPlacePartsList(D_us_80180D70);
        if (self->ext.galamoth.unkB0[0] > 1) {
            collider.unk18 = 0x1D;
            ent = self + ptr[3];
            func_us_801955A0(ent, &collider);
            if (ent->ext.galamoth.hitFloor) {
                g_api.PlaySfx(SFX_STOMP_HARD_B);
                ent->posY.i.hi += collider.unk18;
                self->ext.galamoth.unk84 ^= 1;
                func_801CE228();
                var = func_us_801955F8(ent, self->facingLeft);
                if (var) {
                    func_801CE1E8(7);
                } else {
                    func_us_80195AD8();
                }
            }
        }
        break;
    case 18:
        self->ext.galamoth.unk8B = 0;
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180D90;
        } else {
            ptr = D_us_80180DB0;
        }
        func_801CDF1C(ptr, D_us_80181014, 0);
        func_801CDE10(ptr);
        func_801D0A00(ptr);
        polarPlacePartsList(D_us_80180D70);
        if (self->ext.galamoth.unkB0[0] == 3 && !self->ext.galamoth.unkB4[0]) {
            self->ext.galamoth.unk84 ^= 1;
        }
        if (self->ext.galamoth.unkB0[0] == 6 && !self->ext.galamoth.unkB4[0]) {
            g_api.ShakeCamera(1);
            g_api.PlaySfx(SFX_START_SLAM_B);
        }
        if (!self->ext.galamoth.unkB0[0] && !self->ext.galamoth.unkB4[0]) {
            func_us_80195AD8();
        }
        break;
    case 7:
        self->ext.galamoth.unk8B = 0;
        if (!self->step_s) {
            self->ext.galamoth.unkB0[0] = 1;
            self->step_s++;
        }
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180E00;
        } else {
            ptr = D_us_80180E10;
        }
        func_801CDF1C(ptr, D_us_801813B0, 0);
        func_801CDE10(ptr);
        func_801D0A00(ptr);
        func_801D0B40();
        polarPlacePartsList(D_us_80180D70);
        if (self->ext.galamoth.unkB0[0] > 1) {
            collider.unk18 = 0x1D;
            ent = self + ptr[3];
            func_us_801955A0(ent, &collider);
            if (ent->ext.galamoth.hitFloor) {
                g_api.PlaySfx(SFX_STOMP_HARD_B);
                ent->posY.i.hi += collider.unk18;
                self->ext.galamoth.unk84 ^= 1;
                func_801CE228();
                var = func_us_801955F8(ent, self->facingLeft ^ 1);
                if (var) {
                    func_801CE1E8(5);
                } else {
                    func_us_80195AD8();
                }
            }
        }
        break;
    case 10:
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180DD0;
        } else {
            ptr = D_us_80180DE8;
        }
        switch (self->step_s) {
        case 0:
            self->step_s++;
            break;
        case 1:
            func_801CDF1C(ptr, D_us_801814A8, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                self->step_s++;
            }
            break;
        case 2:
            if (self->facingLeft) {
                self->velocityX = FIX(3);
            } else {
                self->velocityX = FIX(-3);
            }
            self->velocityY = FIX(-7);
            func_801CE228();
            self->step_s++;
            /* fallthrough */
        case 3:
            MoveEntity();
            self->velocityY += FIX(0.25);
            func_801CDF1C(ptr, D_us_801814C8, 0);
            func_801CDE10(ptr);
            func_801CE3FC(ptr);
            ent = self + ptr[3];
            collider.unk18 = 0x1D;
            func_us_801955A0(ent, &collider);
            if (ent->ext.galamoth.hitFloor) {
                ent->posY.i.hi += collider.unk18;
                self->ext.galamoth.unk84 ^= 1;
                func_801CE228();
                self->step_s = 1;
                var = func_us_801955F8(ent, self->facingLeft);
                if (var) {
                    func_801CE1E8(7);
                } else {
                    func_801CE1E8(7);
                }
            }
            break;
        }
        func_801D0B40();
        polarPlacePartsList(D_us_80180D70);
        break;
    case 26:
        self->ext.galamoth.unk8B = 1;
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180D90;
        } else {
            ptr = D_us_80180DB0;
        }
        func_801CDF1C(ptr, D_us_80181588, 0);
        func_801CDE10(ptr);
        func_801D0A00(ptr);
        func_801D0B40();
        polarPlacePartsList(D_us_80180D70);
        ent = self + ptr[5];
        ent->ext.galamoth.unk88 = 1;
        if (!self->ext.galamoth.unkB0[0] && !self->ext.galamoth.unkB4[0]) {
            self->ext.galamoth.unk8B = 0;
            ent = self + ptr[5];
            ent->ext.galamoth.unk88 = 0;
            func_us_80195AD8();
        }
        if (self->ext.galamoth.unkB0[0] == 3 && !self->ext.galamoth.unkB4[0]) {
            g_api.PlaySfx(SFX_MEDUSA_WEAPON_SWING);
        }
        break;
    case 9:
        switch (self->step_s) {
        case 0:
            if (self->ext.galamoth.unk84 == 1) {
                ptr = D_us_80180D90;
            } else {
                ptr = D_us_80180DB0;
            }
            func_801CDF1C(ptr, D_us_80180F10, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            if (!self->ext.galamoth.unkB0[0] && !self->ext.galamoth.unkB4[0]) {
                self->ext.galamoth.unk8A = 4;
                self->step_s++;
            }
            break;
        case 1:
            ent = self + 3;
            part = &PLAYER;
            dx = part->posX.i.hi - ent->posX.i.hi;
            dy = part->posY.i.hi - ent->posY.i.hi;
            angle = ratan2(-dx, dy);
            if (self->facingLeft) {
                angle = -angle;
            }
            if (angle > ROT(157.5)) {
                angle = ROT(157.5);
            }
            if (angle < ROT(45)) {
                angle = ROT(45);
            }
            ent = self + 8;
            func_801CDD00(ent, angle, 12);
            ent = self + 10;
            func_801CDD00(ent, angle, 12);
            ent = self + 11;
            func_801CDD00(ent, angle, 12);
            ent = self + 2;
            angle -= ROT(90);
            func_801CDD00(ent, angle, 12);
            angle /= 2;
            ent = self + 3;
            func_801CDD00(ent, angle, 12);
            self->ext.galamoth.timer = 12;
            self->step_s++;
            /* fallthrough */
        case 2:
            ptr = D_us_80180F28;
            polarPlacePartsWithAngvel(ptr);
            if (!--self->ext.galamoth.timer) {
                self->step_s++;
            }
            break;
        case 3:
            ptr = D_us_80180F28;
            func_801CDF1C(ptr, D_us_80180F40, 0);
            func_801CDE10(ptr);
            if (!self->ext.galamoth.unkB0[0] && !self->ext.galamoth.unkB4[0]) {
                if (!--self->ext.galamoth.unk8A) {
                    func_us_80195AD8();
                } else {
                    self->step_s = 1;
                }
            }
            break;
        }
        polarPlacePartsList(D_us_80180D70);
        break;
    case 11:
        self->ext.galamoth.unk8B = 0;
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180DD0;
        } else {
            ptr = D_us_80180DE8;
        }
        func_801CDF1C(ptr, D_us_80181518, 0);
        func_801CDE10(ptr);
        func_801D0A00(ptr);
        func_801D0B40();
        polarPlacePartsList(D_us_80180D70);
        if (!self->ext.galamoth.unkB4[0]) {
            self->facingLeft ^= 1;
            func_us_80195AD8();
        }
        break;
    case 12:
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180D90;
        } else {
            ptr = D_us_80180DB0;
        }
        switch (self->step_s) {
        case 0:
            self->ext.galamoth.unk8B = 0;
            func_801CDF1C(ptr, D_us_801810E8, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            self->ext.galamoth.timer = 0x20;
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                self->step_s++;
            }
            /* fallthrough */
        case 1:
            if (!(g_Timer % 5)) {
                ent = AllocEntity(&g_Entities[224], &g_Entities[256]);
                if (ent != NULL) {
                    CreateEntityFromCurrentEntity(E_ID(UNK_18), ent);
                    ent->ext.galamoth.parent = self + 7;
                }
            }
            if (!--self->ext.galamoth.timer) {
                self->ext.galamoth.timer = 0x100;
                self->ext.galamoth.unk8B = 1;
                self->step_s++;
            }
            break;
        case 2:
            if (!(self->ext.galamoth.timer & 0x1F)) {
                g_api.PlaySfx(SFX_EXPLODE_B);
                ent = AllocEntity(&g_Entities[160], &g_Entities[192]);
                if (ent != NULL) {
                    part = self + 7;
                    CreateEntityFromEntity(E_ID(UNK_19), part, ent);
                }
            }
            if (!--self->ext.galamoth.timer) {
                self->ext.galamoth.unk8B = 0;
                self->step_s++;
            }
            break;
        case 3:
            func_801CDF1C(ptr, D_us_80181120, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                func_us_80195AD8();
            }
            break;
        }
        polarPlacePartsList(D_us_80180D70);
        break;
    case 14:
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180D90;
        } else {
            ptr = D_us_80180DB0;
        }
        switch (self->step_s) {
        case 0:
            self->ext.galamoth.unk8B = 0;
            func_801CDF1C(ptr, D_us_801811A8, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            self->ext.galamoth.timer = 0x20;
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                self->step_s++;
            }
            if (!self->ext.galamoth.unkB4[0] &&
                self->ext.galamoth.unkB0[0] == 3) {
                g_api.PlaySfx(SFX_BOSS_WING_FLAP);
            }
            /* fallthrough */
        case 1:
            if (!(g_Timer % 5)) {
                ent = AllocEntity(&g_Entities[224], &g_Entities[256]);
                if (ent != NULL) {
                    CreateEntityFromCurrentEntity(E_ID(UNK_18), ent);
                    ent->ext.galamoth.parent = self + 7;
                }
            }
            if (!--self->ext.galamoth.timer) {
                g_api.PlaySfx(SFX_GALAMOTH_ELECTRICITY);
                self->ext.galamoth.unk8B = 1;
                self->ext.galamoth.timer = 0x100;
                self->step_s++;
            }
            break;
        case 2:
            ptr = D_us_801811D8;
            func_801CDF1C(ptr, D_us_80181208, 0);
            polarPlacePartsWithAngvel(ptr);
            if (!(self->ext.galamoth.timer & 0xF)) {
                ent = AllocEntity(&g_Entities[160], &g_Entities[192]);
                if (ent != NULL) {
                    part = self + 7;
                    CreateEntityFromEntity(E_ID(UNK_1A), part, ent);
                    ent->facingLeft = self->facingLeft;
                }
            }
            if (!(self->ext.galamoth.timer & 0x1F)) {
                g_api.PlaySfx(SFX_GALAMOTH_ELECTRICITY);
            }
            if (!--self->ext.galamoth.timer) {
                func_801CE228();
                self->ext.galamoth.timer = 0x80;
                self->step_s++;
            }
            break;
        case 3:
            ptr = D_us_801811D8;
            func_801CDF1C(ptr, D_us_80181208, 0);
            polarPlacePartsWithAngvel(ptr);
            if (!(self->ext.galamoth.timer & 0x1F)) {
                g_api.PlaySfx(SFX_GALAMOTH_ELECTRICITY);
            }
            if (!--self->ext.galamoth.timer) {
                func_801CE228();
                self->ext.galamoth.unk8B = 0;
                self->step_s++;
            }
            break;
        case 4:
            func_801CDF1C(ptr, D_us_80181258, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                func_us_80195AD8();
            }
            break;
        }
        polarPlacePartsList(D_us_80180D70);
        break;
    case 24:
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180D90;
        } else {
            ptr = D_us_80180DB0;
        }
        func_801CDF1C(ptr, D_us_801815DC, 0);
        func_801CDE10(ptr);
        func_801D0A00(ptr);
        polarPlacePartsList(D_us_80180D70);
        self->ext.galamoth.unk8B = 1;
        if (!self->ext.galamoth.unkB0[0] && !self->ext.galamoth.unkB4[0]) {
            self->ext.galamoth.unk8B = 0;
            func_us_80195AD8();
        }
        break;
    case 22:
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180D90;
        } else {
            ptr = D_us_80180DB0;
        }
        switch (self->step_s) {
        case 0:
            self->ext.galamoth.unk8B = 0;
            func_801CDF1C(ptr, D_us_801812B0, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            if (!(g_Timer % 5)) {
                ent = AllocEntity(&g_Entities[224], &g_Entities[256]);
                if (ent != NULL) {
                    CreateEntityFromCurrentEntity(E_ID(UNK_18), ent);
                    ent->ext.galamoth.parent = self + 7;
                }
            }
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                self->step_s++;
            }
            break;
        case 1:
            ent = self + 20;
            DestroyEntity(ent);
            CreateEntityFromCurrentEntity(E_ID(UNK_1C), ent);
            ent->facingLeft = self->facingLeft;
            ent->ext.galamoth.parent = self + 7;
            ent->params = 0;
            ent = self + 21;
            DestroyEntity(ent);
            CreateEntityFromCurrentEntity(E_ID(UNK_1C), ent);
            ent->facingLeft = self->facingLeft;
            ent->ext.galamoth.parent = self + 11;
            ent->params = 1;
            g_api.PlaySfx(SFX_GALAMOTH_ELECTRICITY);
            self->step_s++;
            /* fallthrough */
        case 2:
            if (!(g_Timer % 5)) {
                g_api.PlaySfx(SFX_GALAMOTH_ELECTRICITY);
                ent = AllocEntity(&g_Entities[224], &g_Entities[256]);
                if (ent != NULL) {
                    CreateEntityFromCurrentEntity(E_ID(UNK_18), ent);
                    ent->ext.galamoth.parent = self + 7;
                }
            }
            func_801CDF1C(ptr, D_us_801812C8, 0);
            func_801CDE10(ptr);
            self->ext.galamoth.timer++;
            ent = self + 1;
            if (self->ext.galamoth.timer & 1) {
                ent->ext.galamoth.rotate += ROT(2.109375);
            } else {
                ent->ext.galamoth.rotate -= ROT(2.109375);
            }
            func_801D0A00(ptr);
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                ent = self + 1;
                ent->ext.galamoth.rotate = 0;
                self->ext.galamoth.unk8B = 1;
                self->step_s++;
            }
            break;
        case 3:
            func_801CDF1C(ptr, D_us_80181318, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            if (self->ext.galamoth.unkB4[0] &&
                self->ext.galamoth.unkB0[0] == 1) {
                ent = self + 21;
                ent->ext.galamoth.unk88 = 1;
                ent = self + 20;
                ent->ext.galamoth.unk88 = 1;
            }
            if (!(g_Timer & 0x1F)) {
                g_api.PlaySfx(SFX_THUNDER_B);
            }
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                g_api.PlaySfx(SFX_EXPLODE_FAST_B);
                self->step_s++;
            }
            break;
        case 4:
            self->ext.galamoth.unk8B = 0;
            func_us_80195AD8();
            break;
        }
        polarPlacePartsList(D_us_80180D70);
        break;
    case 32:
        self->ext.galamoth.unk8B = 1;
        if (self->ext.galamoth.unk84 == 1) {
            ptr = D_us_80180D90;
        } else {
            ptr = D_us_80180DB0;
        }
        self->ext.galamoth.timer++;
        ent = self + 1;
        if (self->ext.galamoth.timer & 1) {
            ent->ext.galamoth.rotate += ROT(2.109375);
        } else {
            ent->ext.galamoth.rotate -= ROT(2.109375);
        }
        if (!(g_Timer & 0x1F)) {
            g_api.PlaySfx(SFX_EXPLODE_B);
        }
        switch (self->step_s) {
        case 0:
            ent = self + 2;
            ent->step_s = 0;
            ent->step = 32;
            ent->ext.galamoth.unk8D = 1;
            D_us_80181754 |= 2;
            self->step_s = 2;
            break;
        case 1:
            func_801CDF1C(ptr, D_us_801816D4, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            polarPlacePartsList(D_us_80180D70);
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                self->ext.galamoth.unk84 = 1;
                self->step_s++;
            }
            break;
        case 2:
            func_801CDF1C(ptr, D_us_801816EC, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            polarPlacePartsList(D_us_80180D70);
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                g_api.PlaySfx(SFX_BOSS_LARGE_FLAMES);
                g_api.PlaySfx(SFX_BO1_UNK_7C7);
                ent = self + 2;
                ent->ext.galamoth.unk8C = 1;
                ent = self + 4;
                ent->step = 32;
                ent->ext.galamoth.unk8D = 1;
                ent = self + 6;
                ent->step = 32;
                ent = self + 7;
                ent->step = 32;
                self->step_s++;
            }
            break;
        case 3:
            func_801CDF1C(ptr, D_us_80181714, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            polarPlacePartsList(D_us_80180D70);
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                g_api.PlaySfx(SFX_BOSS_LARGE_FLAMES);
                g_api.PlaySfx(SFX_BO1_UNK_7C7);
                ent = self + 4;
                ent->ext.galamoth.unk8C = 1;
                ent = self + 6;
                ent->ext.galamoth.unk8C = 1;
                ent = self + 7;
                ent->ext.galamoth.unk8C = 1;
                ent = self + ptr[2];
                ent->step = 32;
                ent->ext.galamoth.unk8D = 1;
                ent->ext.galamoth.unk8E = 1;
                ent = self + ptr[3];
                ent->step = 32;
                ent = self + ptr[5];
                ent->step = 32;
                self->step_s++;
            }
            break;
        case 4:
            func_801CDF1C(ptr, D_us_80181734, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            polarPlacePartsList(D_us_80180D70);
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                g_api.PlaySfx(SFX_BOSS_LARGE_FLAMES);
                g_api.PlaySfx(SFX_BO1_UNK_7C7);
                ent = self + ptr[2];
                ent->ext.galamoth.unk8C = 1;
                ent = self + ptr[3];
                ent->ext.galamoth.unk8C = 1;
                ent = self + ptr[5];
                ent->ext.galamoth.unk8C = 1;
                ent = self + 8;
                ent->step = 32;
                ent->ext.galamoth.unk8D = 1;
                ent->ext.galamoth.unk8E = 1;
                ent = self + 10;
                ent->step = 32;
                ent = self + 11;
                ent->step = 32;
                prim = self->ext.galamoth.prim;
                prim->drawMode = DRAW_HIDE;
                self->step_s++;
            }
            break;
        case 5:
            func_801CDF1C(ptr, D_us_80181744, 0);
            func_801CDE10(ptr);
            func_801D0A00(ptr);
            polarPlacePartsList(D_us_80180D70);
            if (!self->ext.galamoth.unkB4[0] && !self->ext.galamoth.unkB0[0]) {
                g_api.PlaySfx(SFX_BOSS_LARGE_FLAMES);
                ent = self + 8;
                ent->ext.galamoth.unk8C = 1;
                ent = self + 10;
                ent->ext.galamoth.unk8C = 1;
                ent = self + 11;
                ent->ext.galamoth.unk8C = 1;
                self->step_s++;
            }
            break;
        case 6:
            for (ptr = D_us_80180D70; *ptr; ptr++) {
                ent = self + *ptr;
                ent->drawFlags |= ENTITY_OPACITY;
            }
            self->drawFlags |= ENTITY_OPACITY;
            self->opacity = 0x80;
            ent = self + 3;
            ent->step = 32;
            ent = self + 1;
            ent->step = 32;
            ent->ext.galamoth.unk8D = 1;
            ent->ext.galamoth.unk8E = 1;
            ent = self + 12;
            ent->step = 32;
            self->step_s++;
            /* fallthrough */
        case 7:
            self->opacity -= 2;
            for (ptr = D_us_80180D70; *ptr; ptr++) {
                ent = self + *ptr;
                ent->opacity = self->opacity;
            }
            if (!self->opacity) {
                self->step_s++;
            }
            break;
        case 8:
            self->palette = PAL_FLAG(0x20A);
            self->step_s++;
            /* fallthrough */
        case 9:
            if (!(self->ext.galamoth.timer & 7)) {
                self->palette++;
            }
            self->posY.i.hi++;
            for (ptr = D_us_80180D70; *ptr; ptr++) {
                ent = self + *ptr;
                ent->palette = self->palette;
                ent->posY.val += FIX(0.25);
            }
            if (self->palette >= PAL_FLAG(0x217)) {
                self->step_s++;
            }
            break;
        case 10:
            for (ptr = D_us_80180D70; *ptr; ptr++) {
                ent = self + *ptr;
                DestroyEntity(ent);
            }
            g_api.PlaySfx(SFX_EXPLODE_A);
            D_us_80181754 |= 4;
            DestroyEntity(self);
            return;
        case 11:
            return;
        }
        break;
    }
    func_us_80195938();
    for (ptr = D_us_80180D70; *ptr; ptr++) {
        ent = self + *ptr;
        ent->facingLeft = self->facingLeft;
        ent->ext.galamoth.unkA8 = 0;
    }
    D_8006C384.y = self->ext.galamoth.unkB0[0];
    D_8006C38C.y = self->ext.galamoth.unkB4[0];
}

extern EInit g_EInitGalamothLvl0;
extern s8 D_us_80180C88[];

void func_us_80197B1C(Entity* self) {
    Collider collider;
    Entity* ent;
    s8* hitbox;
    s16 angle;
    s16 angle2;
    s32 length;
    s32 offY;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitGalamothLvl50);
        if (self->params == 9) {
            InitializeEntity(g_EInitGalamothLvl0);
        }
        if (self->params == 3 || self->params == 0x10) {
            self->hitboxState = 1;
        }
        self->animCurFrame = self->params;
        self->drawFlags |= ENTITY_ROTATE;
        hitbox = D_us_80180C88;
        hitbox += self->animCurFrame * 4;
        self->hitboxWidth = hitbox[2];
        self->hitboxHeight = hitbox[3];
        self->step = 1;
        break;

    case 1:
        angle = self->ext.galamoth.rotate;
        self->rotate = angle;
        offY = D_us_80180C88[self->animCurFrame * 4 + 1];
        self->hitboxOffX = (-offY * rsin(angle)) >> 12;
        self->hitboxOffY = (offY * rcos(angle)) >> 12;
        if (self->ext.galamoth.unk89) {
            self->ext.galamoth.unk89 = 0;
            self->facingLeft ^= 1;
            self->rotate = -self->rotate;
        }
        break;

    case 32:
        switch (self->step_s) {
        case 0:
            if (!(g_Timer & 7)) {
                ent = AllocEntity(&g_Entities[160], &g_Entities[256]);
                if (ent != NULL) {
                    CreateEntityFromEntity(
                        self->ext.galamoth.unk8D ? E_ID(MINOTAUR_SPIT_LIQUID)
                                                 : E_ID(UNK_20),
                        self, ent);
                    ent->zPriority = self->zPriority + 1;
                    ent->rotate = self->rotate;
                    ent->facingLeft = self->facingLeft;
                    do {
                        length = self->ext.galamoth.length;
                        angle2 = self->ext.galamoth.rotate;
                        length = -length;
                        if (self->facingLeft) {
                            angle2 = -angle2;
                        }
                    } while (0);
                    ent->posX.val -= (length * rsin(angle2)) << 4;
                    ent->posY.val += (length * rcos(angle2)) << 4;
                    if (self->ext.galamoth.unk8E) {
                        ent->rotate += ROT(180);
                    }
                }
            }
            self->rotate = self->ext.galamoth.rotate;
            if (self->ext.galamoth.unk8C) {
                self->step_s++;
            }
            break;

        case 1:
            ent = AllocEntity(&g_Entities[64], &g_Entities[256]);
            if (ent != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1F), self, ent);
                ent->params = self->animCurFrame;
                ent->facingLeft = self->facingLeft;
                ent->rotate = self->rotate;
            }
            self->animCurFrame = 0;
            self->step_s++;
            if (!self->ext.galamoth.unk8D) {
                self->step_s++;
            }
            /* fall through */
        case 2:
            if (!(g_Timer & 3)) {
                ent = AllocEntity(&g_Entities[160], &g_Entities[256]);
                if (ent != NULL) {
                    CreateEntityFromEntity(
                        E_ID(MINOTAUR_SPIT_LIQUID), self, ent);
                    ent->zPriority = self->zPriority + 1;
                    ent->rotate = self->ext.galamoth.rotate;
                    ent->facingLeft = self->facingLeft;
                    do {
                        length = self->ext.galamoth.length;
                        angle2 = self->ext.galamoth.rotate;
                        length = -length;
                        if (self->facingLeft) {
                            angle2 = -angle2;
                        }
                    } while (0);
                    ent->posX.val -= (length * rsin(angle2)) << 4;
                    ent->posY.val += (length * rcos(angle2)) << 4;
                    if (self->ext.galamoth.unk8E) {
                        ent->rotate += ROT(180);
                    }
                }
            }
            break;
        }
        break;
    }

    switch (self->animCurFrame) {
    case 5:
    case 12:
        collider.unk18 = 0x1D;
        func_us_801955A0(self, &collider);
        break;

    case 6:
    case 13:
        ent = self->ext.galamoth.parent;
        if (ent->ext.galamoth.hitFloor == 2) {
            self->ext.galamoth.rotate = ROT(45);
        } else if (ent->ext.galamoth.hitFloor == 4) {
            self->ext.galamoth.rotate = ROT(-45);
        } else if (ent->ext.galamoth.hitFloor == 1) {
            self->ext.galamoth.rotate = 0;
        }
        if (self->ext.galamoth.unk88) {
            angle = self->rotate;
            self->hitboxOffX += -(rsin(angle) * 16) >> 12;
            self->hitboxOffY += (rcos(angle) * 16) >> 12;
            self->attack = g_api.enemyDefs[ENEMY_GALAMOTH_UNK_CA].attack;
            self->attackElement =
                g_api.enemyDefs[ENEMY_GALAMOTH_UNK_CA].attackElement;
        } else {
            self->attack = g_api.enemyDefs[ENEMY_GALAMOTH].attack;
            self->attackElement =
                g_api.enemyDefs[ENEMY_GALAMOTH].attackElement;
        }
        FntPrint("attack %x\n", self->attackElement);
        break;

    case 9:
    case 17:
        ent = self - 2;
        if (ent->ext.galamoth.unk8B) {
            self->animCurFrame = 0x11;
        } else {
            self->animCurFrame = 9;
        }
        break;
    }
}

void func_us_801980E4(Entity* self) {
    Entity* source;

    if (D_us_80180C0C != 0) {
        DestroyEntity(self);
        return;
    }

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitGalamothLvl50);
        self->hitboxState = 0;
        self->animCurFrame = 0x10;
        self->blendMode = BLEND_ADD | BLEND_TRANSP;
        self->drawFlags = ENTITY_SCALEY | ENTITY_SCALEX;
        self->scaleX = self->scaleY = 0x100;
        self->drawFlags |= ENTITY_OPACITY;
        self->opacity = 0xC0;
        self->drawFlags |= ENTITY_ROTATE;
        /* fall through */
    case 1:
        if (g_Timer & 1) {
            self->palette = PAL_FLAG(0x206);
        } else {
            self->palette = PAL_FLAG(0x207);
        }
        source = self->ext.galamoth.parent;
        self->facingLeft = source->facingLeft;
        self->rotate = source->rotate;
        self->posX.i.hi = source->posX.i.hi;
        self->posY.i.hi = source->posY.i.hi;
        self->scaleX = self->scaleY += 0x20;
        self->opacity -= 8;
        if (!self->opacity) {
            DestroyEntity(self);
        }
        break;
    }
}

extern EInit D_us_80180A8C;
extern u8 D_us_80180C20[];

void func_us_80198210(Entity* self) {
    Entity* entities;
    s16 angle;

    if ((self->flags & FLAG_DEAD) || D_us_80180C0C != 0) {
        self->velocityX = 0;
        self->velocityY = 0;
    }

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180A8C);
        self->blendMode = BLEND_ADD | BLEND_TRANSP;
        entities = g_Entities;
        angle = GetAngleBetweenEntities(self, entities);
        self->velocityX = rcos(angle) * 0x140;
        self->velocityY = rsin(angle) * 0x140;
        /* fall through */

    case 1:
        AnimateEntity(D_us_80180C20, self);
        MoveEntity();
        self->velocityX -= self->velocityX / 0x10;
        self->velocityY -= self->velocityY / 0x10;
        if (abs(self->velocityX) < 0x4000 && abs(self->velocityY) < 0x4000) {
            self->drawFlags = ENTITY_SCALEY | ENTITY_SCALEX;
            self->scaleX = self->scaleY = 0x100;
            self->hitboxState = 0;
            self->step++;
        }
        break;

    case 2:
        AnimateEntity(D_us_80180C20, self);
        self->scaleX = self->scaleY -= 0x10;
        if (!self->scaleX) {
            DestroyEntity(self);
        }
        break;
    }
}

void func_us_801983EC(Entity* self) {
    Primitive* prim;
    Primitive* primTwo;
    s32 posX;
    Entity* entity;
    s32 posY;
    s16 tempAngle;
    s16 boltAngle;
    s32 i;
    u8 closeToTarget;
    s16 angle;
    s32 primIndex;
    s32 sp34;

    if (D_us_80180C0C != 0) {
        DestroyEntity(self);
        return;
    }

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitInteractable);
        self->ext.galamothLightning.reach = -0x80;
        primIndex = g_api.AllocPrimitives(PRIM_GT4, 0x28);
        if (primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        prim = &g_PrimBuf[primIndex];
        self->ext.galamothLightning.prim = prim;
        self->ext.galamothLightning.primTwo = prim;

        i = 0;
        while (prim != NULL) {
            prim->tpage = 0x1A;
            prim->clut = 0x194;
            prim->u0 = prim->u1 = (i * 0x10) + 0x90;
            prim->u2 = prim->u3 = prim->u0 + 0x10;
            prim->v0 = prim->v2 = 0xD0;
            prim->v1 = prim->v3 = 0xC0;
            PGREY(prim, 0) = 0x50;
            LOW(prim->r1) = LOW(prim->r0);
            LOW(prim->r2) = LOW(prim->r0);
            LOW(prim->r3) = LOW(prim->r0);
            prim->priority = self->zPriority - 1;
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;

            if (++i > 5) {
                i = 0;
            }
        }
        // fallthrough
    case 1:
        prim = self->ext.galamothLightning.prim;
        prim->x0 = self->posX.i.hi;
        prim->y0 = self->posY.i.hi;
        prim->x1 = prim->x0;
        prim->y1 = prim->y1 - 0x10;
        prim->x2 = self->posX.i.hi;
        prim->y2 = self->posY.i.hi;
        prim->x3 = prim->x2;
        prim->y3 = prim->y2 - 0x10;
        self->ext.galamothLightning.primTwo = prim;
        self->ext.galamothLightning.boltAngle = ROT(270);
        self->ext.galamothLightning.segmentsBeforeAim = 0;
        self->step++;
        // fallthrough
    case 2:
        for (i = 0; i < 6; i++) {
            prim = self->ext.galamothLightning.primTwo;
            boltAngle = self->ext.galamothLightning.boltAngle;
            if (self->facingLeft) {
                posX = self->posX.i.hi + self->ext.galamothLightning.reach;
            } else {
                posX = self->posX.i.hi - self->ext.galamothLightning.reach;
            }
            posY = 0x1C0 - g_Tilemap.scrollY.i.hi;
            posX = posX - prim->x2;
            posY = posY - prim->y2;

            if (posY < 0) {
                prim->y2 = prim->y3 = 0x1C0 - g_Tilemap.scrollY.i.hi;
                self->step = 3;
                return;
            }

            if (abs(posX) < 0x40 && abs(posY) < 0x40) {
                closeToTarget = true;
            } else {
                closeToTarget = false;
            }

            if (!self->ext.galamothLightning.segmentsBeforeAim) {
                self->ext.galamothLightning.segmentsBeforeAim = 4;

                if (closeToTarget) {
                    self->ext.galamothLightning.segmentsBeforeAim = 2;
                }

                angle = ratan2(-posY, posX);
                tempAngle = angle - boltAngle;
                if (tempAngle > ROT(180)) {
                    tempAngle = tempAngle - ROT(360);
                }

                if (tempAngle < ROT(-180)) {
                    tempAngle = tempAngle + ROT(360);
                }

                if (!closeToTarget) {
                    tempAngle /= 4;
                } else {
                    tempAngle /= 2;
                }
                self->ext.galamothLightning.angleStep = tempAngle;
            }

            boltAngle += self->ext.galamothLightning.angleStep;
            if (!closeToTarget) {
                boltAngle += (0xC0 - ((Random() & 3) << 7));
            }
            boltAngle &= 0xFFF;

            primTwo = prim->next;
            if (primTwo == NULL) {
                self->step = 3;
                return;
            }

            LOW(primTwo->x0) = LOW(prim->x2);
            LOW(primTwo->x1) = LOW(prim->x3);
            self->ext.galamothLightning.boltAngle = boltAngle;
            self->ext.galamothLightning.primTwo = primTwo;
            posX = (rcos(boltAngle) * 0xC) >> 0xC;
            posY = -((rsin(boltAngle) * 0xC) >> 0xC);
            primTwo->x2 = primTwo->x0 + posX;
            primTwo->y2 = primTwo->y0 + posY;

            tempAngle = boltAngle - ROT(90);
            sp34 = 0x10;
            posX = (sp34 * rcos(tempAngle)) >> 0xC;
            posY = -((sp34 * rsin(tempAngle)) >> 0xC);
            primTwo->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS |
                                DRAW_UNK02 | DRAW_TRANSP;
            posX = primTwo->x3 = primTwo->x2 + posX;
            posY = primTwo->y3 = primTwo->y2 + posY;

            entity = &PLAYER;
            posX = posX - entity->posX.i.hi;
            posY = posY - entity->posY.i.hi;

            if (abs(posX) < 12 && abs(posY) < 12) {
                entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
                if (entity != NULL) {
                    CreateEntityFromCurrentEntity(E_ID(UNK_1D), entity);
                    entity->posX.i.hi = primTwo->x3;
                    entity->posY.i.hi = primTwo->y3;
                }
            }
            self->ext.galamothLightning.segmentsBeforeAim--;
        }
        break;

    case 3:
        prim = self->ext.galamothLightning.prim;
        while (prim != NULL) {
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        self->ext.galamothLightning.reach += 8;
        self->step = 1;
        if (self->ext.galamothLightning.reach > 0x80) {
            DestroyEntity(self);
        }
        break;
    }
}

void func_us_80198964(Entity* self) {
    Entity* entity;
    s32 i;
    s32 x;

    entity = self->ext.galamoth.parent;
    if (entity->entityId != E_ID(UNK_17)) {
        DestroyEntity(self);
        return;
    }

    if (D_us_80180C0C != 0) {
        DestroyEntity(self);
        return;
    }

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitInteractable);
        if (!self->params) {
            for (i = 0; i < 6; i++) {
                entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
                if (entity != NULL) {
                    CreateEntityFromCurrentEntity(E_ID(UNK_1B), entity);
                    entity->ext.galamothLightning.sourceOrb = self;
                    entity->facingLeft = self->facingLeft;
                    entity->params = i;
                }
            }
        }
        /* fall through */
    case 1:
        entity = self->ext.galamoth.parent;
        self->posX.i.hi = entity->posX.i.hi;
        self->posY.i.hi = entity->posY.i.hi;
        if (self->ext.galamoth.unk88) {
            self->step++;
        }
        break;

    case 2:
        if (self->facingLeft) {
            self->velocityX = FIX(6);
        } else {
            self->velocityX = FIX(-6);
        }
        self->velocityY = 0;
        self->step++;
        /* fall through */
    case 3:
        MoveEntity();
        self->velocityX += self->velocityX / 128;
        x = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
        if (x < -0x40 || x > 0x240) {
            DestroyEntity(self);
        }
        break;
    }
}

void func_us_8019C7B8_from_rcen(Entity* self) {
    Primitive* prim;
    Primitive* primTwo;
    s32 posX;
    Entity* entity;
    s32 posY;
    s16 tempAngle;
    s16 boltAngle;
    s32 i;
    u8 closeToTarget;
    s16 angle;
    s32 primIndex;
    s32 sp34;

    if (D_us_80180C0C != 0) {
        DestroyEntity(self);
        return;
    }

    entity = self->ext.galamothLightning.sourceOrb;
    self->posX.i.hi = entity->posX.i.hi;
    self->posY.i.hi = entity->posY.i.hi;
    self->ext.galamothLightning.unk88 = entity->ext.galamoth.unk88;
    if (entity->entityId != E_ID(UNK_1C)) {
        DestroyEntity(self);
        return;
    }

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitInteractable);
        primIndex = g_api.AllocPrimitives(PRIM_GT4, 0x10);
        if (primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        prim = &g_PrimBuf[primIndex];
        self->ext.galamothLightning.prim = prim;
        self->ext.galamothLightning.primTwo = prim;

        i = 0;
        while (prim != NULL) {
            prim->tpage = 0x1A;
            prim->clut = 0x194;
            prim->u0 = prim->u1 = (i * 0x10) + 0x90;
            prim->u2 = prim->u3 = prim->u0 + 0x10;
            prim->v0 = prim->v2 = 0xD0;
            prim->v1 = prim->v3 = 0xC0;
            PGREY(prim, 0) = 0x50;
            LOW(prim->r1) = LOW(prim->r0);
            LOW(prim->r2) = LOW(prim->r0);
            LOW(prim->r3) = LOW(prim->r0);
            prim->priority = self->zPriority - 1;
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;

            if (++i > 5) {
                i = 0;
            }
        }
        // fallthrough
    case 1:
        prim = self->ext.galamothLightning.prim;
        prim->x0 = self->posX.i.hi;
        prim->y0 = self->posY.i.hi;
        prim->x1 = prim->x0;
        prim->y1 = prim->y1 - 0x10;
        prim->x2 = self->posX.i.hi;
        prim->y2 = self->posY.i.hi;
        prim->x3 = prim->x2;
        prim->y3 = prim->y2 - 0x10;
        self->ext.galamothLightning.primTwo = prim;

        self->ext.galamothLightning.boltAngle = Random() * 0x10;
        if (self->ext.galamothLightning.unk88) {
            if (self->facingLeft) {
                self->ext.galamothLightning.boltAngle = 0x100;
                self->ext.galamothLightning.boltAngle += self->params << 7;
                self->ext.galamothLightning.boltAngle += Random() * 2;
            } else {
                self->ext.galamothLightning.boltAngle = 0x700;
                self->ext.galamothLightning.boltAngle -= self->params << 7;
                self->ext.galamothLightning.boltAngle -= Random() * 2;
            }
        }

        while (prim != NULL) {
            PGREY(prim, 0) = 0x50;
            if (self->ext.galamothLightning.unk88) {
                PGREY(prim, 0) = 0x50 - (self->params * 8);
            }
            LOW(prim->r1) = LOW(prim->r0);
            LOW(prim->r2) = LOW(prim->r0);
            LOW(prim->r3) = LOW(prim->r0);
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        self->ext.galamothLightning.segmentsBeforeAim = 0;
        self->step++;
        // fallthrough
    case 2:
        // nb. loop indefinitely until break
        for (i = 0;; i = i + 1) {
            prim = self->ext.galamothLightning.primTwo;
            boltAngle = self->ext.galamothLightning.boltAngle;
            entity = self->ext.galamothLightning.sourceOrb;
            entity++;
            posX = entity->posX.i.hi;
            posY = entity->posY.i.hi;
            posX = posX - prim->x2;
            posY = posY - prim->y2;

            if (abs(posX) < 0x10 && abs(posY) < 0x10) {
                self->step = 1;
                return;
            }

            if (!self->ext.galamothLightning.unk88) {
                if (abs(posX) < 0x20 && abs(posY) < 0x20) {
                    closeToTarget = true;
                } else {
                    closeToTarget = false;
                }
            }

            if (!self->ext.galamothLightning.segmentsBeforeAim) {
                self->ext.galamothLightning.segmentsBeforeAim = 4;

                if (closeToTarget) {
                    self->ext.galamothLightning.segmentsBeforeAim = 2;
                }

                angle = ratan2(-posY, posX);
                tempAngle = angle - boltAngle;
                if (tempAngle > ROT(180)) {
                    tempAngle = tempAngle - ROT(360);
                }

                if (tempAngle < ROT(-180)) {
                    tempAngle = tempAngle + ROT(360);
                }

                if (self->ext.galamothLightning.unk88) {
                    self->ext.galamothLightning.segmentsBeforeAim = 0x10;
                    tempAngle /= 8;
                } else if (!closeToTarget) {
                    tempAngle /= 4;
                } else {
                    tempAngle /= 2;
                }
                self->ext.galamothLightning.angleStep = tempAngle;
            }

            boltAngle += self->ext.galamothLightning.angleStep;
            if (!closeToTarget && !self->ext.galamothLightning.unk88) {
                boltAngle += (0x120 - ((Random() & 3) * 0xC0));
            }
            boltAngle &= 0xFFF;

            primTwo = prim->next;
            if (primTwo == NULL) {
                self->step = 1;
                return;
            }

            LOW(primTwo->x0) = LOW(prim->x2);
            LOW(primTwo->x1) = LOW(prim->x3);
            self->ext.galamothLightning.boltAngle = boltAngle;
            self->ext.galamothLightning.primTwo = primTwo;
            posX = (rcos(boltAngle) * 0xC) >> 0xC;
            posY = -((rsin(boltAngle) * 0xC) >> 0xC);
            primTwo->x2 = primTwo->x0 + posX;
            primTwo->y2 = primTwo->y0 + posY;

            tempAngle = boltAngle - ROT(90);
            sp34 = 0x10;
            posX = (sp34 * rcos(tempAngle)) >> 0xC;
            posY = -((sp34 * rsin(tempAngle)) >> 0xC);
            posX = primTwo->x3 = primTwo->x2 + posX;
            posY = primTwo->y3 = primTwo->y2 + posY;

            entity = &PLAYER;
            posX = posX - entity->posX.i.hi;
            posY = posY - entity->posY.i.hi;

            if (abs(posX) < 12 && abs(posY) < 12) {
                entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
                if (entity != NULL) {
                    CreateEntityFromCurrentEntity(E_ID(UNK_1D), entity);
                    entity->posX.i.hi = primTwo->x3;
                    entity->posY.i.hi = primTwo->y3;
                }
            }
            primTwo->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS |
                                DRAW_UNK02 | DRAW_TRANSP;
            self->ext.galamothLightning.segmentsBeforeAim--;
        }
        // fallthrough
    case 3:
        prim = self->ext.galamothLightning.prim;
        while (prim != NULL) {
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        self->step = 1;
        break;
    }
}

extern EInit D_us_80180A98;

void func_us_801991D4(Entity* self) {
    if (!self->step) {
        InitializeEntity(D_us_80180A98);
        return;
    }
    DestroyEntity(self);
}

void func_us_8019921C(Entity* self) {
    s32 args[9];

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitGalamothLvl50);
        self->animCurFrame = self->params;
        self->drawFlags = ENTITY_ROTATE;
        /* fall through */
    case 1:
        MoveEntity();
        self->rotate -= ROT(2.8125);
        self->velocityY += FIX(0.125);
        if (self->facingLeft) {
            self->velocityX = FIX(0.5);
        } else {
            self->velocityX = FIX(-0.5);
        }
        args[6] = 0x20;
        func_us_801955A0(self, args);
        if (self->ext.et_8019921C.hitFloor) {
            self->flags |= FLAG_DESTROY_IF_OUT_OF_CAMERA;
            self->zPriority = 0x5F;
        }
        break;
    }
}

extern EInit D_us_80180AA4;
extern AnimationFrame D_us_80180C4C[];

void EntityMinotaurSpitLiquid(Entity* self) {
    s16 angle;

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180AA4);
        if (self->facingLeft) {
            self->rotate = -self->rotate;
        }
        self->facingLeft = 0;
        self->rotate += 0x100 - Random() * 2;

        angle = self->rotate;
        self->velocityX = rsin(angle) * 0x28;
        self->velocityY = rcos(angle) * -0x28;
        self->blendMode = BLEND_ADD | BLEND_TRANSP;
        self->drawFlags =
            ENTITY_OPACITY | ENTITY_ROTATE | ENTITY_SCALEY | ENTITY_SCALEX;
        self->scaleX = 0x20;
        self->scaleY = 0x100;
        self->opacity = 0x80;
        /* fall through */

    case 1:
        MoveEntity();
        self->scaleX += 0xC;
        self->scaleY += 2;
        self->opacity -= 1;
        if (!AnimateEntity(D_us_80180C4C, self)) {
            DestroyEntity(self);
        }
        break;
    }
}

extern EInit D_us_80180AB0;
extern u8 D_us_80180C68[];

void func_us_8019943C(Entity* self) {
    s16 angle;

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180AB0);
        if (self->facingLeft) {
            self->rotate = -self->rotate;
        }
        self->facingLeft = 0;
        self->rotate += 0x100 - Random() * 2;

        angle = self->rotate;
        self->velocityX = rsin(angle) * 0x20;
        self->velocityY = rcos(angle) * -0x20;
        self->blendMode = BLEND_ADD | BLEND_TRANSP;
        /* fall through */
    case 1:
        MoveEntity();
        self->posY.i.hi--;
        if (AnimateEntity(D_us_80180C68, self) == 0) {
            DestroyEntity(self);
        }
        break;
    }
}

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

typedef struct EntityPrim {
    struct EntityPrim* next;
#if TARGET == TARGET_PSP || defined(PLATFORM_PSYZ)
    u_long dummy;
#endif
    /* 0x04 */ u8 r0;
    /* 0x05 */ u8 g0;
    /* 0x06 */ u8 b0;
    /* 0x07 */ u8 type;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 u0;
    /* 0x0D */ u8 v0;
    /* 0x0E */ u16 clut;
    /* 0x10 */ f32 posX;
    /* 0x14 */ f32 posY;
    /* 0x18 */ u8 u1;
    /* 0x19 */ u8 v1;
    /* 0x1A */ u16 tpage;
    /* 0x1C */ f32 velocityX;
    /* 0x20 */ f32 velocityY;
    /* 0x24 */ u8 u2;
    /* 0x25 */ u8 v2;
    /* 0x26 */ u16 priority;
    /* 0x28 */ u8 r3;
    /* 0x29 */ u8 g3;
    /* 0x2A */ u8 b3;
    /* 0x2B */ u8 p3;
    /* 0x2C */ s16 x3;
    /* 0x2E */ s16 y3;
    /* 0x30 */ u8 u3;
    /* 0x31 */ u8 v3;
    /* 0x32 */ u16 drawMode;
} EntityPrim; /* size=0x34 */

extern EInit g_EInitParticle;
extern Point32 D_us_80181758[];

void func_us_801BA164_from_cat(Entity* self) {
    EntityPrim* prim;
    s32 var_s1;
    s32 i;
    s32 var_s3;
    s16 posX;
    s16 posY;
    s32 primIndex;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitParticle);
        self->ext.et_801BA164.unk80 = 0x40;
        primIndex = g_api.func_800EDB58(PRIM_TILE_ALT, 8);
        if (primIndex != -1) {
            self->flags |= FLAG_HAS_PRIMS;
            self->primIndex = primIndex;
            prim = (EntityPrim*)&g_PrimBuf[primIndex];
            self->ext.et_801BA164.prim = (Primitive*)prim;
            i = 0;
            while (prim->next != NULL) {
                prim->u0 = 2;
                prim->v0 = 2;
                prim->x0 = self->posX.i.hi;
                prim->y0 = self->posY.i.hi;
                prim->r0 = 0x60;
                prim->g0 = 0x40;
                prim->b0 = 0x60;
                prim->velocityX.val = D_us_80181758[i].x;
                prim->velocityY.val = D_us_80181758[i].y;
                if (self->params & 0x10) {
                    var_s3 = prim->velocityX.val;
                    prim->velocityX.val = prim->velocityY.val;
                    prim->velocityY.val = -var_s3;
                }
                if (self->params & 1) {
                    prim->velocityX.val = -prim->velocityX.val;
                }
                prim->posX.val = 0;
                prim->posY.val = 0;
                prim->priority = self->zPriority;
                prim->drawMode = DRAW_DEFAULT;
                i++;
                prim = prim->next;
            }
            prim->u0 = prim->v0 = 0;
            prim->x0 = prim->y0 = 0;
            prim->priority = self->zPriority;
            prim->drawMode = DRAW_UNK02;
        } else {
            DestroyEntity(self);
            break;
        }
        // fallthrough
    case 1:
        posX = self->posX.i.hi;
        posY = self->posY.i.hi;
        prim = (EntityPrim*)self->ext.et_801BA164.prim;
        while (prim->next != NULL) {
            var_s1 = (prim->posX.i.hi << 0x10) + prim->posX.i.lo;
            var_s1 += prim->velocityX.val;
            prim->posX.val = var_s1;
            prim->x0 = posX + prim->posX.i.hi;
            var_s1 = (prim->posY.i.hi << 0x10) + prim->posY.i.lo;
            var_s1 += prim->velocityY.val;
            prim->posY.val = var_s1;
            prim->y0 = posY + prim->posY.i.hi;
            prim->velocityY.val += 0x1000;
            prim = prim->next;
        }
        prim->u0 = prim->v0 = 0;
        prim->x0 = prim->y0 = 0;
        prim->priority = self->zPriority;
        prim->drawMode = DRAW_UNK02;
        if (!--self->ext.et_801BA164.unk80) {
            DestroyEntity(self);
        }
        break;
    }
}

extern EInit D_us_80180A68;
extern u16 D_us_801817A8[];
extern u16 D_us_801817B0[];

void func_us_80199A58(Entity* self) {
    Collider collider;
    s32 i;
    s32 tilePos;
    Entity* newEntity;
    s16 posX;
    s16 posY;

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180A68);
        self->animCurFrame = self->params + 0x10;
        if (self->params) {
            self->posX.i.hi = 7 - g_Tilemap.scrollX.i.hi;
            self->posY.i.hi = 0x141 - g_Tilemap.scrollY.i.hi;
        } else {
            self->posX.i.hi = 0x1F7 - g_Tilemap.scrollX.i.hi;
            self->posY.i.hi = 0x41 - g_Tilemap.scrollY.i.hi;
        }
        tilePos = self->params ? 0x320 : 0x13F;
        for (i = 0; i < 4; i++) {
            g_Tilemap.fg[tilePos] = D_us_801817B0[i];
            tilePos -= 0x20;
        }
        self->zPriority = 0x5F;
        /* fall through */
    case 1:
        if (D_us_801817B8) {
            self->step++;
        }
        break;

    case 2:
        self->posY.val += self->velocityY;
        self->velocityY += FIX(0.5);
        posX = self->posX.i.hi;
        posY = self->posY.i.hi + 0x20;
        g_api.CheckCollision(posX, posY, &collider, 0);
        if (collider.effects) {
            self->posY.i.hi += collider.unk18;
            self->velocityY = -self->velocityY;
            self->velocityY /= 4;
            if (!(D_us_801817B8 & 0x10)) {
                D_us_801817B8 |= 0x10;
            }
            newEntity = AllocEntity(&g_Entities[224], &g_Entities[256]);
            if (newEntity != NULL) {
                CreateEntityFromEntity(E_INTENSE_EXPLOSION, self, newEntity);
                newEntity->posX.i.hi += ((Random() & 7) * 2) - 8;
                newEntity->posY.i.hi += 0x20;
                newEntity->params = 16;
            }

            if (self->velocityY > FIX(-0.125)) {
                self->step++;
            }
        }
        break;

    case 3:
        tilePos = self->params ? 0x320 : 0x13F;
        for (i = 0; i < 4; i++) {
            g_Tilemap.fg[tilePos] = D_us_801817A8[i];
            tilePos -= 0x20;
        }
        self->step++;
        break;

    case 4:
        if (!D_us_801817B8) {
            self->step++;
        }
        break;

    case 5:
        tilePos = self->params ? 0x320 : 0x13F;
        for (i = 0; i < 4; i++) {
            g_Tilemap.fg[tilePos] = D_us_801817B0[i];
            tilePos -= 0x20;
        }
        self->step++;
        break;

    case 6:
        self->flags |= FLAG_DESTROY_IF_OUT_OF_CAMERA;
        self->posY.i.hi -= 1;
        break;
    }
}

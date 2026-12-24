// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rbo6.h"
#include <scratchpad.h>

extern EInit g_EInitInteractable;
extern s32 g_BossFlag;
extern u32 g_CutsceneFlags;

static s32 D_us_80181484 = 0;
static s32 D_us_80181488 = 0;
// pad holds the initial angle of each electric arc
static SVECTOR D_us_8018148C[] = {
    {0x100, 0x200, 0x300, -0x40},
    {0, 0, 0, -0x1200},
    {0, 0, 0x400, -0x4600},
    {0x200, 0x100, -0x200, -0x6900},
};
static SVECTOR D_us_801814AC = {0x66, -0x36, -0x21, 0};
static SVECTOR D_us_801814B4 = {0x3F, 0x36, -0x57, 0};
static SVECTOR D_us_801814BC = {0, -0x36, -0x6C, 0};
static SVECTOR D_us_801814C4 = {0, -0x78, 0, 0};
static SVECTOR D_us_801814CC = {0x3F, -0x36, 0x57, 0};
static SVECTOR D_us_801814D4 = {0x66, 0x36, 0x21, 0};
static SVECTOR D_us_801814DC = {0, 0x78, 0, 0};
static SVECTOR D_us_801814E4 = {0, 0x36, 0x6C, 0};
static SVECTOR D_us_801814EC = {-0x66, -0x36, -0x21, 0};
static SVECTOR D_us_801814F4 = {-0x3F, 0x36, -0x57, 0};
static SVECTOR D_us_801814FC = {-0x3F, -0x36, 0x57, 0};
static SVECTOR D_us_80181504 = {-0x66, 0x36, 0x21, 0};
// three vertices per triangle
static SVECTOR* D_us_8018150C[] = {
    &D_us_801814AC, &D_us_801814BC, &D_us_801814C4, &D_us_801814EC,
    &D_us_801814C4, &D_us_801814BC, &D_us_801814EC, &D_us_801814BC,
    &D_us_801814F4, &D_us_801814EC, &D_us_801814FC, &D_us_801814C4,
    &D_us_801814AC, &D_us_801814C4, &D_us_801814CC, &D_us_801814AC,
    &D_us_801814B4, &D_us_801814BC, &D_us_801814CC, &D_us_801814D4,
    &D_us_801814AC, &D_us_801814FC, &D_us_801814EC, &D_us_80181504,
    &D_us_801814B4, &D_us_801814AC, &D_us_801814D4, &D_us_801814C4,
    &D_us_801814FC, &D_us_801814CC, &D_us_801814BC, &D_us_801814B4,
    &D_us_801814F4, &D_us_801814F4, &D_us_80181504, &D_us_801814EC,
    &D_us_80181504, &D_us_801814F4, &D_us_801814DC, &D_us_801814D4,
    &D_us_801814CC, &D_us_801814E4, &D_us_80181504, &D_us_801814E4,
    &D_us_801814FC, &D_us_801814D4, &D_us_801814DC, &D_us_801814B4,
    &D_us_801814E4, &D_us_801814CC, &D_us_801814FC, &D_us_801814DC,
    &D_us_801814F4, &D_us_801814B4, &D_us_801814D4, &D_us_801814E4,
    &D_us_801814DC, &D_us_80181504, &D_us_801814DC, &D_us_801814E4,
    &D_us_801814FC, &D_us_801814E4, &D_us_801814E4, &D_us_801814B4,
    &D_us_801814DC, &D_us_801814DC, &D_us_801814DC, &D_us_801814E4,
    &D_us_801814E4, &D_us_801814E4, &D_us_801814DC, &D_us_801814DC,
};
// x, y, angle
static s16 D_us_8018162C[][3] = {
    {0x40, 9, 0x800},
    {0xC, 0x64, 0x2AB},
    {0x74, 0x64, -0x2AB},
    {0, 0, 0},
};
// unused
static s32 D_us_80181644 = 0;
static u8 D_us_80181648[] = {
    2, 1, 2, 2, 2, 3,  2, 4,  2, 5,  2, 6,  2,    7,
    2, 8, 2, 9, 2, 10, 2, 11, 2, 12, 2, 13, 0xFF, 0,
};

static SVECTOR D_us_801B3F34;
static s16 D_us_801B3F3C;
STATIC_PAD_BSS(2);
static s16 D_us_801B3F40;
STATIC_PAD_BSS(2);
static s16 D_us_801B3F44;
STATIC_PAD_BSS(2);
static long D_us_801B3F48;

void func_us_801B1738(Entity* self) {
    s16 var_s7;
    s16 var_s6;
    u8* var_s5;
    MATRIX* m;
    s32* var_s3;
    u8 var_s2;
    s32 j;
    Primitive* prim;
    s32 primIndex;
    s32 i;
    s32 isPastEnd;
    s32 priority;
    s32 xSum;
    s32 ySum;
    s32 depthBase;
    s16* angles;
    s32* depths;
    SVECTOR* rotations;
    CVECTOR* color;
    SVECTOR* strip;
    SVECTOR** vectors;
    SVECTOR* vec;
    VECTOR translation;
    RECT clip;
    DRAWENV drawEnv;
    DR_ENV* drEnv;
    s16* spawn;
    Entity* entity;

    FntPrint("d_step %x\n", self->step);
    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitInteractable);
        self->flags |= FLAG_UNK_10000;
        self->zPriority = 0x80;
        g_Tilemap.flags &= 0xFFFE;
        g_BgLayers[0].flags &= 0xFFFE;
        primIndex = g_api.AllocPrimitives(PRIM_GT4, 0x2E);
        if (primIndex == -1) {
            self->step = 0;
            return;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        prim = &g_PrimBuf[primIndex];
        drEnv = g_api.func_800EDB08((POLY_GT4*)prim);
        if (drEnv == NULL) {
            g_api.FreePrimitives(primIndex);
            self->flags &= ~FLAG_HAS_PRIMS;
            self->step = 0;
            return;
        }
        prim->type = PRIM_ENV;
        prim->drawMode = DRAW_HIDE;
        prim = prim->next;
        drEnv = g_api.func_800EDB08((POLY_GT4*)prim);
        if (prim == NULL) {
            g_api.FreePrimitives(primIndex);
            self->flags &= ~FLAG_HAS_PRIMS;
            self->step = 0;
            return;
        }
        prim->type = PRIM_ENV;
        prim->drawMode = DRAW_HIDE;
        prim = prim->next;
        self->ext.et_801B1738.prim1 = prim;
        for (i = 0; i < 20; i++) {
            prim->type = PRIM_GT3;
            prim->tpage = 0x114;
            prim->clut = PAL_UNK_194;
            prim->u0 = 0xC0;
            prim->v0 = 0xD;
            prim->u1 = 0x90;
            prim->v1 = 0x60;
            prim->u2 = 0xF0;
            prim->v2 = 0x60;
            prim->priority = 0x80;
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        self->ext.et_801B1738.unk80 = prim;
        while (prim != NULL) {
            prim->priority = 0x80;
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        angles = &self->ext.et_801B1738.unk84[0];
        rotations = &D_us_8018148C[0];
        for (i = 0; i < 4; i++, angles++, rotations++) {
            *angles = rotations->pad;
        }
        self->scaleX = 0x100;
        D_us_801B3F3C = 0x100;
        D_us_801B3F40 = 0x200;
        D_us_801B3F44 = 0x700;
        D_us_801B3F48 = 0;
        self->ext.et_801B1738.unkA4 = 4;
        self->ext.et_801B1738.unkA6 = 8;
        self->rotate = 2;
        self->ext.et_801B1738.unkA8 = 0;
        break;
    case 1:
        if (g_CutsceneFlags & 0x20) {
            D_us_80181484 = 1;
            D_us_801B3F48 = 0x10;
            self->step++;
        }
        break;
    case 2:
        D_us_801B3F48++;
        if (D_us_801B3F48 > 0x80) {
            D_us_801B3F48 = 0x80;
            self->step++;
        }
        break;
    case 3:
        if (g_BossFlag & 2) {
            self->step++;
        }
        break;
    case 4:
        if (self->ext.et_801B1738.unkA4 < 0x18) {
            self->ext.et_801B1738.unkA4 += 2;
        }
        if (self->ext.et_801B1738.unkA6 < 0x18) {
            self->ext.et_801B1738.unkA6 += 2;
        }
        if (self->rotate < ROT(45)) {
            self->rotate += 2;
        }
        self->ext.et_801B1738.unkA8 += 0x50;
        if (self->ext.et_801B1738.unkA8 > 0x1200) {
            D_us_80181488 = 1;
            self->ext.et_801B1738.unkA0 = 0x40;
            entity = &g_Entities[159];
            CreateEntityFromCurrentEntity(E_ID(CONCLUDE_FIGHT), entity);
            self->step++;
        }
        break;
    case 5:
        if ((s32)D_us_801B3F48 < 0xA0) {
            D_us_801B3F48 += 2;
        }
        if (self->ext.et_801B1738.unkA4 > 0x10) {
            self->ext.et_801B1738.unkA4 -= 6;
        }
        if (self->ext.et_801B1738.unkA6 > 0x10) {
            self->ext.et_801B1738.unkA6 -= 6;
        }
        if (self->rotate > ROT(1.40625)) {
            self->rotate -= 12;
        }
        if (!--self->ext.et_801B1738.unkA0) {
            self->step++;
        }
        break;
    case 6:
        D_us_801B3F48 -= 10;
        if (D_us_801B3F48 < 0x10) {
            D_us_801B3F48 = 0;
            self->ext.et_801B1738.unkA0 = 0x60;
            self->step++;
        }
        break;
    case 7:
        prim = self->ext.et_801B1738.prim1;
        while (prim != NULL) {
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        if (!--self->ext.et_801B1738.unkA0) {
            DestroyEntity(self);
        }
        return;
    }

    prim = &g_PrimBuf[self->primIndex];
    drawEnv = g_CurrentBuffer->draw;
    drawEnv.isbg = 1;
    drawEnv.r0 = 0;
    drawEnv.g0 = 0;
    drawEnv.b0 = 0;
    clip.x = 0x180;
    clip.y = 0x100;
    clip.w = 0x7F;
    clip.h = 0x80;
    drawEnv.clip = clip;
    drawEnv.ofs[0] = 0x180;
    drawEnv.ofs[1] = 0x100;
    drEnv = (DR_ENV*)LOW(prim->r1);
    SetDrawEnv(drEnv, &drawEnv);
    prim->priority = 0x27;
    prim->drawMode = DRAW_DEFAULT;
    prim = prim->next;
    prim->priority = 0x29;
    prim->drawMode = DRAW_UNK_800;
    i = g_Timer & 3;
    if (i < 3 && (rand() & 3)) {
        spawn = D_us_8018162C[i];
        entity = AllocEntity(&g_Entities[192], &g_Entities[219]);
        if (entity != NULL) {
            CreateEntityFromCurrentEntity(E_ID(UNK_30), entity);
            entity->zPriority = 0x28;
            entity->rotate = spawn[2];
            if (D_us_80181488) {
                entity->rotate += (Random() * 2) - 0x100;
            } else {
                entity->rotate += Random() - 0x80;
            }
            entity->posX.i.hi = spawn[0];
            entity->posY.i.hi = spawn[1];
        }
    }
    D_us_801B3F34.vx += self->ext.et_801B1738.unkA4;
    D_us_801B3F34.vy += self->ext.et_801B1738.unkA6;
    D_us_801B3F34.vz += self->rotate;
    D_us_801B3F3C += 2;
    D_us_801B3F40 += 4;
    D_us_801B3F44 += 3;
    if (self->ext.et_801B1738.unkA8) {
        D_us_801B3F3C += 8;
        D_us_801B3F40 += 16;
        D_us_801B3F44 += 12;
    }
    m = (MATRIX*)SP(0);
    vec = (SVECTOR*)SP(0x40);
    depths = (s32*)SP(0x90);
    color = (CVECTOR*)SP(0xAC);
    color->r = color->g = color->b = 0x80;
    color->r =
        D_us_801B3F48 + (((D_us_801B3F48 / 2) * rcos(D_us_801B3F3C)) >> 12);
    color->g =
        D_us_801B3F48 + (((D_us_801B3F48 / 2) * rsin(D_us_801B3F40)) >> 12);
    color->b =
        D_us_801B3F48 + (((D_us_801B3F48 / 2) * rcos(D_us_801B3F44)) >> 12);
    color->cd = 5;
    SetGeomScreen(0x600);
    SetGeomOffset(0x80, 0x80);
    SetFarColor(0, 0, 0);
    SetFogNear(0x200, 0x600);
    *vec = D_us_801B3F34;
    RotMatrix(vec, m);
    SetRotMatrix(m);
    translation.vx = 0;
    translation.vy = 0;
    translation.vz = -24;
    LOW(translation.vz) += self->ext.et_801B1738.unkA8;
    depthBase = translation.vz >> 2;
    gte_ldtr(0, 0, translation.vz);
    prim = self->ext.et_801B1738.prim1;
    vectors = &D_us_8018150C[0];
    for (i = 0; i < 20; i++) {
        gte_ldv3(vectors[0], vectors[1], vectors[2]);
        gte_rtpt();
        gte_stsxy3_gt3(prim);
        *(CVECTOR*)&prim->r0 = *color;
        LOW(prim->r1) = LOW(prim->r0);
        LOW(prim->r2) = LOW(prim->r0);
        prim->drawMode = DRAW_COLORS | DRAW_UNK02;
        gte_nclip();
        gte_stopz(depths);
        if (!self->ext.et_801B1738.unkA8 && *depths > 0) {
            prim->drawMode = DRAW_HIDE;
        }
        xSum = (prim->x0 & 0x100) + (prim->x1 & 0x100) + (prim->x2 & 0x100);
        ySum = (prim->y0 & 0x100) + (prim->y1 & 0x100) + (prim->y2 & 0x100);
        if (xSum > 0x300 || ySum > 0x300) {
            prim->drawMode = DRAW_HIDE;
        }
        gte_avsz3();
        gte_stszotz((long*)depths);
        prim->type = PRIM_GT3;
        priority = 0x80 - ((*depths - depthBase) >> 2);
        if (!self->ext.et_801B1738.unkA8) {
            priority -= 2;
        }
        if (priority > 0x1F8) {
            priority = 0x1F8;
        }
        if (priority < 4) {
            priority = 4;
        }
        prim->priority = priority;
        vectors += 3;
        prim = prim->next;
    }
    if (!D_us_80181484 || (g_BossFlag & 1)) {
        while (prim != NULL) {
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        return;
    }
    angles = &self->ext.et_801B1738.unk84[0];
    for (i = 0; i < 4; i++, angles++) {
        *angles += 0x38;
        if (*angles > 0 && *angles < 0x39) {
            g_api.PlaySfx(SFX_ELECTRICITY);
        }
        if (*angles > 0x2000) {
            *angles = -(*angles & 0xFFF);
        }
    }
    prim = self->ext.et_801B1738.unk80;
    angles = &self->ext.et_801B1738.unk84[0];
    rotations = &D_us_8018148C[0];
    m = (MATRIX*)SP(0);
    vec = (SVECTOR*)SP(0x40);
    strip = (SVECTOR*)SP(0x48);
    var_s5 = (u8*)SP(0xB0);
    depths = (s32*)SP(0x90);
    SetGeomScreen(0x600);
    SetGeomOffset(0x80, 0x80);
    gte_ldtr(0, 0, 0x600);
    strip[0].vx = 0;
    strip[0].vy = -12;
    strip[1].vx = 0;
    strip[1].vy = 12;
    for (i = 0; i < 4; i++, angles++, rotations++) {
        var_s7 = *angles;
        if (var_s7 >= 0) {
            vec->vx += rotations->vx;
            vec->vy += rotations->vy;
            vec->vz += rotations->vz;
            RotMatrix(vec, &m[1]);
            gte_SetColorMatrix(&m[1]);
            var_s2 = 0;
            var_s3 = (s32*)SP(0x58);
            for (j = 0; j < 7; j++) {
                var_s6 = 0x90 - ((var_s7 * 0x78) / 0x1800);
                if (var_s6 < 0x18) {
                    var_s6 = 0x18;
                }
                strip[0].vz = -var_s6;
                strip[1].vz = -var_s6;
                LOW(m->m[0][0]) = 0;
                LOW(m->m[0][2]) = 0;
                LOW(m->m[1][1]) = 0;
                LOW(m->m[2][0]) = 0;
                LOW(m->m[2][2]) = 0;
                m->m[0][0] = 0x1000;
                m->m[1][1] = 0x1000;
                m->m[2][2] = 0x1000;

                RotMatrixY(var_s7, m);

                gte_ldclmv(m);
                gte_lcir();
                gte_stclmv(m);

                gte_ldclmv(&m->m[0][1]);
                gte_lcir();
                gte_stclmv(&m->m[0][1]);

                gte_ldclmv(&m->m[0][2]);
                gte_lcir();
                gte_stclmv(&m->m[0][2]);

                gte_SetRotMatrix(m);
                gte_ldv01c(strip);
                gte_rtpt();
                gte_stsxy01c(&var_s3[j * 2]);
                gte_stszotz((long*)&depths[j]);
                if (var_s7 < 0) {
                    var_s2++;
                    if (var_s2 > 4) {
                        var_s2 = 4;
                    }
                    var_s5[j] = 0x80 - (var_s2 * 0x20);
                } else {
                    var_s2 = 0;
                    var_s5[j] = 0x80;
                }
                var_s7 -= ratan2(16, var_s6);
                if (var_s7 > 0x1800) {
                    var_s5[j] = 0x60;
                    isPastEnd = 1;
                } else {
                    isPastEnd = 0;
                }
                if (var_s7 > 0x1800) {
                    var_s5[j] = 0;
                }
            }
            var_s3 = (s32*)SP(0x58);
            for (j = 0; j < 6; j++) {
                prim->tpage = 0x1A;
                prim->clut = PAL_UNK_194;
                prim->u0 = prim->u2 = j * 16 + 0x90;
                prim->u1 = prim->u3 = prim->u0 + 15;
                if (g_Timer & 2) {
                    prim->v0 = prim->v1 = 0xC0;
                    prim->v2 = prim->v3 = 0xD0;
                } else {
                    prim->v0 = prim->v1 = 0xD0;
                    prim->v2 = prim->v3 = 0xC0;
                }
                LOW(prim->x0) = var_s3[0];
                LOW(prim->x1) = var_s3[2];
                LOW(prim->x2) = var_s3[1];
                LOW(prim->x3) = var_s3[3];
                prim->priority = depths[j] - 0x100;
                prim->drawMode = DRAW_UNK02;
                var_s2 = (var_s5 + j)[1];
                if (var_s2 != 0x80) {
                    prim->r0 = prim->g0 = prim->b0 = var_s5[j];
                    LOW(prim->r2) = LOW(prim->r0);
                    prim->r1 = prim->g1 = prim->b1 = (var_s5 + j)[1];
                    LOW(prim->r3) = LOW(prim->r1);
                    prim->drawMode |=
                        DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;
                }
                prim = prim->next;
                var_s3 += 2;
            }
        }
    }
    while (prim != NULL) {
        prim->drawMode = DRAW_HIDE;
        prim = prim->next;
    }
}

void func_us_801B2864(Entity* self) {
    u16 angle;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitInteractable);
        self->palette = 0x2E5;
        self->animSet = 0xE;
        self->unk5A = 0x79;
        self->drawFlags = ENTITY_ROTATE;
        self->flags |= FLAG_UNK_10000;
        self->blendMode = BLEND_QUARTER | BLEND_TRANSP;
        self->flags &= ~FLAG_POS_CAMERA_LOCKED;
        self->facingLeft = Random() & 1;
        angle = self->rotate;
        if (self->facingLeft != 0) {
            self->rotate = -angle;
        }
        self->velocityX = rsin((s32)(s16)angle) * 0x28;
        self->velocityY = -(rcos((s32)(s16)angle) * 0x28);
        self->scaleX = 0xE0;
        self->drawFlags |= ENTITY_SCALEY | ENTITY_SCALEX;
        self->scaleY = 0x140;
        if (D_us_80181488 != 0) {
            self->scaleX = 0x120;
            self->scaleY = 0x120;
        }
        /* fall through */
    case 1:
        MoveEntity();
        if (AnimateEntity(D_us_80181648, self) == 0) {
            DestroyEntity(self);
        }
        break;
    }
}

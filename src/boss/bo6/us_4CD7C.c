// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo6.h"

SVECTOR D_us_80182A28 = {-8, -72, -4, 0};
SVECTOR D_us_80182A30 = {8, -72, -4, 0};
SVECTOR D_us_80182A38 = {-48, -32, -4, 0};
SVECTOR D_us_80182A40 = {-8, -32, -4, 0};
SVECTOR D_us_80182A48 = {8, -32, -4, 0};
SVECTOR D_us_80182A50 = {48, -32, -4, 0};
SVECTOR D_us_80182A58 = {-48, -16, -4, 0};
SVECTOR D_us_80182A60 = {-8, -16, -4, 0};
SVECTOR D_us_80182A68 = {8, -16, -4, 0};
SVECTOR D_us_80182A70 = {48, -16, -4, 0};
SVECTOR D_us_80182A78 = {-8, 72, -4, 0};
SVECTOR D_us_80182A80 = {8, 72, -4, 0};
SVECTOR D_us_80182A88 = {-24, -48, -4, 0};
SVECTOR D_us_80182A90 = {-8, -48, -4, 0};
SVECTOR D_us_80182A98 = {8, -48, -4, 0};
SVECTOR D_us_80182AA0 = {24, -48, -4, 0};
SVECTOR D_us_80182AA8 = {-24, -32, -4, 0};
SVECTOR D_us_80182AB0 = {24, -32, -4, 0};
SVECTOR D_us_80182AB8 = {-24, -16, -4, 0};
SVECTOR D_us_80182AC0 = {24, -16, -4, 0};
SVECTOR D_us_80182AC8 = {-24, 0, -4, 0};
SVECTOR D_us_80182AD0 = {-8, 0, -4, 0};
SVECTOR D_us_80182AD8 = {8, 0, -4, 0};
SVECTOR D_us_80182AE0 = {24, 0, -4, 0};
SVECTOR D_us_80182AE8 = {-8, -72, 4, 0};
SVECTOR D_us_80182AF0 = {8, -72, 4, 0};
SVECTOR D_us_80182AF8 = {-48, -32, 4, 0};
SVECTOR D_us_80182B00 = {-8, -32, 4, 0};
SVECTOR D_us_80182B08 = {8, -32, 4, 0};
SVECTOR D_us_80182B10 = {48, -32, 4, 0};
SVECTOR D_us_80182B18 = {-48, -16, 4, 0};
SVECTOR D_us_80182B20 = {-8, -16, 4, 0};
SVECTOR D_us_80182B28 = {8, -16, 4, 0};
SVECTOR D_us_80182B30 = {48, -16, 4, 0};
SVECTOR D_us_80182B38 = {-8, 72, 4, 0};
SVECTOR D_us_80182B40 = {8, 72, 4, 0};
SVECTOR D_us_80182B48 = {-24, -48, 4, 0};
SVECTOR D_us_80182B50 = {-8, -48, 4, 0};
SVECTOR D_us_80182B58 = {8, -48, 4, 0};
SVECTOR D_us_80182B60 = {24, -48, 4, 0};
SVECTOR D_us_80182B68 = {-24, -32, 4, 0};
SVECTOR D_us_80182B70 = {24, -32, 4, 0};
SVECTOR D_us_80182B78 = {-24, -16, 4, 0};
SVECTOR D_us_80182B80 = {24, -16, 4, 0};
SVECTOR D_us_80182B88 = {-24, 0, 4, 0};
SVECTOR D_us_80182B90 = {-8, 0, 4, 0};
SVECTOR D_us_80182B98 = {8, 0, 4, 0};
SVECTOR D_us_80182BA0 = {24, 0, 4, 0};
SVECTOR* D_us_80182BA8[][4] = {
    {&D_us_80182A40, &D_us_80182A48, &D_us_80182A68, &D_us_80182A60},
    {&D_us_80182B48, &D_us_80182B50, &D_us_80182B00, &D_us_80182B68},
    {&D_us_80182B58, &D_us_80182B60, &D_us_80182B70, &D_us_80182B08},
    {&D_us_80182B78, &D_us_80182B20, &D_us_80182B90, &D_us_80182B88},
    {&D_us_80182B28, &D_us_80182B80, &D_us_80182BA0, &D_us_80182B98},
    {&D_us_80182B00, &D_us_80182B50, &D_us_80182B48, &D_us_80182B68},
    {&D_us_80182B70, &D_us_80182B60, &D_us_80182B58, &D_us_80182B08},
    {&D_us_80182B90, &D_us_80182B20, &D_us_80182B78, &D_us_80182B88},
    {&D_us_80182BA0, &D_us_80182B80, &D_us_80182B28, &D_us_80182B98},
    {&D_us_80182B08, &D_us_80182B58, &D_us_80182B50, &D_us_80182B00},
    {&D_us_80182B20, &D_us_80182B00, &D_us_80182B68, &D_us_80182B78},
    {&D_us_80182B80, &D_us_80182B70, &D_us_80182B08, &D_us_80182B28},
    {&D_us_80182B98, &D_us_80182B28, &D_us_80182B20, &D_us_80182B90},
    {&D_us_80182B28, &D_us_80182B08, &D_us_80182B00, &D_us_80182B20},
    {&D_us_80182A30, &D_us_80182AF0, &D_us_80182B58, &D_us_80182A98},
    {&D_us_80182A98, &D_us_80182B58, &D_us_80182B08, &D_us_80182A48},
    {&D_us_80182A68, &D_us_80182B28, &D_us_80182B98, &D_us_80182AD8},
    {&D_us_80182AD8, &D_us_80182B98, &D_us_80182B40, &D_us_80182A80},
    {&D_us_80182B68, &D_us_80182B00, &D_us_80182A40, &D_us_80182AA8},
    {&D_us_80182B08, &D_us_80182B70, &D_us_80182AB0, &D_us_80182A48},
    {&D_us_80182B58, &D_us_80182AF0, &D_us_80182AE8, &D_us_80182B50},
    {&D_us_80182B78, &D_us_80182B68, &D_us_80182AF8, &D_us_80182B18},
    {&D_us_80182B30, &D_us_80182B10, &D_us_80182B70, &D_us_80182B80},
    {&D_us_80182B40, &D_us_80182B98, &D_us_80182B90, &D_us_80182B38},
    {&D_us_80182B50, &D_us_80182AE8, &D_us_80182A28, &D_us_80182A90},
    {&D_us_80182B00, &D_us_80182B50, &D_us_80182A90, &D_us_80182A40},
    {&D_us_80182B90, &D_us_80182B20, &D_us_80182A60, &D_us_80182AD0},
    {&D_us_80182B38, &D_us_80182B90, &D_us_80182AD0, &D_us_80182A78},
    {&D_us_80182A60, &D_us_80182B20, &D_us_80182B78, &D_us_80182AB8},
    {&D_us_80182AC0, &D_us_80182B80, &D_us_80182B28, &D_us_80182A68},
    {&D_us_80182A60, &D_us_80182A68, &D_us_80182AD8, &D_us_80182AD0},
    {&D_us_80182AD0, &D_us_80182AD8, &D_us_80182A80, &D_us_80182A78},
    {&D_us_80182A28, &D_us_80182A30, &D_us_80182A98, &D_us_80182A90},
    {&D_us_80182A90, &D_us_80182A98, &D_us_80182A48, &D_us_80182A40},
    {&D_us_80182A50, &D_us_80182B10, &D_us_80182B30, &D_us_80182A70},
    {&D_us_80182AE8, &D_us_80182AF0, &D_us_80182A30, &D_us_80182A28},
    {&D_us_80182B18, &D_us_80182AF8, &D_us_80182A38, &D_us_80182A58},
    {&D_us_80182A80, &D_us_80182B40, &D_us_80182B38, &D_us_80182A78},
    {&D_us_80182AF8, &D_us_80182B68, &D_us_80182AA8, &D_us_80182A38},
    {&D_us_80182AB8, &D_us_80182B78, &D_us_80182B18, &D_us_80182A58},
    {&D_us_80182B70, &D_us_80182B10, &D_us_80182A50, &D_us_80182AB0},
    {&D_us_80182A70, &D_us_80182B30, &D_us_80182B80, &D_us_80182AC0},
    {&D_us_80182AA8, &D_us_80182A40, &D_us_80182A60, &D_us_80182AB8},
    {&D_us_80182A48, &D_us_80182AB0, &D_us_80182AC0, &D_us_80182A68},
    {&D_us_80182A38, &D_us_80182AA8, &D_us_80182AB8, &D_us_80182A58},
    {&D_us_80182AB0, &D_us_80182A50, &D_us_80182A70, &D_us_80182AC0},
};
u8 D_us_80182E88[][5] = {
    {0x38, 0x8, 0x10, 0x10, 0xD},
    {0x58, 0x8, 0x10, 0x10, 0xE},
    {0x58, 0x8, 0x10, 0x10, 0x1E},
    {0x58, 0x8, 0x10, 0x10, 0x2E},
    {0x58, 0x8, 0x10, 0x10, 0x3E},
    {0x58, 0x8, 0x10, 0x10, 0x4E},
    {0x58, 0x8, 0x10, 0x10, 0x5E},
    {0x58, 0x8, 0x10, 0x10, 0x6E},
    {0x58, 0x8, 0x10, 0x10, 0x7E},
    {0x68, 0x8, 0x10, 0x10, 0x4E},
    {0x68, 0x8, 0x10, 0x10, 0x2E},
    {0x68, 0x8, 0x10, 0x10, 0xE},
    {0x68, 0x8, 0x10, 0x10, 0x6E},
    {0x68, 0x18, 0x10, 0x10, 0x4E},
    {0x68, 0x30, 0x10, 0x10, 0xE},
    {0x68, 0x30, 0x10, 0x10, 0xE},
    {0x68, 0x30, 0x10, 0x10, 0xE},
    {0x68, 0x30, 0x10, 0x10, 0xE},
    {0x68, 0x30, 0x10, 0x10, 0xE},
    {0x68, 0x30, 0x10, 0x10, 0xE},
    {0x68, 0x30, 0x10, 0x10, 0x4E},
    {0x68, 0x30, 0x10, 0x10, 0x4E},
    {0x68, 0x30, 0x10, 0x10, 0x4E},
    {0x68, 0x30, 0x10, 0x10, 0x4E},
    {0x68, 0x30, 0x10, 0x10, 0x4E},
    {0x68, 0x30, 0x10, 0x10, 0x4E},
    {0x68, 0x30, 0x10, 0x10, 0x4E},
    {0x68, 0x30, 0x10, 0x10, 0x4E},
    {0x68, 0x30, 0x10, 0x10, 0x4E},
    {0x68, 0x30, 0x10, 0x10, 0x4E},
    {0x38, 0x18, 0x10, 0x10, 0xF},
    {0x38, 0x28, 0x10, 0x48, 0xF},
    {0x50, 0x20, 0x10, 0x18, 0xF},
    {0x50, 0x38, 0x10, 0x10, 0xF},
    {0x70, 0x48, 0x8, 0x8, 0xF},
    {0x70, 0x48, 0x8, 0x8, 0xF},
    {0x70, 0x48, 0x8, 0x8, 0x4F},
    {0x70, 0x48, 0x8, 0x8, 0x4F},
    {0x50, 0x50, 0x18, 0x8, 0xF},
    {0x50, 0x50, 0x18, 0x8, 0x4F},
    {0x50, 0x50, 0x18, 0x8, 0x1F},
    {0x50, 0x50, 0x18, 0x8, 0x5F},
    {0x68, 0x58, 0x10, 0x10, 0xF},
    {0x68, 0x58, 0x10, 0x10, 0x1F},
    {0x50, 0x58, 0x18, 0x10, 0xF},
    {0x50, 0x58, 0x18, 0x10, 0x1F},
};

extern EInit D_us_801804A8;
void RicEntityCrashCrossBeam(Entity* self) {
    MATRIX m;
    SVECTOR rot;
    VECTOR trans1;
    SVECTOR pos = {0, 0, 0};
    SVECTOR sp50 = {-96, 0, 0};
    s32 z;
    s32 nclip;
    Primitive* prim;
    s32 temp_v1;
    s32 i;
    u8* primUVCoords;
    SVECTOR** vectors_ptr;
    SVECTOR* psp_s7;
    SVECTOR* psp_s6;
    SVECTOR* temp_a3;
    SVECTOR* psp_s4;

    if (self->step == 0) {
        self->ext.giantcross.subweaponId = PL_W_CRASH_CROSS_BEAM;
        InitializeEntity(D_us_801804A8);
        self->primIndex = g_api.func_800EDB58(PRIM_GT4, LEN(D_us_80182E88));
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        self->flags |= FLAG_UNK_10000000 | FLAG_HAS_PRIMS;
        prim = &g_PrimBuf[self->primIndex];
        while (prim != NULL) {
            prim->tpage = 0x1C;
            prim->drawMode = DRAW_UNK_100 | DRAW_HIDE;
            prim = prim->next;
        }
        self->hitboxHeight = 0x50;
        self->hitboxWidth = 0xC;
        self->facingLeft = 0;
        self->posY.i.hi = 0x160;
        self->velocityY = FIX(-6.0);
        self->ext.giantcross.unk7C = 0;
        self->ext.giantcross.unk7E = 0x400;
        g_api.PlaySfx(SFX_FIREBALL_SHOT_B);
        prim = &g_PrimBuf[self->primIndex];
        primUVCoords = D_us_80182E88[0];
        for (i = 0; i < LEN(D_us_80182E88); i++, prim = prim->next,
            primUVCoords += 5) {
            prim->clut = (primUVCoords[4] & 0xF) + 0x1A0;
            switch (primUVCoords[4] & 0xF0) {
            case 0x10:
                prim->u0 = primUVCoords[0] + primUVCoords[2];
                prim->v0 = primUVCoords[1];
                prim->u1 = primUVCoords[0];
                prim->v1 = primUVCoords[1];
                prim->u2 = primUVCoords[0] + primUVCoords[2];
                prim->v2 = primUVCoords[1] + primUVCoords[3];
                prim->u3 = primUVCoords[0];
                prim->v3 = primUVCoords[1] + primUVCoords[3];
                break;
            case 0x20:
                prim->u0 = primUVCoords[0];
                prim->v0 = primUVCoords[1] + primUVCoords[3];
                prim->u1 = primUVCoords[0] + primUVCoords[2];
                prim->v1 = primUVCoords[1] + primUVCoords[3];
                prim->u2 = primUVCoords[0];
                prim->v2 = primUVCoords[1];
                prim->u3 = primUVCoords[0] + primUVCoords[2];
                prim->v3 = primUVCoords[1];
                break;
            case 0x30:
                prim->u0 = primUVCoords[0] + primUVCoords[2];
                prim->v0 = primUVCoords[1] + primUVCoords[3];
                prim->u1 = primUVCoords[0];
                prim->v1 = primUVCoords[1] + primUVCoords[3];
                prim->u2 = primUVCoords[0] + primUVCoords[2];
                prim->v2 = primUVCoords[1];
                prim->u3 = primUVCoords[0];
                prim->v3 = primUVCoords[1];
                break;
            case 0x40:
                prim->u3 = primUVCoords[0];
                prim->v3 = primUVCoords[1];
                prim->u1 = primUVCoords[0] + primUVCoords[2];
                prim->v1 = primUVCoords[1];
                prim->u2 = primUVCoords[0];
                prim->v2 = primUVCoords[1] + primUVCoords[3];
                prim->u0 = primUVCoords[0] + primUVCoords[2];
                prim->v0 = primUVCoords[1] + primUVCoords[3];
                break;
            case 0x50:
                prim->u3 = primUVCoords[0] + primUVCoords[2];
                prim->v3 = primUVCoords[1];
                prim->u1 = primUVCoords[0];
                prim->v1 = primUVCoords[1];
                prim->u2 = primUVCoords[0] + primUVCoords[2];
                prim->v2 = primUVCoords[1] + primUVCoords[3];
                prim->u0 = primUVCoords[0];
                prim->v0 = primUVCoords[1] + primUVCoords[3];
                break;
            case 0x60:
                prim->u3 = primUVCoords[0];
                prim->v3 = primUVCoords[1] + primUVCoords[3];
                prim->u1 = primUVCoords[0] + primUVCoords[2];
                prim->v1 = primUVCoords[1] + primUVCoords[3];
                prim->u2 = primUVCoords[0];
                prim->v2 = primUVCoords[1];
                prim->u0 = primUVCoords[0] + primUVCoords[2];
                prim->v0 = primUVCoords[1];
                break;
            case 0x70:
                prim->u3 = primUVCoords[0] + primUVCoords[2];
                prim->v3 = primUVCoords[1] + primUVCoords[3];
                prim->u1 = primUVCoords[0];
                prim->v1 = primUVCoords[1] + primUVCoords[3];
                prim->u2 = primUVCoords[0] + primUVCoords[2];
                prim->v2 = primUVCoords[1];
                prim->u0 = primUVCoords[0];
                prim->v0 = primUVCoords[1];
                break;
            default:
                prim->u0 = primUVCoords[0];
                prim->v0 = primUVCoords[1];
                prim->u1 = primUVCoords[0] + primUVCoords[2];
                prim->v1 = primUVCoords[1];
                prim->u2 = primUVCoords[0];
                prim->v2 = primUVCoords[1] + primUVCoords[3];
                prim->u3 = primUVCoords[0] + primUVCoords[2];
                prim->v3 = primUVCoords[1] + primUVCoords[3];
                break;
            }
        }
        self->step = 1;
    } else {
        if (self->posY.i.hi < -0x40) {
            DestroyEntity(self);
            return;
        }
        if (self->posY.i.hi < 0) {
            self->velocityY -= FIX(0.5);
        }
        self->posY.val += self->velocityY;
        self->ext.giantcross.unk7C += 0x60;
        self->ext.giantcross.unk7E += 0x60;
        trans1.vx = -(rcos(self->ext.giantcross.unk7C) * 0x60) >> 0xC;
        trans1.vy = self->posY.i.hi - 0x80;
        trans1.vz = ((rsin(self->ext.giantcross.unk7C) * 0x60) >> 0xC) + 0x180;
        rot.vy = self->ext.giantcross.unk7E;
        rot.vz = 0x40;
        rot.vx = 0;

        SetGeomOffset(self->posX.i.hi, 120);
        gte_SetGeomScreen(320);
        RotMatrix(&rot, &m);
        TransMatrix(&m, &trans1);
        gte_SetRotMatrix(&m);
        gte_SetTransMatrix(&m);
        gte_ldv0(&pos);
        gte_rtps();
        prim = &g_PrimBuf[self->primIndex];
        vectors_ptr = D_us_80182BA8[0];
        gte_stsxy((long*)&prim->x0);
        gte_stszotz((long*)&z);
        self->hitboxOffX = prim->x0 - self->posX.i.hi;
        self->hitboxOffY = prim->y0 - self->posY.i.hi;
        for (i = 0; i < LEN(D_us_80182E88); i++, prim = prim->next,
            vectors_ptr += 4) {
            psp_s7 = vectors_ptr[0];
            psp_s6 = vectors_ptr[1];
            psp_s4 = vectors_ptr[3];
            gte_ldv3(psp_s7, psp_s6, psp_s4);
            gte_rtpt();
            temp_a3 = vectors_ptr[2];
            prim->type = PRIM_GT4;
            gte_nclip();
            prim->drawMode = DRAW_HIDE;
            gte_stopz(&nclip);
            if (nclip < 0) {
                continue;
            }
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(temp_a3);
            gte_rtps();
            prim->drawMode = DRAW_DEFAULT;
            if (z < 16) {
                prim->priority = 0x1F6;
            } else if (z > 998) {
                prim->priority = 0x10;
            } else {
                prim->priority = 0xD0 - (z - 0x50);
            }
            gte_stsxy((long*)&prim->x3);
        }
    }
    FntPrint("judge:%02x\n", self->hitboxState);
}

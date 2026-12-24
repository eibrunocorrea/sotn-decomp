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
static s32 D_us_80180C0C = 0;
static s16 D_us_80180C10[] = {0, 29, 0, 4, 4, -4, -8, 0};
static u8 D_us_80180C20[] = {
    0x01, 0x13, 0x01, 0x14, 0x01, 0x15, 0x01, 0x16, 0x01, 0x12, 0x01,
    0x17, 0x01, 0x18, 0x01, 0x19, 0x01, 0x1A, 0x01, 0x12, 0x01, 0x1B,
    0x01, 0x1C, 0x01, 0x1D, 0x01, 0x1E, 0x01, 0x12, 0x01, 0x1F, 0x01,
    0x20, 0x01, 0x21, 0x01, 0x22, 0x01, 0x12, 0x00, 0x00, 0x00, 0x00};
static u8 D_us_80180C4C[] = {
    0x03, 0x01, 0x03, 0x02, 0x03, 0x03, 0x03, 0x04, 0x03, 0x05,
    0x03, 0x06, 0x03, 0x07, 0x03, 0x08, 0x03, 0x09, 0x03, 0x0A,
    0x03, 0x0B, 0x03, 0x0C, 0x03, 0x0D, 0xFF, 0x00};
static u8 D_us_80180C68[] = {
    0x02, 0x01, 0x02, 0x02, 0x02, 0x03, 0x02, 0x04, 0x02, 0x05, 0x02,
    0x06, 0x02, 0x07, 0x02, 0x08, 0x02, 0x09, 0x02, 0x0A, 0x02, 0x0B,
    0x02, 0x0C, 0x02, 0x0D, 0x02, 0x0E, 0xFF, 0x00, 0x00, 0x00};
// clang-format off
// hitbox offset x, offset y, width, height, indexed by animCurFrame
static s8 D_us_80180C88[] = {
    0, 0, 0, 0,
    0, -18, 11, 10,
    0, -4, 8, 8,
    -1, 1, 16, 16,
    0, -10, 12, 20,
    0, -18, 11, 18,
    -3, 15, 12, 13,
    -1, 12, 14, 15,
    1, -1, 14, 15,
    1, -18, 22, 16,
    5, -2, 19, 17,
    0, -10, 14, 20,
    1, -18, 11, 18,
    -4, 14, 14, 13,
    -1, -15, 14, 13,
    0, -16, 11, 12,
    0, -1, 11, 10,
    0, -16, 24, 15,
};
static largeEnemyBodyParts D_us_80180CD0[] = {
    {12, 1, 46, 11, 5},
    {13, 12, 48, 12, 6},
    {14, 13, 0, 13, 7},
    {15, 1, 46, 4, -3},
    {16, 15, 48, 5, -4},
    {17, 16, 0, 6, -5},
    {1, 0, 38, 8, 1},
    {3, 0, -20, 10, 3},
    {2, 3, -20, 9, 2},
    {4, 3, 34, 14, 8},
    {6, 4, 46, 15, 9},
    {7, 6, 76, 16, 10},
    {8, 3, 34, 1, -6},
    {10, 8, 46, 2, -7},
    {11, 10, 16, 3, -8},
    {0, 0, 0, 0, 0},
};
// clang-format on
static s16 D_us_80180D70[] = {
    1, 3, 2, 4, 6, 7, 8, 10, 11, 12, 13, 14, 15, 16, 17, 0};
static s16 D_us_80180D90[] = {
    12, 13, 15, 16, 14, 17, 3, 2, 4, 6, 8, 10, 7, 11, 0, 0};
static s16 D_us_80180DB0[] = {
    15, 16, 12, 13, 17, 14, 3, 2, 4, 6, 8, 10, 7, 11, 0, 0};
static s16 D_us_80180DD0[] = {12, 13, 15, 16, 14, 17, 3, 4, 6, 8, 10, 0};
static s16 D_us_80180DE8[] = {15, 16, 12, 13, 17, 14, 3, 8, 10, 4, 6, 0};
static s16 D_us_80180E00[] = {12, 13, 15, 16, 14, 17, 0, 0};
static s16 D_us_80180E10[] = {15, 16, 12, 13, 17, 14, 0, 0};
static s16 D_us_80180E20[] = {
    0x000,  0x000,  0x080, -0x100, 0x000, 0x000, 0x000,
    -0x100, -0x040, 0x100, 0x000,  0x200, 0x100, 0x200};
static unkStr_801CDD80 D_us_80180E3C[] = {{16, D_us_80180E20}, {0, 0}};
static s16 D_us_80180E4C[] = {
    0x500,  -0x100, 0x100,  -0x500, 0x000, -0x3C0, -0x300,
    -0x500, -0x200, -0x100, 0x180,  0x180, 0x360,  0x200};
static s16 D_us_80180E68[] = {
    0x200,  -0x200, 0x200, -0x300, 0x000, -0x100, -0x400,
    -0x300, -0x100, 0x1C0, 0x180,  0x180, 0x200,  0x300};
static s16 D_us_80180E84[] = {
    0x240,  -0x240, 0x280, -0x300, 0x000, -0x100, -0x380,
    -0x280, -0x080, 0x1C0, 0x200,  0x200, 0x200,  0x380};
static s16 D_us_80180EA0[] = {
    0x100,  -0x040, -0x080, -0x100, 0x000, 0x000, -0x100,
    -0x080, -0x100, 0x1C0,  0x100,  0x180, 0x1C0, 0x180};
static unkStr_801CDD80 D_us_80180EBC[] = {{1, D_us_80180E4C}, {0, 0}};
static unkStr_801CDD80 D_us_80180ECC[] = {
    {36, D_us_80180E68},
    {12, D_us_80180E84},
    {28, D_us_80180E20},
    {24, D_us_80180EA0},
    {0, 0}};
static s16 D_us_80180EF4[] = {
    0x100, 0x080,  0x040, -0x180, 0x000, -0x060, -0x1C0,
    0x000, -0x200, 0x100, 0x100,  0x400, 0x120,  0x180};
static unkStr_801CDD80 D_us_80180F10[] = {{32, D_us_80180EF4}, {0, 0}};
static s16 D_us_80180F20[] = {8, 10, 11, 0};
static s16 D_us_80180F28[] = {3, 2, 8, 10, 11, 0};
static s16 D_us_80180F34[] = {0x000, 0x000, -0x100, 0x600, 0x680, 0x000};
static unkStr_801CDD80 D_us_80180F40[] = {{18, D_us_80180F34}, {0, 0}};
static s16 D_us_80180F50[] = {
    0x300,  -0x100, 0x180, -0x290, 0x000, 0x000, -0x3C0,
    -0x380, 0x000,  0x300, -0x200, 0x080, 0x580, 0x080};
static s16 D_us_80180F6C[] = {
    0x380,  -0x100, 0x1C0, -0x300, 0x000, 0x000, -0x280,
    -0x240, 0x480,  0x700, -0x100, 0x200, 0x800, 0x080};
static s16 D_us_80180F88[] = {
    0x380,  -0x100, 0x180, -0x320, 0x000, 0x000, -0x280,
    -0x240, 0x500,  0x800, -0x0E0, 0x240, 0x900, 0x080};
static s16 D_us_80180FA4[] = {
    0x080,  -0x300, 0x300, -0x180, 0x000, 0x000, -0x400,
    -0x300, 0x500,  0x680, -0x180, 0x080, 0x900, 0x080};
static s16 D_us_80180FC0[] = {
    -0x100, -0x340, 0x300, -0x1C0, 0x000, 0x000, -0x400,
    -0x380, 0x300,  0x600, -0x300, 0x080, 0x700, 0x080};
static s16 D_us_80180FDC[] = {
    -0x180, -0x320, 0x300, -0x1C0, 0x000,  0x000, -0x400,
    -0x340, 0x180,  0x200, -0x200, -0x080, 0x200, 0x080};
static s16 D_us_80180FF8[] = {
    0x000,  -0x280, 0x380, -0x100, 0x000,  0x000, -0x300,
    -0x300, 0x0C0,  0x280, -0x200, -0x080, 0x280, 0x080};
static unkStr_801CDD80 D_us_80181014[] = {
    {40, D_us_80180F50}, {16, D_us_80180F6C}, {12, D_us_80180F88},
    {4, D_us_80180FA4},  {8, D_us_80180FC0},  {6, D_us_80180FDC},
    {18, D_us_80180FF8}, {28, D_us_80180EA0}, {0, 0}};
static s16 D_us_8018105C[] = {
    0x180,  0x080, 0x080, -0x200, 0x000, -0x040, -0x200,
    -0x080, 0x200, 0x280, -0x100, 0x300, 0x280,  0x380};
static s16 D_us_80181078[] = {
    0x280, 0x0C0, 0x100, -0x240, 0x000, -0x040, -0x100,
    0x000, 0x300, 0x500, -0x280, 0x100, 0x700,  0x180};
static s16 D_us_80181094[] = {
    0x240, 0x100, -0x180, -0x260, 0x000, -0x040, -0x020,
    0x000, 0x580, 0x700,  -0x280, 0x1A0, 0x900,  0x1A0};
static s16 D_us_801810B0[] = {
    0x200, 0x100, -0x180, -0x180, 0x000, -0x040, 0x020,
    0x040, 0x600, 0x780,  -0x280, 0x180, 0x880,  0x180};
static s16 D_us_801810CC[] = {
    0x100, 0x080, -0x180, -0x240, 0x000, -0x040, -0x020,
    0x000, 0x2C0, 0x600,  -0x080, 0x200, 0x700,  0x200};
static unkStr_801CDD80 D_us_801810E8[] = {
    {16, D_us_80180E20},
    {8, D_us_80180EA0},
    {18, D_us_8018105C},
    {8, D_us_80181078},
    {6, D_us_80181094},
    {24, D_us_801810B0},
    {0, 0}};
static unkStr_801CDD80 D_us_80181120[] = {
    {16, D_us_801810CC}, {12, D_us_80180EA0}, {0, 0}};
static s16 D_us_80181138[] = {
    -0x080, -0x100, 0x080, -0x180, 0x000, 0x000, -0x100,
    -0x040, -0x100, 0x180, 0x200,  0x480, 0x300, 0x500};
static s16 D_us_80181154[] = {
    -0x180, -0x200, 0x280, -0x1C0, 0x000, 0x000, -0x100,
    -0x040, 0x100,  0x480, -0x200, 0x100, 0x600, 0x200};
static s16 D_us_80181170[] = {
    -0x200, -0x280, 0x340, 0x080,  0x000,  0x000, -0x280,
    -0x040, 0x380,  0x500, -0x400, -0x180, 0x500, -0x180};
static s16 D_us_8018118C[] = {
    -0x200, -0x280, 0x340, 0x080,  0x000,  0x000, -0x300,
    -0x200, 0x300,  0x480, -0x380, -0x100, 0x480, -0x080};
static unkStr_801CDD80 D_us_801811A8[] = {
    {16, D_us_80180EA0}, {16, D_us_80181138}, {8, D_us_80181154},
    {6, D_us_80181170},  {24, D_us_8018118C}, {0, 0}};
static s16 D_us_801811D8[] = {3, 4, 6, 8, 10, 7, 11, 0};
static s16 D_us_801811E8[] = {
    -0x300, 0x300, 0x480, -0x380, -0x100, 0x480, -0x080, 0x000};
static s16 D_us_801811F8[] = {
    -0x2F0, 0x2E0, 0x4A0, -0x360, -0x0E0, 0x490, -0x060, 0x000};
static unkStr_801CDD80 D_us_80181208[] = {
    {2, D_us_801811E8}, {2, D_us_801811F8}, {0, 0}};
static s16 D_us_80181220[] = {
    -0x100, -0x240, 0x380, 0x100,  0x000, -0x040, -0x100,
    0x000,  0x280,  0x600, -0x200, 0x200, 0x700,  0x240};
static s16 D_us_8018123C[] = {
    -0x0C0, -0x200, 0x300, 0x0C0,  0x000, 0x000, -0x080,
    0x040,  0x240,  0x480, -0x240, 0x280, 0x680, 0x2C0};
static unkStr_801CDD80 D_us_80181258[] = {
    {6, D_us_80181220}, {24, D_us_8018123C}, {48, D_us_80180EA0}, {0, 0}};
static s16 D_us_80181278[] = {
    0x180,  0x100,  0x080,  -0x1A0, 0x000, 0x000, -0x180,
    -0x100, -0x200, -0x080, 0x200,  0x380, 0x480, 0x400};
static s16 D_us_80181294[] = {
    0x180,  0x100,  0x080, -0x1A0, 0x000, 0x000, -0x1C0,
    -0x180, -0x1C0, 0x020, 0x1C0,  0x2C0, 0x460, 0x400};
static unkStr_801CDD80 D_us_801812B0[] = {
    {16, D_us_80180EA0}, {10, D_us_80181278}, {0, 0}};
static unkStr_801CDD80 D_us_801812C8[] = {
    {64, D_us_80181294}, {16, D_us_80181294}, {0, 0}};
static s16 D_us_801812E0[] = {
    0x200, 0x100,  -0x100, -0x200, 0x000, 0x000, 0x040,
    0x000, -0x280, -0x040, 0x600,  0x840, 0x2C0, 0x880};
static s16 D_us_801812FC[] = {
    0x180, 0x100,  -0x0A0, -0x180, 0x000, 0x000, 0x080,
    0x040, -0x2A0, -0x060, 0x640,  0x880, 0x240, 0x8A0};
static unkStr_801CDD80 D_us_80181318[] = {
    {8, D_us_801812E0}, {32, D_us_801812FC}, {0, 0}};
static s16 D_us_80181330[] = {0x040, -0x020, 0x020,  -0x220, 0x000, -0x100,
                              0x000, -0x0C0, -0x0C0, 0x020,  0x100, 0x000};
static s16 D_us_80181348[] = {-0x090, -0x090, 0x158, 0x000,  0x000,  -0x020,
                              0x000,  0x080,  0x100, -0x0C0, -0x0C0, 0x000};
static s16 D_us_80181360[] = {-0x100, -0x180, 0x100, 0x0C0,  0x000,  0x040,
                              0x000,  0x100,  0x280, -0x140, -0x140, 0x000};
static unkStr_801CDD80 D_us_80181378[] = {
    {16, D_us_80181330}, {16, D_us_80181348}, {16, D_us_80181360}, {0, 0}};
static s16 D_us_80181398[] = {0x200, 0x0C0,  -0x100, -0x180, 0x000, -0x040,
                              0x000, -0x140, -0x140, 0x100,  0x280, 0x000};
static unkStr_801CDD80 D_us_801813B0[] = {
    {24, D_us_80181348}, {24, D_us_80181330}, {24, D_us_80181398}, {0, 0}};
static s16 D_us_801813D0[] = {0x100,  0x040,  0x080, -0x400, 0x000, -0x380,
                              -0x0C0, -0x0C0, 0x080, 0x000,  0x300, 0x000};
static s16 D_us_801813E8[] = {0x200,  -0x100, 0x100, -0x300, 0x000, -0x400,
                              -0x0E0, -0x040, 0x100, -0x080, 0x240, 0x000};
static s16 D_us_80181400[] = {-0x140, -0x180, 0x240, -0x400, 0x000, -0x400,
                              -0x100, -0x100, 0x2C0, -0x100, 0x040, 0x000};
static s16 D_us_80181418[] = {-0x1C0, -0x200, 0x2C0, -0x200, 0x000, -0x200,
                              -0x0E0, 0x000,  0x440, -0x140, 0x000, 0x000};
static s16 D_us_80181430[] = {-0x0C0, -0x300, 0x240, -0x100, -0x180, 0x000,
                              -0x0C0, 0x000,  0x440, -0x180, -0x040, 0x000};
static s16 D_us_80181448[] = {0x020,  -0x380, 0x1C0, 0x000,  -0x240, 0x100,
                              -0x100, 0x000,  0x400, -0x140, 0x000,  0x000};
static s16 D_us_80181460[] = {0x080,  -0x400, 0x100, 0x040,  -0x380, 0x100,
                              -0x140, 0x000,  0x300, -0x0C0, 0x080,  0x000};
static s16 D_us_80181478[] = {0x300,  -0x200, 0x180, -0x080, -0x180, 0x080,
                              -0x300, 0x080,  0x180, 0x0C0,  0x080,  0x000};
static s16 D_us_80181490[] = {0x280,  -0x180, 0x280, -0x180, 0x100, -0x100,
                              -0x200, 0x080,  0x180, 0x0C0,  0x080, 0x000};
static unkStr_801CDD80 D_us_801814A8[] = {
    {24, D_us_801813E8}, {10, D_us_80181400}, {8, D_us_80181418}, {0, 0}};
static unkStr_801CDD80 D_us_801814C8[] = {
    {7, D_us_80181430},
    {7, D_us_80181448},
    {7, D_us_80181460},
    {16, D_us_80181478},
    {32, D_us_80181490},
    {64, D_us_80181490},
    {0, 0}};
static s16 D_us_80181500[] = {0x000, 0x000, 0x080, -0x080, 0x000, 0x000,
                              0x000, 0x000, 0x000, 0x000,  0x000, 0x000};
static unkStr_801CDD80 D_us_80181518[] = {{32, D_us_80181500}, {0, 0}};
static s16 D_us_80181528[] = {0x080, -0x040, 0x300,  -0x200, 0x000, -0x200,
                              0x100, -0x080, -0x100, 0x300,  0x100, 0x180};
static s16 D_us_80181540[] = {0x0A0, -0x040, 0x400, 0x300, 0x000,  0x300,
                              0x180, -0x080, 0x000, 0x400, -0x1C0, 0x000};
static s16 D_us_80181558[] = {0x080, -0x040, 0x500, 0x380, 0x000,  0x400,
                              0x180, -0x080, 0x100, 0x500, -0x200, 0x000};
static s16 D_us_80181570[] = {0x080, -0x040, 0x480, 0x300, 0x000,  0x300,
                              0x180, -0x080, 0x080, 0x300, -0x100, 0x080};
static unkStr_801CDD80 D_us_80181588[] = {
    {12, D_us_80180E20},
    {8, D_us_80181528},
    {8, D_us_80181540},
    {16, D_us_80181558},
    {16, D_us_80181570},
    {32, D_us_80180EA0},
    {0, 0}};
static s16 D_us_801815C0[] = {
    0x100, -0x040, -0x180, -0x200, 0x000, -0x100, 0x100,
    0x180, -0x100, 0x180,  0x180,  0x300, 0x200,  0x300};
static unkStr_801CDD80 D_us_801815DC[] = {
    {12, D_us_801815C0}, {18, D_us_80180E20}, {0, 0}};
static s16 D_us_801815F4[] = {
    0x300,  0x000,  0x100,  -0x300, 0x000, -0x080, -0x200,
    -0x180, -0x200, -0x100, 0x180,  0x180, 0x360,  0x200};
static s16 D_us_80181610[] = {
    0x500,  -0x100, 0x100,  -0x500, 0x000, -0x100, -0x200,
    -0x180, -0x200, -0x100, 0x180,  0x180, 0x360,  0x200};
static s16 D_us_8018162C[] = {
    0x500,  -0x100, 0x100,  -0x500, 0x000, -0x100, -0x180,
    -0x100, -0x200, -0x100, 0x180,  0x180, 0x360,  0x200};
static s16 D_us_80181648[] = {
    0x500,  -0x100, 0x100, -0x500, 0x000, -0x100, -0x1A0,
    -0x180, -0x100, 0x000, 0x180,  0x180, 0x480,  0x200};
static s16 D_us_80181664[] = {
    0x500,  -0x100, 0x100, -0x500, 0x000, -0x100, -0x200,
    -0x300, 0x300,  0x400, 0x180,  0x180, 0x600,  0x200};
static s16 D_us_80181680[] = {
    0x500,  -0x100, 0x100, -0x500, 0x000, -0x100, -0x240,
    -0x300, 0x380,  0x480, 0x180,  0x1A0, 0x700,  0x200};
static s16 D_us_8018169C[] = {
    0x380,  -0x100, -0x080, -0x380, 0x000, 0x000, -0x380,
    -0x400, 0x280,  0x480,  0x200,  0x280, 0x700, 0x300};
static s16 D_us_801816B8[] = {
    0x780,  0x180, 0x100, -0x380, 0x000, 0x000, 0x000,
    -0x100, 0x100, 0x480, 0x400,  0x600, 0x700, 0x700};
static unkStr_801CDD80 D_us_801816D4[] = {
    {16, D_us_80180E20}, {16, D_us_80180EA0}, {0, 0}};
static unkStr_801CDD80 D_us_801816EC[] = {
    {40, D_us_801815F4},
    {8, D_us_801815F4},
    {12, D_us_80181610},
    {32, D_us_8018162C},
    {0, 0}};
static unkStr_801CDD80 D_us_80181714[] = {
    {48, D_us_80181648}, {80, D_us_80181664}, {64, D_us_80181680}, {0, 0}};
static unkStr_801CDD80 D_us_80181734[] = {{80, D_us_8018169C}, {0, 0}};
static unkStr_801CDD80 D_us_80181744[] = {{16, D_us_801816B8}, {0, 0}};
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

void func_us_80197B1C(Entity* self) {
    Collider collider;
    Entity* ent;
    s8* hitbox;
    s16 angle;
    s16 spawnAngle;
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
                    length = self->ext.galamoth.length;
                    spawnAngle = self->ext.galamoth.rotate;
                    if (self->facingLeft) {
                        spawnAngle = -spawnAngle;
                    }
                    ent->posX.val -= (-length * rsin(spawnAngle)) << 4;
                    ent->posY.val += (-length * rcos(spawnAngle)) << 4;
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
                    length = self->ext.galamoth.length;
                    spawnAngle = self->ext.galamoth.rotate;
                    if (self->facingLeft) {
                        spawnAngle = -spawnAngle;
                    }
                    ent->posX.val -= (-length * rsin(spawnAngle)) << 4;
                    ent->posY.val += (-length * rcos(spawnAngle)) << 4;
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
            self->attackElement = g_api.enemyDefs[ENEMY_GALAMOTH].attackElement;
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

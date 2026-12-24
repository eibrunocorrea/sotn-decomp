// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo0.h"
#include <scratchpad.h>

extern s16* sprites_bo0_5[];
extern EInit D_us_80180708;
extern EInit D_us_80180714;
extern s32 D_us_801CE5B0;

#if TARGET == TARGET_PSP
extern s32 D_us_80181190;
extern s32 D_us_801CE56C;
extern s16 D_us_80181288[];
extern s16 D_us_80181298[];
extern s16 D_us_801812A8[];
extern s16 D_us_801812B8[];
extern s16* D_us_801812D0[];
extern s16 D_us_801812D8[];
#else
// set when the boss dies, read by the boss doors
s32 D_us_80181190 = 0;

static s16 D_us_80181194[][7] = {
    {0x0002, 0x0000, 0x0050, 0x0010, -0x0360, 0x000E, -0x00E0},
    {0x0002, 0x0028, 0x0050, 0x0010, -0x0360, 0x000E, -0x00E0},
    {-0x0001, 0x0040, 0x0020, 0x0010, -0x0360, 0x0013, -0x00B0},
    {-0x0002, 0x00D7, 0x0000, 0x000E, -0x02C0, 0x0012, -0x0160},
};

static s16 D_us_801811CC[][4] = {
    {0x0040, 0x0180, -0x0200, 0},
    {0x0100, -0x00C0, -0x0030, 0},
    {0x0080, 0x0200, -0x0180, 0},
    {0x00C0, -0x0080, -0x0010, 0},
};

static s16 D_us_801811EC[][4] = {
    {0x0080, 0x0140, 0x0004, 0x0014},
    {0x0100, 0x01C0, 0x0008, 0x0010},
    {0x0180, 0x0200, 0x000C, 0x000C},
    {0x0200, 0x0300, 0x001C, 0x0004},
};

static u8 D_us_8018120C[] = {
    0x30, 0x01, 0x0C, 0x01, 0x0C, 0x02, 0x0C, 0x01, 0x0C,
    0x02, 0x0C, 0x01, 0x0C, 0x01, 0x0C, 0x01, 0x00, 0x00,
};

static u8 D_us_80181220[] = {
    0x08, 0x01, 0x08, 0x02, 0x08, 0x03, 0x08, 0x02, 0x08,
    0x04, 0x08, 0x05, 0x08, 0x06, 0x08, 0x03, 0x00, 0x00,
};

static u8 D_us_80181234[] = {
    0x08, 0x01, 0x08, 0x02, 0x08, 0x03, 0x08, 0x04, 0x08,
    0x03, 0x08, 0x05, 0x08, 0x03, 0x08, 0x02, 0xFF, 0x00,
};

// angles of the tail segments, one set per pose
static s16 D_us_80181248[] = {
    -0x0200, -0x00C0, 0x00C0, 0x0280, 0x0180, -0x0100, -0x0200, -0x0300,
};

static s16 D_us_80181258[] = {
    0x0000, 0x0200, 0x0100, 0x0000, -0x0200, -0x0300, 0x0000, 0x0200,
};

static s16 D_us_80181268[] = {
    -0x0340, -0x0220, -0x01C0, -0x0080, 0x0180, 0x0240, 0x0040, -0x0140,
};

static s16 D_us_80181278[] = {
    -0x0100, 0x01C0, 0x0300, 0x0180, 0x0000, -0x0200, -0x0400, -0x0480,
};

static s16 D_us_80181288[] = {
    -0x01A0, -0x0200, -0x0280, -0x02C0, -0x0300, -0x0340, -0x0380, -0x0400,
};

static s16 D_us_80181298[] = {
    -0x0180, -0x01C0, -0x0240, -0x02C0, -0x0300, -0x0320, -0x0300, -0x0200,
};

static s16 D_us_801812A8[] = {
    -0x0080, 0x0000, 0x0080, 0x0100, 0x0200, 0x0240, 0x0200, 0x0180,
};

static s16 D_us_801812B8[] = {
    -0x0180, -0x0280, -0x0380, -0x0400, -0x0480, -0x0500, -0x0580, -0x0600,
};

// unused
static s16* D_us_801812C8[] = {D_us_80181248, D_us_80181258};

static s16* D_us_801812D0[] = {D_us_80181268, D_us_80181278};

static s16 D_us_801812D8[] = {0, 3, 7, 8, 9, 4};

s32 D_us_801CE56C;
#endif

Primitive* FindFirstUnkPrim2(Primitive* prim, u8 index);
s32 func_us_801B163C(s16* value, s16 target, s16 speed);
Primitive* func_us_801B2690(OlroxPrim* part, Primitive* prim, u8 side);
Primitive* func_us_801B30AC(Primitive* prim);

void func_us_801B13A8(Primitive* prim) {
    s16* data;
    s16 x;
    s16 y;
    s16 u;
    s16 v;
    s16 width;
    s16 height;

    data = sprites_bo0_5[g_CurrentEntity->animCurFrame];
    data += 2;
    u = g_CurrentEntity->unk5A & 1;
    u = u * 0x7F;
    v = (g_CurrentEntity->unk5A & 2) >> 1;
    v = v * 0x7F;
    x = g_CurrentEntity->posX.i.hi;
    if (g_CurrentEntity->facingLeft) {
        x -= *data++;
    } else {
        x += *data++;
    }
    y = g_CurrentEntity->posY.i.hi + *data++;
    width = *data++;
    height = *data++;
    if (g_CurrentEntity->facingLeft) {
        prim->x0 = x - width + 1;
        prim->y0 = y;
        prim->x1 = x + 1;
        prim->y1 = y;
        prim->x2 = x - width + 1;
        prim->y2 = y + height;
        prim->x3 = x + 1;
        prim->y3 = y + height;
    } else {
        prim->x0 = x;
        prim->y0 = y;
        prim->x1 = x + width;
        prim->y1 = y;
        prim->x2 = x;
        prim->y2 = y + height;
        prim->x3 = x + width;
        prim->y3 = y + height;
    }
    prim->clut = *data++;
    if (*data & 1) {
        u += 0x7F;
    }
    if (*data & 2) {
        v += 0x7F;
    }
    data++;
    if (g_CurrentEntity->facingLeft) {
        prim->u1 = prim->u3 = u + *data++;
        prim->v0 = prim->v1 = v + *data++;
        prim->u0 = prim->u2 = u + *data++;
        prim->v2 = prim->v3 = v + *data++;
    } else {
        prim->u0 = prim->u2 = u + *data++;
        prim->v0 = prim->v1 = v + *data++;
        prim->u1 = prim->u3 = u + *data++;
        prim->v2 = prim->v3 = v + *data++;
    }
}

void func_us_801B1590(u8 step) {
    OlroxPrim* part;

    g_CurrentEntity->step = step;
    g_CurrentEntity->step_s = 0;
    part = g_CurrentEntity->ext.et_801B365C.unk80;
    part->step = 0;
    part = part->unk18;
    part->step = 0;
}

#include "../../st/approach_s16.h"

s32 func_us_801B163C(s16* value, s16 target, s16 speed) {
    s16* velocity;
    s16 delta;
    s16 difference;
    s32 acceleration;

    velocity = value + 1;
    acceleration = speed / 16;
    if (!acceleration) {
        acceleration = 1;
    }
    difference = target - *value;
    delta = *velocity;
    if (difference > 0) {
        if (delta < speed) {
            delta += acceleration;
        } else {
            delta -= acceleration;
        }
    } else {
        if (delta > -speed) {
            delta -= acceleration;
        } else {
            delta += acceleration;
        }
    }
    if (abs(difference) < abs(delta)) {
        *value = target;
        *velocity = difference;
        return 1;
    }
    *value += delta;
    *velocity = delta;
    return 0;
}

s32 func_us_801B171C(OlroxPrim* prim, s16 x, s16 y, s16 speed) {
    s16* value;
    s16* delta;
    s16 difference;
    s16 target;
    s32 i;
    s32 moved;

    moved = 0;
    value = &prim->unk0C;
    delta = &prim->unk0E;
    target = x;
    for (i = 0; i < 2; i++) {
        difference = target - *value;
        if (abs(difference) < speed) {
            *value = target;
            *delta = difference;
        } else {
            if (difference > 0) {
                *value += speed;
                *delta = speed;
            } else {
                *value -= speed;
                *delta = -speed;
            }
            moved |= 1;
        }
        value = &prim->unk10;
        delta = &prim->unk12;
        target = y;
    }
    return moved ^ 1;
}

void func_us_801B17BC(OlroxPrim* prim) {
    switch (prim->step) {
    case 0:
        if (func_us_801B171C(prim, ROT(-90), ROT(45), 0x18)) {
            prim->step++;
        }
        break;
    case 1:
        if (func_us_801B171C(prim, ROT(-90), ROT(-5.625), 0x20)) {
            prim->step++;
        }
        break;
    case 2:
        if (func_us_801B171C(prim, ROT(-67.5), ROT(-5.625), 0x20)) {
            prim->step++;
        }
        break;
    }
}

void func_us_801B1864(OlroxPrim* prim) {
    switch (prim->step) {
    case 0:
        if (func_us_801B171C(prim, ROT(-5.625), ROT(5.625), 0x1C)) {
            prim->step++;
        }
        if (g_CurrentEntity->ext.et_801B365C.unk90 > -0x100) {
            g_CurrentEntity->ext.et_801B365C.unk90 -= 0xC;
        }
        break;
    case 1:
        if (func_us_801B171C(prim, ROT(-22.5), ROT(67.5), 0x18)) {
            prim->step++;
        }
        if (g_CurrentEntity->ext.et_801B365C.unk90 < 0x100) {
            g_CurrentEntity->ext.et_801B365C.unk90 += 8;
        }
        break;
    }
}

void func_us_801B1950(OlroxPrim* prim) {
    switch (prim->step) {
    case 0:
        if (func_us_801B171C(prim, ROT(-45), ROT(67.5), 0x18)) {
            prim->step++;
        }
        break;
    case 1:
        if (func_us_801B171C(prim, ROT(0), ROT(56.25), 0x1C)) {
            prim->step++;
        }
        break;
    case 2:
        if (func_us_801B171C(prim, ROT(11.25), ROT(33.75), 0x18)) {
            prim->step++;
        }
        break;
    }
}

void func_us_801B19FC(OlroxPrim* prim) {
    switch (prim->step) {
    case 0:
        if (func_us_801B171C(prim, ROT(-11.25), ROT(11.25), 0x1C)) {
            prim->step++;
        }
        if (g_CurrentEntity->ext.et_801B365C.unk90 > -0x100) {
            g_CurrentEntity->ext.et_801B365C.unk90 -= 0x10;
        }
        break;
    case 1:
        if (func_us_801B171C(prim, ROT(-22.5), ROT(0), 0x18)) {
            prim->step++;
        }
        break;
    case 2:
        if (func_us_801B171C(prim, ROT(-56.25), ROT(-16.875), 0x14)) {
            prim->step++;
        }
        if (g_CurrentEntity->ext.et_801B365C.unk90 < 0x100) {
            g_CurrentEntity->ext.et_801B365C.unk90 += 0x10;
        }
        break;
    }
}

s32 func_us_801B1B30(OlroxPrim* prim) {
    s32 result;
    OlroxPrim* other;

    other = prim->unk18;
    switch (prim->step) {
    case 0:
        result = func_us_801B171C(prim, ROT(-33.75), ROT(0), 0x20);
        result += func_us_801B171C(other, ROT(11.25), ROT(56.25), 0x20);
        if (result == 2) {
            prim->step++;
        }
        break;
    case 1:
        result = func_us_801B171C(prim, ROT(-45), ROT(-22.5), 0x40);
        func_us_801B171C(other, ROT(-22.5), ROT(56.25), 0x40);
        if (result) {
            prim->step++;
        }
        break;
    case 2:
        result = func_us_801B171C(prim, ROT(-56.25), ROT(-45), 0x60);
        func_us_801B171C(other, ROT(-33.75), ROT(67.5), 0x40);
        if (result) {
            return true;
        }
        break;
    }
    return false;
}

s32 func_us_801B1C60(OlroxPrim* part) {
    s32 result;
    OlroxPrim* other;

    other = part->unk18;
    func_us_801B163C(&g_CurrentEntity->ext.et_801B365C.unk90, -0x100, 0xC);
    result = func_us_801B171C(part, ROT(-39.375), ROT(56.25), 0x10);
    result += func_us_801B171C(other, ROT(-78.75), ROT(28.125), 0x10);
    if (result == 2) {
        return true;
    }
    return false;
}

s32 func_us_801B1CE0(OlroxPrim* prim) {
    s32 result;
    OlroxPrim* other;

    other = prim->unk18;
    result =
        func_us_801B163C(&g_CurrentEntity->ext.et_801B365C.unk90, 0x180, 0x40);
    switch (prim->step) {
    case 0:
        result += func_us_801B171C(prim, ROT(-8.4375), ROT(73.125), 0x18);
        if (func_us_801B171C(other, ROT(-112.5), ROT(11.25), 0x20)) {
            prim->step++;
        }
        break;
    case 1:
        result += func_us_801B171C(prim, ROT(-5.625), ROT(73.125), 0x18);
        result += func_us_801B171C(other, ROT(-84.375), ROT(19.6875), 0x20);
        if (result == 3) {
            return true;
        }
        break;
    }
    return false;
}

s32 func_us_801B1DDC(OlroxPrim* part) {
    s32 result;
    OlroxPrim* other;

    other = part->unk18;
    func_us_801B163C(&g_CurrentEntity->ext.et_801B365C.unk90, 0, 0xC);
    result = func_us_801B171C(part, ROT(-61.875), ROT(61.875), 0x28);
    result += func_us_801B171C(other, ROT(-22.5), ROT(84.375), 0x38);
    if (result == 2) {
        return true;
    }
    return false;
}

s32 func_us_801B1E5C(OlroxPrim* part) {
    s32 result;
    OlroxPrim* other;

    other = part->unk18;
    func_us_801B163C(&g_CurrentEntity->ext.et_801B365C.unk90, 0, 0xC);
    result = func_us_801B171C(part, ROT(-5.625), ROT(5.625), 0x60);
    result += func_us_801B171C(other, ROT(-45), ROT(56.25), 0x50);
    if (result == 2) {
        return true;
    }
    return false;
}

s32 func_us_801B1EDC(OlroxPrim* part) {
    s32 result;
    OlroxPrim* other;

    other = part->unk18;
    func_us_801B163C(&g_CurrentEntity->ext.et_801B365C.unk90, 0, 0x10);
    result = func_us_801B171C(part, ROT(-45), ROT(45), 0x60);
    result += func_us_801B171C(other, ROT(-45), ROT(33.75), 0x40);
    if (result == 2) {
        return true;
    }
    return false;
}

s32 func_us_801B1F5C(OlroxPrim* prim) {
    s32 result;
    OlroxPrim* other;

    other = prim->unk18;
    switch (prim->step) {
    case 0:
        result = func_us_801B171C(prim, ROT(-11.25), ROT(11.25), 0x20);
        result += func_us_801B171C(other, ROT(0), ROT(33.75), 0xC);
        if (result == 2) {
            prim->step++;
        }
        break;
    case 1:
        result = func_us_801B171C(prim, ROT(-67.5), ROT(0), 0x28);
        result += func_us_801B171C(other, ROT(11.25), ROT(22.5), 0xC);
        if (result == 2) {
            return true;
        }
        break;
    }
    return false;
}

void func_us_801B2044(OlroxPrim* prim) {
    switch (prim->step) {
    case 0:
        if (func_us_801B171C(prim, ROT(-90), ROT(45), 8)) {
            prim->step++;
        }
        break;
    case 1:
        if (func_us_801B171C(prim, ROT(-90), ROT(-5.625), 8)) {
            prim->step++;
        }
        break;
    case 2:
        if (func_us_801B171C(prim, ROT(-67.5), ROT(-5.625), 0xC)) {
            prim->step++;
        }
        break;
    }
}

void func_us_801B20F4(OlroxPrim* prim) {
    switch (prim->step) {
    case 0:
        if (func_us_801B171C(prim, ROT(-5.625), ROT(5.625), 8)) {
            prim->step++;
        }
        break;
    case 1:
        if (func_us_801B171C(prim, ROT(-22.5), ROT(78.75), 0x14)) {
            prim->step++;
        }
        break;
    }
}

s16 func_us_801B2178(OlroxPrim* prim) {
    s16 posY;
    u16 hitKind;

    posY = g_Tilemap.scrollY.i.hi + prim->unk20.i.hi;
    if (posY >= 0x1CC) {
        posY = 0x1CC - posY;
        hitKind = 1;
    } else {
        posY = 0;
        hitKind = 0;
    }
    prim->priority = hitKind;
    FntPrint("hit_kind %x\n", hitKind);
    return posY;
}

void func_us_801B21F0(void) {
    OlroxPrim* part;
    s16 angle2;
    s16 angle1;
    s32 midX;
    s32 midY;
    s32 endX;
    s32 baseX;
    s32 baseY;
    s32 endY;
    Entity* child1;
    Entity* child2;

    child1 = g_CurrentEntity + 1;
    child2 = g_CurrentEntity + 2;
    part = g_CurrentEntity->ext.et_801B365C.unk80;
    part->unk1C.val = child1->posX.val;
    part->unk20.val = child1->posY.val;
    part = g_CurrentEntity->ext.et_801B365C.unk84;
    part->unk1C.val = child2->posX.val;
    part->unk20.val = child2->posY.val;
    if (g_CurrentEntity->ext.et_801B365C.unk88 == 0) {
        part = g_CurrentEntity->ext.et_801B365C.unk80;
    } else {
        part = g_CurrentEntity->ext.et_801B365C.unk84;
    }
    endX = part->unk1C.val;
    endY = part->unk20.val;
    if (g_CurrentEntity->facingLeft) {
        angle1 = ROT(270) - part->unk10;
    } else {
        angle1 = part->unk10 + ROT(270);
    }
    midX = endX - rcos(angle1) * 42 * 16;
    midY = endY + rsin(angle1) * 42 * 16;
    part->unk28.val = midX;
    part->unk2C.val = midY;
    if (g_CurrentEntity->facingLeft) {
        angle2 = ROT(270) - part->unk0C;
    } else {
        angle2 = part->unk0C + ROT(270);
    }
    baseX = midX - rcos(angle2) * 28 * 16;
    baseY = midY + rsin(angle2) * 28 * 16;
    part->unk14 = endX - baseX;
    if (!g_CurrentEntity->facingLeft) {
        part->unk14 = -part->unk14;
    }
    g_CurrentEntity->posX.val = baseX;
    g_CurrentEntity->posY.val = baseY - FIX(4);
    part = part->unk18;
    if (g_CurrentEntity->facingLeft) {
        angle2 = ROT(270) - part->unk0C;
    } else {
        angle2 = part->unk0C + ROT(270);
    }
    midX = baseX + rcos(angle2) * 28 * 16;
    midY = baseY - rsin(angle2) * 28 * 16;
    part->unk28.val = midX;
    part->unk2C.val = midY;
    if (g_CurrentEntity->facingLeft) {
        angle1 = ROT(270) - part->unk10;
    } else {
        angle1 = part->unk10 + ROT(270);
    }
    endX = midX + rcos(angle1) * 42 * 16;
    endY = midY - rsin(angle1) * 42 * 16;
    part->unk1C.val = endX;
    part->unk20.val = endY;
    part->unk14 = baseX - endX;
    if (g_CurrentEntity->facingLeft) {
        part->unk14 = -part->unk14;
    }
}

void func_us_801B24CC(void) {
    OlroxPrim* part;
    s16 angle1;
    s16 angle2;
    s32 baseX;
    s32 midX;
    s32 midY;
    s32 endX;
    s32 i;
    s32 baseY;
    s32 endY;
    Entity* child1;
    Entity* child2;

    child1 = g_CurrentEntity + 1;
    child2 = g_CurrentEntity + 2;
    part = g_CurrentEntity->ext.et_801B365C.unk80;
    part->unk1C.val = child1->posX.val;
    part->unk20.val = child1->posY.val;
    part = g_CurrentEntity->ext.et_801B365C.unk84;
    part->unk1C.val = child2->posX.val;
    part->unk20.val = child2->posY.val;
    part = g_CurrentEntity->ext.et_801B365C.unk80;
    for (i = 0; i < 2; i++) {
        baseX = g_CurrentEntity->posX.val;
        baseY = g_CurrentEntity->posY.val;
        if (g_CurrentEntity->facingLeft) {
            angle1 = ROT(270) - part->unk0C;
        } else {
            angle1 = part->unk0C + ROT(270);
        }
        midX = baseX + rcos(angle1) * 28 * 16;
        midY = baseY - rsin(angle1) * 28 * 16;
        part->unk28.val = midX;
        part->unk2C.val = midY;
        if (g_CurrentEntity->facingLeft) {
            angle2 = ROT(270) - part->unk10;
        } else {
            angle2 = part->unk10 + ROT(270);
        }
        endX = midX + rcos(angle2) * 42 * 16;
        endY = midY - rsin(angle2) * 42 * 16;
        part->unk1C.val = endX;
        part->unk20.val = endY;
        part->unk14 = endX - baseX;
        if (g_CurrentEntity->facingLeft) {
            part->unk14 = -part->unk14;
        }
        part = part->unk18;
    }
}

#if TARGET == TARGET_PSP
INCLUDE_ASM("boss/bo0/nonmatchings/e_true_form", func_us_801B2690);
#else
Primitive* func_us_801B2690(OlroxPrim* part, Primitive* prim, u8 side) {
    u16 clut;
    s16 scrollY;
    s16 x0;
    s16 x1;
    s16 x2;
    s16 x3;
    s16 x4;
    s16 x5;
    s16 y0;
    s16 y1;
    s16 y2;
    s16 y3;
    s16 y4;
    s16 y5;
    s32 endX;
    s32 endY;
    s16 midAngle;
    s16 angle1;
    s16 angle2;
    s16 angle;
    s16 length;
    s16 turn;
    s32 posX;
    s32 posY;
    s32 midX;
    s32 midY;

    if (!D_us_801CE5B0) {
        scrollY = g_Tilemap.scrollY.i.hi;
    } else {
        scrollY = 0xE0;
    }
    if (side) {
        clut = 0x20B;
    } else {
        clut = 0x218;
    }
    side *= 2;
    posX = g_CurrentEntity->posX.i.hi;
    posY = g_CurrentEntity->posY.i.hi + 4;
    midX = part->unk28.i.hi;
    midY = part->unk2C.i.hi;
    endX = part->unk1C.i.hi;
    endY = part->unk20.i.hi;
    angle1 = part->unk0C;
    if (g_CurrentEntity->facingLeft) {
        angle1 = -angle1;
    } else {
        angle1 += ROT(180);
    }
    angle2 = part->unk10;
    if (g_CurrentEntity->facingLeft) {
        angle2 = -angle2;
    } else {
        angle2 += ROT(180);
    }
    midAngle = angle1 + (angle2 - angle1) / 2;
    x2 = rcos(angle1) * 12 >> 12;
    x5 = -x2;
    y2 = -(rsin(angle1) * 12) >> 12;
    y5 = -y2;
    x2 += posX;
    y2 += posY;
    x5 += posX;
    y5 += posY;
    x1 = x4 = midX;
    y1 = y4 = midY;
    if (!g_CurrentEntity->facingLeft) {
        angle = angle1 + ROT(180) - angle2;
        if (angle > ROT(90)) {
            angle = ROT(90);
        }
    } else {
        angle = part->unk0C + ROT(180) - part->unk10;
        if (angle > ROT(90)) {
            angle = ROT(90);
        }
    }
    length = 12;
    length += rcos(angle) * 24 >> 12;
    x1 += rcos(midAngle) * 12 >> 12;
    y1 += -(rsin(midAngle) * 12) >> 12;
    x4 -= length * rcos(midAngle) >> 12;
    y4 -= -(length * rsin(midAngle)) >> 12;
    x0 = x3 = endX;
    y0 = y3 = endY;
    x0 += rcos(angle2) * 6 >> 12;
    y0 += -(rsin(angle2) * 6) >> 12;
    x3 += -(rcos(angle2) * 6) >> 12;
    y3 += rsin(angle2) * 6 >> 12;
    prim->tpage = 0x14;
    prim->clut = clut;
    prim->u0 = 0x4C;
    prim->u1 = 0x6C;
    prim->u2 = 0x5C;
    prim->u3 = 0x6C;
    prim->v0 = 0x72;
    prim->v1 = 0x64;
    prim->v2 = 0x80;
    prim->v3 = 0x80;
    prim->x0 = x1;
    prim->x1 = x2;
    prim->x2 = x4;
    prim->x3 = x5;
    prim->y0 = y1;
    prim->y1 = y2;
    prim->y2 = y4;
    prim->y3 = y5;
    prim->priority = side + D_us_801CE56C;
    prim->drawMode = DRAW_UNK02;
    prim = prim->next;
    prim->tpage = 0x14;
    prim->clut = clut;
    prim->u0 = 0x74;
    prim->u1 = 0x68;
    prim->u2 = 0x80;
    prim->u3 = 0x76;
    prim->v0 = 0x4E;
    prim->v1 = 0x30;
    prim->v2 = 0x46;
    prim->v3 = 0x20;
    prim->x0 = x0;
    prim->x1 = x1;
    prim->x2 = x3;
    prim->x3 = x4;
    prim->y0 = y0;
    prim->y1 = y1;
    prim->y2 = y3;
    prim->y3 = y4;
    prim->priority = side + D_us_801CE56C;
    prim->drawMode = DRAW_UNK02;
    prim = prim->next;
    angle = part->unk10;
    if (g_CurrentEntity->facingLeft) {
        angle = ROT(180) - angle;
    }
    x5 = part->unk1C.i.hi;
    y5 = part->unk20.i.hi;
    x5 += rcos(angle) * 8 >> 12;
    y5 += -(rsin(angle) * 8) >> 12;
    turn = -ROT(90);
    if (g_CurrentEntity->facingLeft) {
        turn = -turn;
    }
    x5 += rcos(angle + turn) * 4 >> 12;
    y5 += -(rsin(angle + turn) * 4) >> 12;
    if ((s16)(y5 + scrollY) >= 0x1CE) {
        y5 = 0x1D0 - scrollY;
        angle = g_CurrentEntity->facingLeft ? ROT(180) : 0;
    }
    x4 = x5;
    y4 = y5;
    y4 -= rsin(angle - ROT(180)) * 16 >> 12;
    if ((s16)(y4 + scrollY) >= 0x1D0) {
        y4 = y5 + scrollY - 0x1D0;
        if (!g_CurrentEntity->facingLeft) {
            x4 -= SquareRoot0(0x100 - y4 * y4);
        } else {
            x4 += SquareRoot0(0x100 - y4 * y4);
        }
        angle = ratan2(-y4, x5 - x4);
        y4 = 0x1D0 - scrollY;
        turn = ROT(90);
        if (g_CurrentEntity->facingLeft) {
            turn = -turn;
        }
        x2 = x5 + (rcos(angle + turn) * 16 >> 12);
        y2 = y5 - (rsin(angle + turn) * 16 >> 12);
    } else {
        x4 += rcos(angle - ROT(180)) * 16 >> 12;
        turn = ROT(90);
        if (g_CurrentEntity->facingLeft) {
            turn = -turn;
        }
        x2 = x5 + (rcos(angle + turn) * 16 >> 12);
        y2 = y5 - (rsin(angle + turn) * 16 >> 12);
    }
    x1 = x4;
    y1 = y4;
    if (!g_CurrentEntity->facingLeft) {
        x1 += rcos(angle / 2 + ROT(90)) * 16 >> 12;
        y1 += -(rsin(angle / 2 + ROT(90)) * 16) >> 12;
    } else {
        x1 += rcos(angle / 2) * 16 >> 12;
        y1 += -(rsin(angle / 2) * 16) >> 12;
    }
    x3 = x4;
    y3 = y4;
    y3 -= rsin(angle + ROT(180)) * 24 >> 12;
    if ((s16)(y3 + scrollY) >= 0x1D0) {
        y3 = y4 + scrollY - 0x1D0;
        if (!g_CurrentEntity->facingLeft) {
            x3 -= SquareRoot0(0x240 - y3 * y3);
        } else {
            x3 += SquareRoot0(0x240 - y3 * y3);
        }
        angle = ratan2(-y3, x4 - x3);
        y3 = 0x1D0 - scrollY;
    } else {
        x3 += rcos(angle + ROT(180)) * 24 >> 12;
    }
    turn = ROT(90);
    if (g_CurrentEntity->facingLeft) {
        turn = -turn;
    }
    x0 = x3 + (rcos(angle + turn) * 16 >> 12);
    y0 = y3 + (-(rsin(angle + turn) * 16) >> 12);
    prim->tpage = 0x14;
    prim->clut = clut;
    prim->u0 = 0xD8;
    prim->u1 = 0xF0;
    prim->u2 = 0xD8;
    prim->u3 = 0xF0;
    prim->v0 = 0x50;
    prim->v1 = 0x50;
    prim->v2 = 0x5E;
    prim->v3 = 0x5E;
    prim->x0 = x0;
    prim->x1 = x1;
    prim->x2 = x3;
    prim->x3 = x4;
    prim->y0 = y0;
    prim->y1 = y1;
    prim->y2 = y3;
    prim->y3 = y4;
    prim->priority = side + (D_us_801CE56C + 1);
    prim->drawMode = DRAW_UNK02;
    prim = prim->next;
    prim->tpage = 0x14;
    prim->clut = clut;
    prim->u0 = 0xF0;
    prim->u1 = 0xFF;
    prim->u2 = 0xF0;
    prim->u3 = 0xFF;
    prim->v0 = 0x50;
    prim->v1 = 0x50;
    prim->v2 = 0x5E;
    prim->v3 = 0x5E;
    prim->x0 = x1;
    prim->x1 = x2;
    prim->x2 = x4;
    prim->x3 = x5;
    prim->y0 = y1;
    prim->y1 = y2;
    prim->y2 = y4;
    prim->y3 = y5;
    prim->priority = side + (D_us_801CE56C + 1);
    prim->drawMode = DRAW_UNK02;
    return prim->next;
}
#endif

#if TARGET == TARGET_PSP
INCLUDE_ASM("boss/bo0/nonmatchings/e_true_form", func_us_801B30AC);
#else
Primitive* func_us_801B30AC(Primitive* prim) {
    s16 baseX;
    s16 baseY;
    s16 angle;
    s16 midX0;
    s16 rootX1;
    s16 rootX0;
    s16 endX1;
    s16 endY1;
    s16 endX0;
    s16 midX1;
    s16 endY0;
    s16 midY0;
    s16 midY1;
    s16 rootY1;
    s16 rootY0;
    s16* data;
    Entity* child;

    baseX = g_CurrentEntity->posX.i.hi;
    baseY = g_CurrentEntity->posY.i.hi;
    data = D_us_80181194[g_CurrentEntity->ext.et_801B365C.unk89];
    if (!g_CurrentEntity->facingLeft) {
        baseX += *data++;
    } else {
        baseX -= *data++;
    }
    rootX1 = rootX0 = baseX;
    rootY1 = rootY0 = baseY;
    if (!g_CurrentEntity->facingLeft) {
        rootX0 -= 32;
        rootX1 += 8;
    } else {
        rootX0 += 32;
        rootX1 -= 8;
    }
    angle = g_CurrentEntity->ext.et_801B365C.unk90 / 2;
    if (!g_CurrentEntity->facingLeft) {
        baseX += (rcos(angle + ROT(90)) * 16 >> 12);
        baseY += (-(rsin(angle + ROT(90)) * 16) >> 12);
    } else {
        angle = ROT(180) - angle;
        baseX += (rcos(angle - ROT(90)) * 16 >> 12);
        baseY += (-(rsin(angle - ROT(90)) * 16) >> 12);
    }
    midX0 = midX1 = baseX;
    midY0 = midY1 = baseY;
    midX0 += (rcos(angle) * 8 >> 12);
    midY0 += (-(rsin(angle) * 8) >> 12);
    midX1 += (-(rcos(angle) * 32) >> 12);
    midY1 += (rsin(angle) * 32 >> 12);
    angle = g_CurrentEntity->ext.et_801B365C.unk90;
    if (!g_CurrentEntity->facingLeft) {
        baseX += (rcos(angle + ROT(90)) * 32 >> 12);
        baseY += (-(rsin(angle + ROT(90)) * 32) >> 12);
    } else {
        angle = ROT(180) - angle;
        baseX += (rcos(angle - ROT(90)) * 32 >> 12);
        baseY += (-(rsin(angle - ROT(90)) * 32) >> 12);
    }
    endX0 = endX1 = baseX;
    endY0 = endY1 = baseY;
    endX0 += (rcos(angle) * 8 >> 12);
    endY0 += (-(rsin(angle) * 8) >> 12);
    endX1 += (-(rcos(angle) * 32) >> 12);
    endY1 += (rsin(angle) * 32 >> 12);
    prim->tpage = 0x14;
    prim->clut = 0x20B;
    prim->u1 = prim->u3 = data[0];
    prim->u0 = prim->u2 = prim->u1 + 40;
    prim->v1 = prim->v0 = data[1];
    prim->v3 = prim->v2 = prim->v1 + 32;
    prim->x0 = endX0;
    prim->x1 = endX1;
    prim->x2 = midX0;
    prim->x3 = midX1;
    prim->y0 = endY0;
    prim->y1 = endY1;
    prim->y2 = midY0;
    prim->y3 = midY1;
    prim->priority = D_us_801CE56C - 1;
    prim->drawMode = DRAW_UNK02;
    prim = prim->next;
    prim->tpage = 0x14;
    prim->clut = 0x20B;
    prim->u1 = prim->u3 = data[0];
    prim->u0 = prim->u2 = prim->u1 + 40;
    prim->v1 = prim->v0 = data[1] + 32;
    prim->v3 = prim->v2 = prim->v1 + 16;
    prim->x0 = midX0;
    prim->x1 = midX1;
    prim->x2 = rootX1;
    prim->x3 = rootX0;
    prim->y0 = midY0;
    prim->y1 = midY1;
    prim->y2 = rootY1;
    prim->y3 = rootY0;
    prim->priority = D_us_801CE56C - 1;
    prim->drawMode = DRAW_UNK02;
    prim = prim->next;
    angle = g_CurrentEntity->ext.et_801B365C.unk90;
    data += 2;
    child = g_CurrentEntity + 3;
    if (!g_CurrentEntity->facingLeft) {
        child->posX.i.hi = endX1 + (data[0] * rcos(angle + data[1]) >> 12);
    } else {
        child->posX.i.hi = endX1 - (data[0] * rcos(angle + data[1]) >> 12);
    }
    child->posY.i.hi = endY1 + (-(data[0] * rsin(angle + data[1])) >> 12);
    if (g_CurrentEntity->ext.et_801B365C.unk89 == 2) {
        child->zPriority = D_us_801CE56C;
    } else {
        child->zPriority = D_us_801CE56C - 2;
    }
    data += 2;
    child = g_CurrentEntity + 7;
    if (!g_CurrentEntity->facingLeft) {
        child->posX.i.hi = endX1 + (data[0] * rcos(angle + data[1]) >> 12);
    } else {
        child->posX.i.hi = endX1 - (data[0] * rcos(angle + data[1]) >> 12);
    }
    child->posY.i.hi = endY1 + (-(data[0] * rsin(angle + data[1])) >> 12);
    return prim;
}
#endif

#if TARGET == TARGET_PSP
INCLUDE_ASM("boss/bo0/nonmatchings/e_true_form", func_us_801B365C);
#else
void func_us_801B365C(Entity* self) {
    s32 pad[2];
    Primitive* prim;
    OlroxPrim* part;
    OlroxPrim* other;
    Entity* entity;
    s32 i;
    s16 count;
    s32 primIndex;
    s16 x;
    s16 y;
    s16 distX;
    s16 distY;
    s16 posX;
    s32 side;
    u16 side2;
    u8 flag;

    FntPrint("step %x\n", self->step);
    FntPrint("step_s %x\n", self->step_s);
    x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
    if (self->facingLeft) {
        x = 0x200 - x;
    }
    FntPrint("abs_x %x\n", x);
    if (!self->ext.et_801B365C.unk9B && (self->flags & FLAG_DEAD)) {
        self->hitboxState = 0;
        if (self->step < 16) {
            func_us_801B1590(16);
        }
    }
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180708);
        self->hitboxWidth = 8;
        self->hitboxHeight = 0x10;
        self->hitboxOffY = -8;
        D_us_801CE56C = 0xA0;
        self->zPriority = D_us_801CE56C;
        self->animCurFrame = 0xB;
        CreateEntityFromEntity(E_ID(UNK_34), self, self + 1);
        CreateEntityFromEntity(E_ID(UNK_34), self, self + 2);
        CreateEntityFromEntity(E_ID(UNK_35), self, self + 3);
        CreateEntityFromEntity(E_ID(UNK_36), self, self + 4);
        CreateEntityFromEntity(E_ID(UNK_37), self, self + 7);
        CreateEntityFromEntity(E_ID(UNK_38), self, self + 9);
        (self + 9)->params = 0;
        CreateEntityFromEntity(E_ID(UNK_38), self, self + 8);
        (self + 8)->params = 1;
        primIndex = (s16)g_api.func_800EDB58(PRIM_GT4, 0x11);
        if (primIndex != -1) {
            prim = &g_PrimBuf[primIndex];
            self->primIndex = primIndex;
            self->flags |= FLAG_HAS_PRIMS;
            prim->type = PRIM_TILE;
            prim->drawMode = DRAW_HIDE;
            self->ext.et_801B365C.unk80 = (OlroxPrim*)prim;
            (self + 1)->ext.et_801B5470.unk8C = (OlroxPrim*)prim;
            prim = prim->next;
            prim->type = PRIM_TILE;
            prim->drawMode = DRAW_HIDE;
            self->ext.et_801B365C.unk84 = (OlroxPrim*)prim;
            (self + 2)->ext.et_801B5470.unk8C = (OlroxPrim*)prim;
            prim = prim->next;
            self->ext.et_801B365C.prim = prim;
            for (i = 0; i < 14; i++) {
                prim->drawMode = DRAW_HIDE;
                prim = prim->next;
            }
            self->ext.et_801B365C.unk9C = prim;
            prim->drawMode = DRAW_HIDE;
        } else {
            self->step = 0;
            return;
        }
        CreateEntityFromEntity(E_ID(UNK_3B), self, self + 5);
        (self + 5)->ext.et_801B5470.unk8C = self->ext.et_801B365C.unk80;
        CreateEntityFromEntity(E_ID(UNK_3B), self, self + 6);
        (self + 6)->ext.et_801B5470.unk8C = self->ext.et_801B365C.unk84;
        entity = self;
        for (i = 0; i < 7;) {
            i++;
            entity->nextPart = entity + 1;
            entity->parent = self + 3;
            entity++;
        }
        entity->nextPart = self;
        entity->parent = self + 3;
        part = self->ext.et_801B365C.unk80;
        (self + 3)->parent = NULL;
        part->unk18 = self->ext.et_801B365C.unk84;
        part->unk0C = -0x200;
        part->unk10 = 0x300;
        part = self->ext.et_801B365C.unk84;
        part->unk18 = self->ext.et_801B365C.unk80;
        part->unk0C = -0x380;
        part->unk10 = 0x100;
        self->ext.et_801B365C.unk88 = 1;
        self->step = 1;
        // fallthrough
    case 1:
        switch (self->step_s) {
        case 0:
            D_us_801CE56C = 0xD0;
            self->zPriority = D_us_801CE56C;
            func_us_801B21F0();
            self->step_s++;
            break;
        case 1:
            D_us_801CE56C = 0xA0;
            (self + 2)->posX.i.hi = -g_Tilemap.scrollX.i.hi;
            (self + 2)->posY.i.hi = -0x20 - g_Tilemap.scrollY.i.hi;
            self->zPriority = D_us_801CE56C;
            func_us_801B21F0();
            self->step_s++;
            break;
        case 2:
            if (!D_us_801CE5B0) {
                entity = self;
                for (i = 0; i < 8; i++, entity++) {
                    entity->flags |= FLAG_POS_CAMERA_LOCKED;
                }
                self->facingLeft = self->params;
                (self + 2)->posX.i.hi = self->posX.i.hi;
                (self + 2)->posY.i.hi = self->posY.i.hi;
                func_us_801B21F0();
                self->ext.et_801B365C.unk94 = 0x20;
                func_us_801B1590(0xC);
            }
            break;
        }
        break;
    case 2:
        if (!--self->ext.et_801B365C.unk94) {
            func_us_801B1590(0xA);
        }
        func_us_801B21F0();
        break;
    case 10:
        func_us_801B21F0();
        x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
        distX = self->posX.i.hi - PLAYER.posX.i.hi;
        distY = self->posY.i.hi - PLAYER.posY.i.hi;
        side = distX <= 0;
        side2 = side;
        if (self->facingLeft) {
            x = 0x200 - x;
        }
        if (self->ext.et_801B365C.unk98) {
            self->ext.et_801B365C.unk98 = 0;
            if (abs(distX) < 0x80) {
                if (x < 0x180) {
                    func_us_801B1590(4);
                } else {
                    func_us_801B1590(3);
                }
            } else if (self->facingLeft == side) {
                if (x > 0xD0) {
                    func_us_801B1590(3);
                } else {
                    func_us_801B1590(4);
                }
            } else if (x < 0x100) {
                func_us_801B1590(0x11);
            } else {
                func_us_801B1590(0xD);
            }
        } else {
            self->ext.et_801B365C.unk98 = 1;
            if (self->facingLeft != side2) {
                func_us_801B1590(0xD);
            } else if (abs(distX) < 0x60) {
                if (distY > 0) {
                    func_us_801B1590(0x12);
                } else if (Random() & 1) {
                    func_us_801B1590(6);
                } else {
                    func_us_801B1590(8);
                }
            } else if (distY > 0x40 || (Random() & 1)) {
                func_us_801B1590(9);
            } else {
                func_us_801B1590(8);
            }
        }
        break;
    case 3:
        if (!self->step_s) {
            x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
            if (self->facingLeft) {
                x = 0x200 - x;
            }
            if (x < 0xC0) {
                func_us_801B1590(0xA);
                break;
            }
            (self + 7)->step = 2;
            (self + 4)->step = 3;
            (self + 3)->step = 1;
            self->ext.et_801B365C.unk8A = 0;
            self->step_s++;
        }
        x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
        if (self->facingLeft) {
            x = 0x200 - x;
        }
        if (x < 0x180 && ((self + 3)->hitFlags & 3) > 1) {
            func_us_801B1590(0xE);
        }
        if (!self->ext.et_801B365C.unk88) {
            part = self->ext.et_801B365C.unk80;
        } else {
            part = self->ext.et_801B365C.unk84;
        }
        func_us_801B1864(part);
        part = part->unk18;
        func_us_801B17BC(part);
        func_us_801B21F0();
        y = func_us_801B2178(part);
        other = part->unk18;
        if (part->priority && part->unk14 > other->unk14) {
            g_api.PlaySfx(SFX_STOMP_HARD_B);
            self->ext.et_801B365C.unk8A++;
            part->step = 0;
            part->unk20.i.hi += y;
            other->step = 0;
            x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
            if (self->facingLeft) {
                x = 0x200 - x;
            }
            if (x < 0xC0 || self->ext.et_801B365C.unk8A >= 2) {
                func_us_801B1590(0xA);
            } else {
                self->ext.et_801B365C.unk88 ^= 1;
            }
        }
        break;
    case 4:
        if (!self->step_s) {
            x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
            if (self->facingLeft) {
                x = 0x200 - x;
            }
            if (x > 0x180) {
                func_us_801B1590(0xA);
                break;
            }
            (self + 7)->step = 2;
            (self + 4)->step = 3;
            (self + 3)->step = 1;
            self->ext.et_801B365C.unk8A = 0;
            self->step_s++;
        }
        x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
        if (self->facingLeft) {
            x = 0x200 - x;
        }
        if (x < 0x180 && ((self + 3)->hitFlags & 3) > 1) {
            func_us_801B1590(0xE);
        }
        if (!self->ext.et_801B365C.unk88) {
            part = self->ext.et_801B365C.unk80;
        } else {
            part = self->ext.et_801B365C.unk84;
        }
        func_us_801B19FC(part);
        part = part->unk18;
        func_us_801B1950(part);
        func_us_801B21F0();
        y = func_us_801B2178(part);
        other = part->unk18;
        if (part->priority && part->unk14 < other->unk14) {
            g_api.PlaySfx(SFX_STOMP_HARD_B);
            self->ext.et_801B365C.unk8A++;
            part->step = 0;
            part->unk20.i.hi += y;
            other->step = 0;
            x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
            if (self->facingLeft) {
                x = 0x200 - x;
            }
            if (x > 0x180 || self->ext.et_801B365C.unk8A >= 2) {
                func_us_801B1590(0xA);
            } else {
                self->ext.et_801B365C.unk88 ^= 1;
            }
        }
        break;
    case 17:
        if (!self->ext.et_801B365C.unk88) {
            part = self->ext.et_801B365C.unk80;
        } else {
            part = self->ext.et_801B365C.unk84;
        }
        other = part->unk18;
        switch (self->step_s) {
        case 0:
            part = self->ext.et_801B365C.unk80;
            other = part->unk18;
            flag = part->unk14 <= other->unk14;
            self->ext.et_801B365C.unk88 = flag;
            func_us_801B21F0();
            self->step_s++;
            // fallthrough
        case 1:
            func_us_801B21F0();
            if (func_us_801B1B30(part)) {
                part->step = 0;
                other->step = 0;
                self->velocityX = FIX(4);
                if (self->facingLeft) {
                    self->velocityX = FIX(-4);
                }
                self->velocityY = FIX(-3);
                (self + 4)->step = 8;
                self->step_s++;
            }
            break;
        case 2:
            self->posX.val += self->velocityX;
            self->posY.val += self->velocityY;
            self->velocityY += FIX(0.15625);
            func_us_801B171C(other, -0x300, -0x180, 0x28);
            func_us_801B171C(part, -0x280, 0x180, 0x28);
            func_us_801B24CC();
            y = func_us_801B2178(part);
            if (part->priority) {
                g_api.PlaySfx(SFX_START_SLAM_B);
                part->unk20.i.hi += y;
                func_us_801B21F0();
                (self + 4)->step = 3;
                self->step_s++;
                func_us_801B1590(3);
            }
            break;
        }
        break;
    case 6:
        if (!self->ext.et_801B365C.unk88) {
            part = self->ext.et_801B365C.unk80;
        } else {
            part = self->ext.et_801B365C.unk84;
        }
        other = part->unk18;
        func_us_801B21F0();
        if ((self + 7)->ext.et_801B6CA4.unk9A) {
            func_us_801B1590(0xA);
            break;
        }
        switch (self->step_s) {
        case 0:
            part = self->ext.et_801B365C.unk80;
            other = part->unk18;
            self->ext.et_801B365C.unk88 = other->unk14 < part->unk14;
            (self + 7)->step = 3;
            self->ext.et_801B365C.unk89 = 2;
            (self + 3)->step = 6;
            self->step_s++;
            break;
        case 1:
            if (func_us_801B1C60(part) && (self + 7)->step == 1) {
                (self + 7)->step = 4;
                part->step = 0;
                other->step = 0;
                self->step_s++;
            }
            break;
        case 2:
            if (func_us_801B1CE0(part) && (self + 7)->step == 1) {
                (self + 7)->step = 4;
                part->step = 0;
                other->step = 0;
                self->step_s++;
            }
            break;
        case 3:
            (self + 7)->step = 2;
            (self + 3)->step = 1;
            self->ext.et_801B365C.unk89 = 0;
            func_us_801B1590(0xA);
            break;
        }
        break;
    case 18:
        if (!self->ext.et_801B365C.unk88) {
            part = self->ext.et_801B365C.unk80;
        } else {
            part = self->ext.et_801B365C.unk84;
        }
        other = part->unk18;
        entity = self + 7;
        switch (self->step_s) {
        case 0:
            part = self->ext.et_801B365C.unk80;
            other = part->unk18;
            flag = other->unk14 >= part->unk14;
            self->ext.et_801B365C.unk88 = flag;
            func_us_801B21F0();
            entity->step = 0xB;
            self->ext.et_801B365C.unk89 = 2;
            (self + 3)->step = 0xA;
            self->step_s++;
            break;
        case 1:
            func_us_801B21F0();
            if (entity->ext.et_801B6CA4.unk9A) {
                func_us_801B1590(0xA);
                break;
            }
            if (func_us_801B1DDC(part) && entity->step == 1) {
                entity->step = 0xC;
                (self + 4)->step = 6;
                part->step = 0;
                other->step = 0;
                self->step_s++;
            }
            break;
        case 2:
            func_us_801B21F0();
            if (entity->ext.et_801B6CA4.unk9A) {
                func_us_801B1590(0xA);
                break;
            }
            if (func_us_801B1E5C(part)) {
                self->ext.et_801B365C.unk89 = 3;
                part->step = 0;
                other->step = 0;
                self->velocityX = FIX(-1);
                if (self->facingLeft) {
                    self->velocityX = FIX(1);
                }
                x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
                if (self->facingLeft) {
                    x = 0x200 - x;
                }
                if (x < 0x100) {
                    self->velocityX /= 2;
                }
                if (x < 0xC0) {
                    self->velocityX = 0;
                }
                self->velocityY = FIX(-6);
                self->step_s++;
            }
            break;
        case 3:
            self->posX.val += self->velocityX;
            self->posY.val += self->velocityY;
            self->velocityY += FIX(0.15625);
            func_us_801B24CC();
            func_us_801B163C(&self->ext.et_801B365C.unk90, -0x100, 0x30);
            func_us_801B171C(part, -0x80, 0x100, 0x10);
            func_us_801B171C(other, -0x280, 0x280, 0x10);
            if (self->velocityY > FIX(-1)) {
                (self + 4)->step = 6;
                self->ext.et_801B365C.unk88 ^= 1;
                self->step_s++;
            }
            if ((self + 3)->rotate < 0x80) {
                (self + 3)->rotate += 8;
            }
            break;
        case 4:
            self->posX.val += self->velocityX;
            self->posY.val += self->velocityY;
            self->velocityY += FIX(0.15625);
            func_us_801B163C(&self->ext.et_801B365C.unk90, 0x100, 0x20);
            func_us_801B171C(part, -0x180, -0x100, 0x18);
            func_us_801B171C(other, -0x340, 0x2C0, 0x18);
            entity->step = 0xD;
            func_us_801B24CC();
            y = func_us_801B2178(part);
            if (part->priority) {
                g_api.ShakeCamera(1);
                g_api.PlaySfx(SFX_START_SLAM_B);
                entity->step = 0xE;
                part->unk20.i.hi += y;
                self->ext.et_801B365C.unk89 = 0;
                (self + 4)->step = 3;
                self->step_s++;
            }
            if ((self + 3)->rotate > -0x200) {
                (self + 3)->rotate -= 0x40;
            }
            break;
        case 5:
            if (func_us_801B1EDC(part)) {
                part->step = 0;
                other->step = 0;
                self->step_s++;
            }
            func_us_801B21F0();
            if ((self + 3)->rotate > 0) {
                (self + 3)->rotate -= 0x100;
            } else {
                (self + 3)->rotate = 0;
            }
            break;
        case 6:
            entity->step = 2;
            self->ext.et_801B365C.unk89 = 0;
            (self + 3)->step = 1;
            func_us_801B1590(0xA);
            break;
        }
        break;
    case 8:
        func_us_801B21F0();
        switch (self->step_s) {
        case 0:
            (self + 7)->step = 6;
            i = (self + 3)->hitPoints /
                (g_api.enemyDefs[ENEMY_OLROX_UNK_38].hitPoints / 4 + 1);
            (self + 3)->step = 2;
            self->ext.et_801B365C.unkA8 = 0;
            self->ext.et_801B365C.unkA9 = 0;
            self->step_s++;
            (self + 3)->ext.et_801B551C.unkA8 = self->ext.et_801B365C.unkA8;
            self->ext.et_801B365C.unkAA = 3 - i;
            break;
        case 1:
            func_us_801B163C(
                &self->ext.et_801B365C.unk90,
                D_us_801811CC[self->ext.et_801B365C.unkA8][0], 0x10);
            if (self->ext.et_801B365C.unkA9) {
                self->step_s++;
            }
            break;
        case 2:
            func_us_801B163C(
                &self->ext.et_801B365C.unk90,
                D_us_801811CC[self->ext.et_801B365C.unkA8][1], 0x10);
            self->ext.et_801B365C.unk89 = 0;
            if (!self->ext.et_801B365C.unkA9) {
                self->ext.et_801B365C.unkA8++;
                x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
                if (self->facingLeft) {
                    x = 0x200 - x;
                }
                if ((self->ext.et_801B365C.unkA8 & 1) && x < 0xF8) {
                    self->ext.et_801B365C.unkA8 = 8;
                }
                if (self->ext.et_801B365C.unkA8 > self->ext.et_801B365C.unkAA) {
                    self->step_s++;
                } else {
                    (self + 3)->step = 2;
                    (self + 3)->ext.et_801B551C.unkA9 = 0;
                    (self + 3)->ext.et_801B551C.unkA8 =
                        self->ext.et_801B365C.unkA8;
                    self->step_s--;
                }
            }
            break;
        case 3:
            (self + 3)->step = 1;
            (self + 7)->step = 2;
            func_us_801B1590(0xA);
            break;
        }
        break;
    case 9:
        func_us_801B21F0();
        switch (self->step_s) {
        case 0:
            self->ext.et_801B365C.unkAC = 0;
            i = (self + 3)->hitPoints /
                (g_api.enemyDefs[ENEMY_OLROX_UNK_38].hitPoints / 4 + 1);
            (self + 7)->step = 6;
            (self + 3)->step = 4;
            (self + 3)->step_s = 0;
            (self + 3)->ext.et_801B365C.unkAC = 0;
            self->ext.et_801B365C.unkAD = 3 - i;
            self->step_s++;
            (self + 3)->ext.et_801B551C.unkAD = self->ext.et_801B365C.unkAD;
            break;
        case 1:
            if (self->ext.et_801B365C.unkAC) {
                self->step_s++;
            }
            break;
        case 2:
            if (!self->ext.et_801B365C.unkAC) {
                self->step_s++;
            }
            break;
        case 3:
            (self + 3)->step = 1;
            (self + 7)->step = 2;
            func_us_801B1590(0xA);
            break;
        }
        break;
    case 12:
        if (!self->ext.et_801B365C.unk88) {
            part = self->ext.et_801B365C.unk80;
        } else {
            part = self->ext.et_801B365C.unk84;
        }
        other = part->unk18;
        func_us_801B21F0();
        switch (self->step_s) {
        case 0:
            (self + 7)->step = 7;
            self->step_s++;
            break;
        case 1:
            func_us_801B1F5C(part);
            func_us_801B21F0();
            y = func_us_801B2178(other);
            if (other->priority) {
                g_api.PlaySfx(SFX_STOMP_HARD_B);
                other->unk20.i.hi += y;
                part->step = 0;
                other->step = 0;
                (self + 3)->step = 5;
                self->ext.et_801B365C.unk99 = 1;
                self->step_s++;
            }
            break;
        case 2:
            func_us_801B163C(&self->ext.et_801B365C.unk90, -0x100, 0x10);
            if (!self->ext.et_801B365C.unk99) {
                self->step_s++;
            }
            break;
        case 3:
            (self + 3)->step = 1;
            (self + 7)->step = 2;
            func_us_801B1590(0xA);
            break;
        }
        break;
    case 13:
        if (!self->ext.et_801B365C.unk88) {
            part = self->ext.et_801B365C.unk80;
        } else {
            part = self->ext.et_801B365C.unk84;
        }
        other = part->unk18;
        func_us_801B21F0();
        switch (self->step_s) {
        case 0:
            (self + 7)->step = 8;
            (self + 4)->step = 4;
            self->step_s++;
            break;
        case 1:
            i = func_us_801B163C(&self->ext.et_801B365C.unk90, -0x100, 0x30);
            i += func_us_801B171C(part, -0x40, 0x40, 0x20);
            i += func_us_801B171C(other, -0x100, 0x100, 0x20);
            if (i == 3) {
                if (self->facingLeft) {
                    part->unk1C.i.hi -= 0x30;
                } else {
                    part->unk1C.i.hi += 0x30;
                }
                func_us_801B21F0();
                self->facingLeft ^= 1;
                self->step_s++;
            }
            break;
        case 2:
            (self + 7)->step = 2;
            (self + 4)->step = 3;
            func_us_801B1590(3);
            break;
        }
        break;
    case 14:
        if (!self->step_s) {
            x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
            if (self->facingLeft) {
                x = 0x200 - x;
            }
            if (x > 0x180) {
                func_us_801B1590(0xA);
                break;
            }
            (self + 7)->step = 0xF;
            (self + 4)->step = 9;
            (self + 3)->step = 7;
            self->ext.et_801B365C.unk8A = 0;
            self->step_s++;
        }
        if (!self->ext.et_801B365C.unk88) {
            part = self->ext.et_801B365C.unk80;
        } else {
            part = self->ext.et_801B365C.unk84;
        }
        func_us_801B19FC(part);
        part = part->unk18;
        func_us_801B1950(part);
        func_us_801B21F0();
        y = func_us_801B2178(part);
        other = part->unk18;
        if (part->priority && part->unk14 < other->unk14) {
            g_api.PlaySfx(SFX_STOMP_HARD_B);
            self->ext.et_801B365C.unk8A++;
            part->step = 0;
            part->unk20.i.hi += y;
            other->step = 0;
            x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
            if (self->facingLeft) {
                x = 0x200 - x;
            }
            if (x <= 0x180 && self->ext.et_801B365C.unk8A < 2) {
                self->ext.et_801B365C.unk88 ^= 1;
            } else {
                self->ext.et_801B365C.unk8A = 0;
                func_us_801B1590(0xA);
                (self + 4)->step = 3;
            }
        }
        break;
    case 16:
        func_us_801B21F0();
        if (!self->ext.et_801B365C.unk88) {
            part = self->ext.et_801B365C.unk80;
        } else {
            part = self->ext.et_801B365C.unk84;
        }
        switch (self->step_s) {
        case 0:
            entity = self + 1;
            for (i = 0; i < 9; i++, entity++) {
                entity->flags |= FLAG_DEAD;
            }
            g_api.PlaySfx(SET_UNK_92);
            g_api.PlaySfx(SFX_OLROX_MONSTER_PAIN);
            (self + 3)->step = 5;
            (self + 3)->step_s = 0;
            (self + 4)->step_s = 0;
            (self + 4)->step = 9;
            currentMusicId = MU_DANCE_OF_PALES;
            g_api.TimeAttackController(
                TIMEATTACK_EVENT_OLROX_DEFEAT, TIMEATTACK_SET_RECORD);
            self->ext.et_801B365C.unk9B = 0;
            self->ext.et_801B365C.unk94 = 0x60;
            g_api.PlaySfx(SFX_B07_STOMP);
            self->step_s++;
            break;
        case 1:
            func_us_801B1F5C(part);
            func_us_801B21F0();
            other = part->unk18;
            y = func_us_801B2178(other);
            if (other->priority) {
                other->unk20.i.hi += y;
                part->step = 0;
                other->step = 0;
                self->step_s++;
            }
            // fallthrough
        case 2:
            if (!(self->ext.et_801B365C.unk94 & 1)) {
                if (!(self->ext.et_801B365C.unk94 & 7)) {
                    g_api.PlaySfx(SFX_EXPLODE_B);
                }
                entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
                if (entity) {
                    prim = self->ext.et_801B365C.prim;
                    count = Random() & 0xF;
                    for (i = 0; i < count; i++) {
                        prim = prim->next;
                    }
                    y = prim->y0;
                    posX = prim->x0;
                    if (Random() & 1) {
                        CreateEntityFromCurrentEntity(
                            E_ID(LASER_EXPLOSION), entity);
                        entity->params = 1;
                    } else {
                        CreateEntityFromCurrentEntity(
                            E_ID(INTENSE_EXPLOSION), entity);
                    }
                    entity->posX.i.hi = posX;
                    entity->posY.i.hi = y;
                    entity->params |= (D_us_801CE56C + 0x10) << 8;
                }
                func_801CDC80(&self->ext.et_801B365C.unk90,
                              self->ext.et_801B365C.unk90 + 0x18, 0x18);
            } else {
                func_801CDC80(&self->ext.et_801B365C.unk90,
                              self->ext.et_801B365C.unk90 - 0x18, 0x18);
            }
            if (!--self->ext.et_801B365C.unk94) {
                self->step_s++;
            }
            break;
        case 3:
            (self + 3)->step = 8;
            (self + 4)->step = 5;
            (self + 7)->step = 0xA;
            (self + 3)->step_s = 0;
            (self + 4)->step_s = 0;
            (self + 7)->step_s = 0;
            (self + 9)->step_s = 0;
            (self + 9)->step = 3;
            (self + 8)->step_s = 0;
            (self + 8)->step = 3;
            entity = self + 10;
            DestroyEntity(entity);
            CreateEntityFromEntity(E_ID(UNK_3C), self, entity);
            prim = self->ext.et_801B365C.unk9C;
            entity->facingLeft = self->facingLeft;
            func_us_801B13A8(prim);
            g_api.func_800EB758(
                self->posX.i.hi, self->posY.i.hi, self, self->drawFlags,
                (POLY_GT4*)prim, self->facingLeft);
            prim->tpage = 0x14;
            prim->clut = 0x20B;
            prim->priority = self->zPriority;
            prim->drawMode = DRAW_UNK02;
            self->step_s++;
            break;
        case 4:
            prim = self->ext.et_801B365C.unk9C;
            self->palette = PAL_BREAKABLE;
            self->unk5A = 0x54;
            prim->drawMode = DRAW_HIDE;
            self->ext.et_801B365C.unk9B = 1;
            g_api.PlaySfx(SFX_OLROX_TRANSFORM);
            self->step_s++;
            break;
        case 5:
            self->palette = PAL_BREAKABLE;
            self->unk5A = 0x54;
            if (!(g_Timer & 0x1F)) {
                g_api.PlaySfx(SFX_OLROX_TRANSFORM);
            }
            if (self->ext.et_801B365C.unk9B == 2) {
                x = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
                if (self->facingLeft) {
                    x = 0x200 - x;
                }
                if (x > 0x80) {
                    (self + 4)->step = 3;
                    self->ext.et_801B365C.unk8A = 0;
                    self->step_s++;
                } else {
                    self->step_s = 7;
                }
            }
            break;
        case 6:
            func_801CDC80(&(self + 3)->rotate, -0x100, 6);
            (self + 3)->animCurFrame = 1;
            func_us_801B163C(&self->ext.et_801B365C.unk90, 0x180, 8);
            func_us_801B20F4(part);
            part = part->unk18;
            func_us_801B2044(part);
            func_us_801B21F0();
            y = func_us_801B2178(part);
            other = part->unk18;
            if (part->priority && part->unk14 > other->unk14) {
                g_api.PlaySfx(SFX_STOMP_HARD_B);
                self->ext.et_801B365C.unk8A++;
                part->step = 0;
                part->unk20.i.hi += y;
                other->step = 0;
                if (self->ext.et_801B365C.unk8A >= 2) {
                    (self + 4)->step_s = 0;
                    (self + 4)->step = 5;
                    self->step_s++;
                } else {
                    self->ext.et_801B365C.unk88 ^= 1;
                }
            }
            break;
        case 7:
            prim = self->ext.et_801B365C.unk9C;
            self->ext.et_801B365C.unk9B = 3;
            (self + 10)->posX.i.hi = self->posX.i.hi;
            (self + 10)->posY.i.hi = self->posY.i.hi;
            func_us_801B13A8(prim);
            g_api.func_800EB758(
                self->posX.i.hi, self->posY.i.hi, self, self->drawFlags,
                (POLY_GT4*)prim, self->facingLeft);
            prim->tpage = 0x15;
            prim->clut = PAL_BREAKABLE;
            prim->priority = self->zPriority;
            prim->drawMode = DRAW_UNK02;
            self->step_s++;
            break;
        case 8:
            entity = self;
            for (i = 0; i < 10; i++, entity++) {
                DestroyEntity(entity);
            }
            return;
        }
        break;
    }
    part = self->ext.et_801B365C.unk80;
    prim = func_us_801B2690(part, self->ext.et_801B365C.prim, 0);
    prim = func_us_801B2690(part->unk18, prim, 1);
    func_us_801B30AC(prim);
    if (D_us_801CE5B0) {
        prim = self->ext.et_801B365C.prim;
        while (prim) {
            prim->drawMode &= ~DRAW_UNK02;
            prim = prim->next;
        }
    }
    if (self->palette & PAL_FLAG(0)) {
        prim = self->ext.et_801B365C.prim;
        while (prim) {
            prim->clut = self->palette & 0xFFF;
            prim = prim->next;
        }
    }
    if (self->ext.et_801B365C.unk9B) {
        prim = self->ext.et_801B365C.prim;
        while (prim) {
            prim->tpage = 0x15;
            prim->clut = PAL_BREAKABLE;
            prim = prim->next;
        }
    }
}
#endif

void func_us_801B5470(Entity* self) {
    OlroxPrim* part;

    self->facingLeft = (self - 1)->facingLeft;
    if (self->flags & FLAG_DEAD) {
        self->hitboxState = 0;
    }
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180708);
        self->hitboxWidth = 12;
        self->hitboxHeight = 4;
        self->hitboxOffX = -12;
        self->animCurFrame = 0;
        break;
    case 1:
        part = self->ext.et_801B5470.unk8C;
        self->posX.val = part->unk1C.val;
        self->posY.val = part->unk20.val;
        break;
    }
}

#if TARGET == TARGET_PSP
INCLUDE_ASM("boss/bo0/nonmatchings/e_true_form", func_us_801B551C);
#else
void func_us_801B551C(Entity* self) {
    Entity* entity;
    Primitive* prim;
    s16* data;
    s16 angle;
    s16 x;
    s16 y;
    s32 result;
    s16 primIndex;

    self->facingLeft = (self - 3)->facingLeft;
    self->palette = (self - 3)->palette;
    if (self->flags & FLAG_DEAD) {
        self->hitboxState = 0;
    }
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180714);
        self->hitboxWidth = 10;
        self->hitboxHeight = 10;
        self->animCurFrame = 1;
        self->drawFlags |= ENTITY_ROTATE;
        self->zPriority = D_us_801CE56C - 2;
        self->rotate = ROT(-22.5);
        break;
    case 1:
        AnimateEntity(D_us_8018120C, self);
        func_801CDC80(&self->rotate, ROT(-11.25), 8);
        self->step_s = 0;
        break;
    case 7:
        AnimateEntity(D_us_80181220, self);
        func_801CDC80(&self->rotate, ROT(16.875), 8);
        if (!self->poseTimer && !(self->pose % 4)) {
            g_api.PlaySfx(SFX_OLROX_MONSTER_PAIN);
        }
        self->step_s = 0;
        break;
    case 6:
        self->animCurFrame = 1;
        func_801CDC80(&self->rotate, ROT(-22.5), 0x20);
        break;
    case 5:
        if (func_801CDC80(&self->rotate, ROT(33.75), 0x10)) {
            if (!AnimateEntity(D_us_80181234, self)) {
                (self - 3)->ext.et_801B365C.unk99 = 0;
                self->step = 1;
            }
            if (self->pose == 2 && !self->poseTimer) {
                g_api.PlaySfx(SFX_OLROX_MONSTER_PAIN);
            }
            if (self->pose >= 3) {
                if (self->poseTimer & 2) {
                    self->posX.i.hi++;
                } else {
                    self->posX.i.hi--;
                }
            }
        } else {
            self->pose = 0;
            self->poseTimer = 0;
        }
        break;
    case 2:
        self->animCurFrame = 2;
        if (func_801CDC80(
                &self->rotate, D_us_801811CC[self->ext.et_801B551C.unkA8][2],
                0x10)) {
            self->ext.et_801B551C.unkA9 = 1;
            self->step = 3;
            self->step_s = 0;
        }
        break;
    case 3:
        switch (self->step_s) {
        case 0:
            entity = AllocEntity(&g_Entities[64], &g_Entities[256]);
            if (!entity) {
                entity = self - 3;
                (self - 3)->ext.et_801B365C.unkA9 = 1;
                self->ext.et_801B551C.unkA9 = 0;
                self->step_s++;
            }
            CreateEntityFromEntity(E_ID(LASER_ATTACK), self, entity);
            entity->ext.olroxLaser.next = self;
            entity->params = self->ext.et_801B551C.unkA8 % 2;
            entity->facingLeft = self->facingLeft;
            (self - 3)->ext.et_801B365C.unkA9 = 1;
            self->animCurFrame = 3;
            self->step_s++;
            break;
        case 1:
            if (!self->ext.et_801B551C.unkA9) {
                (self - 3)->ext.et_801B365C.unkA9 = 0;
            }
            break;
        }
        break;
    case 4:
        switch (self->step_s) {
        case 0:
            self->animCurFrame = 4;
            x = self->posX.i.hi - PLAYER.posX.i.hi;
            y = self->posY.i.hi - PLAYER.posY.i.hi;
            if (self->facingLeft) {
                x = -x;
            }
            angle = -ratan2(-y, x);
            angle += ROT(22.5);
            if (angle > ROT(78.75)) {
                angle = ROT(78.75);
            }
            if (angle < ROT(-33.75)) {
                angle = ROT(33.75);
            }
            self->ext.et_801B551C.unk80 = angle;
            self->step_s++;
        case 1:
            result = 0;
            angle = self->ext.et_801B551C.unk80;
            result += func_801CDC80(&self->rotate, angle, 0x20);
            angle = -(angle + ROT(33.75)) / 2;
            result += func_us_801B163C(
                &(self - 3)->ext.et_801B365C.unk90, angle, 0x20);
            if (result == 2) {
                (self - 3)->ext.et_801B365C.unkAC = 1;
                self->step_s = 0;
                self->step = 9;
            }
            break;
        }
        break;
    case 9:
        switch (self->step_s) {
        case 0:
            self->animCurFrame = 4;
            data = D_us_801811EC[self->ext.et_801B551C.unkAD];
            self->ext.et_801B551C.unk94 = data[0];
            self->ext.et_801B551C.unk88 = data[3];
            self->ext.et_801B551C.unk84 = 0;
            self->step_s++;
        case 1:
            data = D_us_801811EC[self->ext.et_801B551C.unkAD];
            if (!--self->ext.et_801B551C.unk88) {
                self->ext.et_801B551C.unk88 = data[3];
                entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
                if (entity) {
                    CreateEntityFromEntity(E_ID(FIREBALL_ATTACK), self, entity);
                    entity->ext.olroxLaser.next = self;
                    entity->ext.olroxLaser.scaleIndex =
                        self->ext.et_801B551C.unkAD;
                    entity->facingLeft = self->facingLeft;
                }
            }
            if (self->ext.et_801B551C.unk84) {
                self->rotate += data[2];
            } else {
                self->rotate -= data[2];
            }
            if (self->rotate < self->ext.et_801B551C.unk80 - data[1]) {
                self->ext.et_801B551C.unk84 = 1;
            }
            if (self->rotate > self->ext.et_801B551C.unk80 + data[1]) {
                self->ext.et_801B551C.unk84 = 0;
            }
            if (self->rotate < ROT(-33.75)) {
                self->ext.et_801B551C.unk84 = 1;
            }
            if (self->rotate > ROT(78.75)) {
                self->ext.et_801B551C.unk84 = 0;
            }
            angle = -(self->rotate + ROT(33.75)) / 2;
            (self - 3)->ext.et_801B365C.unk90 = angle;
            if (!--self->ext.et_801B551C.unk94) {
                self->step_s = 0;
                self->step = 1;
                (self - 3)->ext.et_801B365C.unkAC = 0;
            }
            break;
        }
        break;
    case 10:
        self->animCurFrame = 1;
        break;
    case 8:
        switch (self->step_s) {
        case 0:
            primIndex = g_api.AllocPrimitives(PRIM_GT4, 1);
            if (primIndex == -1) {
                self->step_s++;
                break;
            }
            self->flags |= FLAG_HAS_PRIMS;
            self->primIndex = primIndex;
            prim = &g_PrimBuf[primIndex];
            self->ext.et_801B551C.prim = prim;
            func_us_801B13A8(prim);
            x = self->posX.i.hi;
            y = self->posY.i.hi;
            g_api.func_800EB758(
                x, y, self, self->drawFlags, (POLY_GT4*)prim, self->facingLeft);
            prim->tpage = 0x14;
            prim->clut += 0x20B;
            prim->priority = self->zPriority;
            prim->drawMode = DRAW_UNK02;
            self->step_s++;
            break;
        case 1:
            self->palette = PAL_BREAKABLE;
            self->unk5A = 0x54;
            if ((self - 3)->ext.et_801B365C.unk9B) {
                prim = self->ext.et_801B551C.prim;
                prim->drawMode = DRAW_HIDE;
                self->step_s++;
            }
            break;
        case 2:
            self->palette = PAL_FLAG(PAL_BREAKABLE);
            self->unk5A = 0x54;
            if ((self - 3)->ext.et_801B365C.unk9B == 3) {
                prim = self->ext.et_801B551C.prim;
                self->animCurFrame = 3;
                func_us_801B13A8(prim);
                x = self->posX.i.hi;
                y = self->posY.i.hi;
                g_api.func_800EB758(x, y, self, self->drawFlags,
                                    (POLY_GT4*)prim, self->facingLeft);
                prim->tpage = 0x15;
                prim->clut = PAL_BREAKABLE;
                prim->priority = self->zPriority;
                prim->drawMode = DRAW_UNK02;
                self->step_s++;
            }
            break;
        }
        break;
    }
    self->hitboxOffX = -(rcos(self->rotate) * 12 >> 12);
    self->hitboxOffY = -(rsin(self->rotate) * 12 >> 12);
    if (!D_us_801CE5B0 && self->step < 8 && !(Random() & 0x3F)) {
        entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
        if (entity) {
            CreateEntityFromEntity(E_ID(OLROX_DROOL), self, entity);
            entity->ext.olroxDrool.entity = self;
            entity->params = (Random() & 7) + 0x10;
        }
    }
}
#endif

u8 func_us_801B5D6C(s16* values, s16* targets, s16 speed) {
    s32 i;
    u8 ret = true;

    for (i = 0; i < 8;) {
        if (abs(*values - *targets) < speed) {
            *values = *targets;
        } else {
            ret = false;
            if (*values > *targets) {
                *values -= speed;
            }
            if (*values < *targets) {
                *values += speed;
            }
        }
        values++;
        i++;
        values++;
        targets++;
    }
    return ret;
}

u8 func_us_801B5E08(s16* values, s16* targets, s16 speed) {
    s32 i;
    u8 ret = true;

    for (i = 0; i < 8;) {
        if (!func_us_801B163C(values, *targets, speed)) {
            ret = false;
        }
        values++;
        i++;
        values++;
        targets++;
    }
    return ret;
}

void func_us_801B5E8C(void) {
    Primitive* prim;
    s16 angle;
    s16* angles;
    s16 lower;
    s16 upper;
    s16 length;
    s32 i;
    s16 baseX;
    s16 oldX0;
    s16 x0;
    s16 oldX1;
    s16 x1;
    s16 baseY;
    s16 oldY0;
    s16 y0;
    s16 oldY1;
    s16 y1;
    s16 delta;

    baseX = g_CurrentEntity->posX.i.hi;
    baseY = g_CurrentEntity->posY.i.hi;
    angles = &g_CurrentEntity->ext.et_801B619C.unk88;
    prim = g_CurrentEntity->ext.et_801B619C.prim;
    angle = ROT(-33.75);
    for (i = 0; i < 9;) {
        oldX0 = x0;
        oldY0 = y0;
        oldX1 = x1;
        oldY1 = y1;
        angle = (angle + *angles) / 2 + ROT(90);
        upper = 8;
        lower = 8;
        delta = angle - *angles;
        upper += rcos(delta) * 6 >> 12;
        lower -= rcos(delta) * 6 >> 12;
        if (!i) {
            lower = 12;
            angle = ROT(53.4375);
        }
        upper =
            upper * (g_CurrentEntity->ext.et_801B619C.unk84 / 2 + 0x800) >> 12;
        lower =
            lower * (g_CurrentEntity->ext.et_801B619C.unk84 / 2 + 0x800) >> 12;
        x0 = x1 = baseX;
        y0 = y1 = baseY;
        if (g_CurrentEntity->facingLeft) {
            angle = ROT(180) - angle;
        }
        x0 += (upper * rcos(angle) >> 12);
        y0 -= (upper * rsin(angle) >> 12);
        x1 -= (lower * rcos(angle) >> 12);
        y1 += (lower * rsin(angle) >> 12);
        length = 11;
        length = length * g_CurrentEntity->ext.et_801B619C.unk84 >> 12;
        if (!g_CurrentEntity->facingLeft) {
            baseX += (length * rcos(*angles) >> 12);
        } else {
            baseX -= (length * rcos(*angles) >> 12);
        }
        baseY -= (length * rsin(*angles) >> 12);
        angle = *angles;
        angles++;
        if (i) {
            prim->tpage = 0x14;
            prim->clut = 0x20B;
            prim->x0 = oldX0;
            prim->x2 = oldX1;
            prim->y0 = oldY0;
            prim->y2 = oldY1;
            prim->x1 = x0;
            prim->x3 = x1;
            prim->y1 = y0;
            prim->y3 = y1;
            prim = prim->next;
        }
        i++;
        angles++;
    }
}

void EntityTrueFormTail(Entity* self) {
    Primitive* prim;
    s32 i;
    s16* angles;
    Entity* parent;
    s32 primIndex;
    u8 result;

    parent = self - 4;
    self->facingLeft = parent->facingLeft;
    self->palette = parent->palette;
    if (!D_us_801CE5B0) {
        self->posX.val = parent->posX.val;
        self->posY.val = parent->posY.val;
        if (!self->facingLeft) {
            self->posX.i.hi += 4;
        } else {
            self->posX.i.hi -= 4;
        }
    }
    if (self->flags & FLAG_DEAD) {
        self->hitboxState = 0;
    }
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180708);
        self->hitboxState = 0;
        self->animCurFrame = 0;
        self->flags |= FLAG_POS_CAMERA_LOCKED;
        primIndex = g_api.AllocPrimitives(PRIM_GT4, 8);
        if (primIndex == -1) {
            self->step = 0;
            break;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        prim = &g_PrimBuf[primIndex];
        self->ext.et_801B619C.prim = prim;
        for (i = 0; i < 8; i++) {
            prim->tpage = 0x14;
            prim->clut = 0x20B;
            prim->u0 = prim->u2 = i * 11 + 0x80;
            prim->u1 = prim->u3 = prim->u0 + 11;
            prim->v0 = prim->v1 = 0x50;
            prim->v2 = prim->v3 = 0x60;
            prim->priority = 0xA1;
            prim->drawMode = DRAW_UNK02;
            prim = prim->next;
        }
        angles = &self->ext.et_801B619C.unk88;
        for (i = 0; i < 8;) {
            *angles = ROT(-33.75);
            angles++;
            i++;
            angles++;
        }
        self->ext.et_801B619C.unk84 = 0;
        // fallthrough
    case 1:
        if (!D_us_801CE5B0) {
            self->step++;
        }
        break;
    case 2:
        if (self->ext.et_801B619C.unk84 < 0x1000) {
            self->ext.et_801B619C.unk84 += 0x200;
        } else {
            self->ext.et_801B619C.unk84 = 0x1000;
            self->step++;
        }
        break;
    case 3:
        result = func_us_801B5E08(
            &self->ext.et_801B619C.unk88,
            D_us_801812D0[LOBU(self->ext.et_801B619C.unk80)], 0x20);
        if (result) {
            LOBU(self->ext.et_801B619C.unk80) ^= 1;
        }
        break;
    case 4:
        func_us_801B5E08(&self->ext.et_801B619C.unk88, D_us_80181288, 0x20);
        break;
    case 6:
        func_us_801B5E08(&self->ext.et_801B619C.unk88, D_us_80181298, 0x60);
        break;
    case 7:
        func_us_801B5E08(&self->ext.et_801B619C.unk88, D_us_801812A8, 0x80);
        break;
    case 8:
        func_us_801B5E08(&self->ext.et_801B619C.unk88, D_us_801812B8, 0x60);
        break;
    case 9:
        result = func_us_801B5D6C(
            &self->ext.et_801B619C.unk88,
            D_us_801812D0[LOBU(self->ext.et_801B619C.unk80)], 0x40);
        if (result) {
            LOBU(self->ext.et_801B619C.unk80) ^= 1;
        }
        break;
    }
    func_us_801B5E8C();
    if (self->palette & PAL_FLAG(0)) {
        prim = self->ext.et_801B619C.prim;
        while (prim) {
            prim->clut = self->palette & 0xFFF;
            prim = prim->next;
        }
    }
    parent = self - 4;
    if (parent->ext.et_801B365C.unk9B) {
        prim = self->ext.et_801B619C.prim;
        while (prim) {
            prim->tpage = 0x15;
            prim->clut = PAL_BREAKABLE;
            prim = prim->next;
        }
    }
}

s32 func_us_801B6520(Point16 arg0, Point16 arg1, Point16 arg2, Point16 arg3) {
    s32 pad[2];
    s32 result;
    s16* value;

    result = 0;
    value = &g_CurrentEntity->ext.et_801B6CA4.unk88;
    result += func_us_801B163C(value, arg2.x, arg2.y);
    value += 2;
    result += func_us_801B163C(value, arg3.x, arg3.y);
    value = &g_CurrentEntity->ext.et_801B6CA4.unk80;
    result += func_us_801B163C(value, arg0.x, arg0.y);
    value += 2;
    result += func_us_801B163C(value, arg1.x, arg1.y);
    if (result == 4) {
        return true;
    }
    return false;
}

Primitive* func_us_801B65C0(
    Point16 pos, s16* angles, Primitive* prim, u8 side) {
    s16 baseX;
    s16 baseY;
    s16 angle;
    s16 length;
    s16 tipX0;
    s16 midX0;
    s16 rootX1;
    s16 tipX2;
    s16 midX2;
    s16 rootX3;
    s16 tipY0;
    s16 midY0;
    s16 rootY1;
    s16 tipY2;
    s16 midY2;
    s16 rootY3;
    u8* value;
    Entity* child;
    u16 clut;

    if (side) {
        clut = 0x20B;
        value = &g_CurrentEntity->ext.et_801B6CA4.unk93;
    } else {
        clut = 0x218;
        value = &g_CurrentEntity->ext.et_801B6CA4.unk92;
    }
    side *= 6;
    baseX = pos.x;
    baseY = pos.y;
    angle = *angles;
    if (g_CurrentEntity->facingLeft) {
        angle = ROT(180) - angle;
    }
    rootX1 = rootX3 = baseX;
    rootY1 = rootY3 = baseY;
    rootX1 += (-(rcos(angle) * 8) >> 12);
    rootX3 += (rcos(angle) * 8 >> 12);
    rootY1 += (rsin(angle) * 8 >> 12);
    rootY3 += (-(rsin(angle) * 8) >> 12);
    length = (*value + 0x100) * 32 / 0x100;
    if (!g_CurrentEntity->facingLeft) {
        baseX += (length * rcos(*angles - ROT(90)) >> 12);
    } else {
        baseX -= (length * rcos(*angles - ROT(90)) >> 12);
    }
    baseY += (-length * rsin(*angles - ROT(90)) >> 12);
    midX0 = midX2 = baseX;
    midY0 = midY2 = baseY;
    angle = *angles;
    angles += 2;
    if (g_CurrentEntity->facingLeft) {
        angle = ROT(180) - angle;
    }
    midX0 += (-(rcos(angle) * 6) >> 12);
    midY0 += (rsin(angle) * 6 >> 12);
    midX2 += (rcos(angle) * 6 >> 12);
    midY2 += (-(rsin(angle) * 6) >> 12);
    prim->tpage = 0x14;
    prim->clut = clut;
    prim->u0 = 0xC8;
    prim->u1 = 0xC8;
    prim->u2 = 0xD4;
    prim->u3 = 0xDA;
    prim->v0 = 0x1E;
    prim->v1 = 4;
    prim->v2 = 0x20;
    prim->v3 = 4;
    prim->x0 = midX0;
    prim->x1 = rootX1;
    prim->x2 = midX2;
    prim->x3 = rootX3;
    prim->y0 = midY0;
    prim->y1 = rootY1;
    prim->y2 = midY2;
    prim->y3 = rootY3;
    prim->priority = D_us_801CE56C - 3 + side;
    prim->drawMode = DRAW_UNK02;
    prim = prim->next;
    if (!g_CurrentEntity->facingLeft) {
        baseX += (rcos(*angles + ROT(90)) * 6 >> 12);
    } else {
        baseX -= (rcos(*angles + ROT(90)) * 6 >> 12);
    }
    baseY += (-(rsin(*angles + ROT(90)) * 6) >> 12);
    midX0 = midX2 = baseX;
    midY0 = midY2 = baseY;
    angle = *angles;
    if (g_CurrentEntity->facingLeft) {
        angle = ROT(180) - angle;
    }
    midX0 += (-(rcos(angle) * 6) >> 12);
    midY0 += (rsin(angle) * 6 >> 12);
    midX2 += (rcos(angle) * 6 >> 12);
    midY2 += (-(rsin(angle) * 6) >> 12);
    length = (*value + 0x100) * 24 / 0x100;
    if (!g_CurrentEntity->facingLeft) {
        baseX += (length * rcos(*angles - ROT(90)) >> 12);
    } else {
        baseX -= (length * rcos(*angles - ROT(90)) >> 12);
    }
    baseY += (-length * rsin(*angles - ROT(90)) >> 12);
    angle = *angles;
    if (g_CurrentEntity->facingLeft) {
        angle = ROT(180) - angle;
    }
    tipX0 = tipX2 = baseX;
    tipY0 = tipY2 = baseY;
    tipX0 += (-(rcos(angle) * 6) >> 12);
    tipY0 += (rsin(angle) * 6 >> 12);
    tipX2 += (rcos(angle) * 6 >> 12);
    tipY2 += (-(rsin(angle) * 6) >> 12);
    if (side) {
        child = g_CurrentEntity + 2;
        value = &g_CurrentEntity->ext.et_801B6CA4.unk91;
    } else {
        child = g_CurrentEntity + 1;
        value = &g_CurrentEntity->ext.et_801B6CA4.unk90;
    }
    child->posX.i.hi = baseX;
    child->posY.i.hi = baseY;
    child->animCurFrame = *value;
    angle = *angles;
    if (g_CurrentEntity->ext.et_801B6CA4.unk94) {
        child->rotate = -(angle + ROT(67.5));
    } else {
        child->rotate = 0;
    }
    prim->tpage = 0x14;
    prim->clut = clut;
    prim->u0 = 0x88;
    prim->u1 = 0x9C;
    prim->u2 = 0x8C;
    prim->u3 = 0xA2;
    prim->v0 = 0x74;
    prim->v1 = 0x6D;
    prim->v2 = 0x80;
    prim->v3 = 0x77;
    prim->x0 = tipX0;
    prim->x1 = midX0;
    prim->x2 = tipX2;
    prim->x3 = midX2;
    prim->y0 = tipY0;
    prim->y1 = midY0;
    prim->y2 = tipY2;
    prim->y3 = midY2;
    prim->priority = D_us_801CE56C - 3 + side;
    prim->drawMode = DRAW_UNK02;
    prim = prim->next;
    return prim;
}

void func_us_801B6CA4(Entity* self) {
    Primitive* prim;
    Entity* entity;
    s32 result;
    s32 primIndex;
    s16* angles;
    Point16 rightUpper;
    Point16 rightLower;
    Point16 leftUpper;
    Point16 leftLower;
    Point16 pos;

    entity = self - 7;
    self->facingLeft = entity->facingLeft;
    self->palette = entity->palette;
    if (!entity->ext.et_801B365C.unk9B) {
        self->ext.et_801B6CA4.unk9A = 0;
        entity = self + 1;
        if (entity->flags & FLAG_DEAD) {
            self->ext.et_801B6CA4.unk9A |= 2;
        }
        entity = self + 2;
        if (entity->flags & FLAG_DEAD) {
            self->ext.et_801B6CA4.unk9A |= 1;
        }
        if (self->ext.et_801B6CA4.unk9A && (self->step != 10)) {
            self->step = 9;
        }
    }
    if (self->flags & FLAG_DEAD) {
        self->hitboxState = 0;
    }
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180708);
        self->hitboxWidth = 0xC;
        self->hitboxHeight = 8;
        self->hitboxOffX = 0;
        self->hitboxOffY = 8;
        self->animCurFrame = 0;
        primIndex = g_api.AllocPrimitives(PRIM_GT4, 6);
        if (primIndex == -1) {
            self->step = 0;
            break;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        prim = &g_PrimBuf[primIndex];
        self->ext.et_801B6CA4.prim = prim;
        while (prim) {
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        self->ext.et_801B6CA4.unk88 = ROT(33.75);
        self->ext.et_801B6CA4.unk8C = ROT(-33.75);
        self->ext.et_801B6CA4.unk80 = ROT(22.5);
        self->ext.et_801B6CA4.unk84 = ROT(-11.25);
        self->ext.et_801B6CA4.unk91 = 0x1D;
        self->ext.et_801B6CA4.unk90 = 0x21;
        self->ext.et_801B6CA4.unk94 = 0;
    case 1:
        self->step_s = 0;
        entity = self + 2;
        entity->attack = g_api.enemyDefs[ENEMY_OLROX_2].attack;
        break;
    case 2:
        self->ext.et_801B6CA4.unk94 = 0;
        switch (self->step_s) {
        case 0:
            self->ext.et_801B6CA4.unk91 = 0x1D;
            self->ext.et_801B6CA4.unk90 = 0x21;
            rightUpper.x = ROT(-5.625);
            rightUpper.y = 0x10;
            rightLower.x = ROT(-45);
            rightLower.y = 0x10;
            leftUpper.x = ROT(22.5);
            leftUpper.y = 0x10;
            leftLower.x = ROT(-67.5);
            leftLower.y = 0x10;
            result =
                func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
            if (result) {
                self->step_s = 1;
            }
            break;
        case 1:
            rightUpper.x = ROT(11.25);
            rightUpper.y = 0x10;
            rightLower.x = ROT(-67.5);
            rightLower.y = 0x10;
            leftUpper.x = 0;
            leftUpper.y = 0x10;
            leftLower.x = ROT(-56.25);
            leftLower.y = 0x10;
            result =
                func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
            if (result) {
                self->step_s = 0;
            }
            break;
        }
        break;
    case 3:
        self->ext.et_801B6CA4.unk94 = 0;
        self->ext.et_801B6CA4.unk91 = 0x1F;
        self->ext.et_801B6CA4.unk90 = 0x20;
        rightUpper.x = ROT(22.5);
        rightUpper.y = 0x10;
        rightLower.x = ROT(-67.5);
        rightLower.y = 0x10;
        leftUpper.x = ROT(22.5);
        leftUpper.y = 0x10;
        leftLower.x = ROT(-56.25);
        leftLower.y = 0x10;
        result = func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        if (result) {
            self->step = 1;
        }
        break;
    case 4:
        self->ext.et_801B6CA4.unk94 = 0;
        self->ext.et_801B6CA4.unk91 = 0x1F;
        self->ext.et_801B6CA4.unk90 = 0x20;
        rightUpper.x = ROT(-50.625);
        rightUpper.y = 0x60;
        rightLower.x = ROT(-50.625);
        rightLower.y = 0x60;
        leftUpper.x = ROT(45);
        leftUpper.y = 0x60;
        leftLower.x = ROT(-67.5);
        leftLower.y = 0x60;
        result = func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        entity = self - 7;
        if (self->ext.et_801B6CA4.unk88 < ROT(11.25)) {
            entity->ext.et_801B365C.unk89 = 0;
        }
        if (self->ext.et_801B6CA4.unk88 < ROT(-11.25)) {
            entity->ext.et_801B365C.unk89 = 3;
        }
        entity = self + 2;
        entity->attack = g_api.enemyDefs[ENEMY_OLROX_UNK_39].attack;
        if (result) {
            if ((*(s8*)&self->ext.et_801B6CA4.unk93) < 0x60) {
                (*(s8*)&self->ext.et_801B6CA4.unk93) += 0x10;
            } else {
                entity = self + 2;
                entity->attack = g_api.enemyDefs[ENEMY_OLROX_2].attack;
                self->step = 5;
                PlaySfxPositional(SFX_MEDUSA_WEAPON_SWING);
            }
        }
        break;
    case 5:
        self->ext.et_801B6CA4.unk94 = 0;
        if ((*(s8*)&self->ext.et_801B6CA4.unk93) > 0) {
            (*(s8*)&self->ext.et_801B6CA4.unk93) -= 0xC;
        } else {
            self->ext.et_801B6CA4.unk93 = 0;
            self->step = 1;
        }
        break;
    case 11:
        self->ext.et_801B6CA4.unk94 = 1;
        self->ext.et_801B6CA4.unk91 = 0x1F;
        self->ext.et_801B6CA4.unk90 = 0x20;
        rightUpper.x = ROT(56.25);
        rightUpper.y = 0x18;
        rightLower.x = ROT(-45);
        rightLower.y = 0x18;
        leftUpper.x = ROT(-45);
        leftUpper.y = 0x20;
        leftLower.x = ROT(-90);
        leftLower.y = 0x20;
        result = func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        if (result) {
            self->step = 1;
        }
        break;
    case 12:
        self->ext.et_801B6CA4.unk94 = 1;
        self->ext.et_801B6CA4.unk91 = 0x1D;
        self->ext.et_801B6CA4.unk90 = 0x21;
        if ((*(s8*)&self->ext.et_801B6CA4.unk93) < 0x40) {
            (*(s8*)&self->ext.et_801B6CA4.unk93) += 8;
        }
        rightUpper.x = ROT(-112.5);
        rightUpper.y = 0x60;
        rightLower.x = ROT(-168.75);
        rightLower.y = 0x78;
        leftUpper.x = ROT(33.75);
        leftUpper.y = 0x40;
        leftLower.x = ROT(-45);
        leftLower.y = 0x40;
        result = func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        entity = self + 2;
        entity->attack = g_api.enemyDefs[ENEMY_OLROX_UNK_3A].attack;
        if (result) {
            self->step = 1;
        }
        break;
    case 13:
        self->ext.et_801B6CA4.unk94 = 1;
        (*(s8*)&self->ext.et_801B6CA4.unk93) -= 0xC;
        if ((*(s8*)&self->ext.et_801B6CA4.unk93) < 0) {
            self->ext.et_801B6CA4.unk93 = 0;
        }
        self->ext.et_801B6CA4.unk91 = 0x1F;
        self->ext.et_801B6CA4.unk90 = 0x21;
        rightUpper.x = ROT(22.5);
        rightUpper.y = 0x40;
        rightLower.x = ROT(-45);
        rightLower.y = 0x50;
        leftUpper.x = 0;
        leftUpper.y = 0x40;
        leftLower.x = ROT(-11.25);
        leftLower.y = 0x40;
        result = func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        if (result) {
            self->step = 1;
        }
        break;
    case 14:
        result = 0;
        self->ext.et_801B6CA4.unk94 = 1;
        self->ext.et_801B6CA4.unk91 = 0x1F;
        self->ext.et_801B6CA4.unk90 = 0x20;
        (*(s8*)&self->ext.et_801B6CA4.unk93) -= 0xC;
        if ((*(s8*)&self->ext.et_801B6CA4.unk93) < 0) {
            self->ext.et_801B6CA4.unk93 = 0;
        }
        rightUpper.x = ROT(-11.25);
        rightUpper.y = 0x20;
        rightLower.x = ROT(-45);
        rightLower.y = 0x20;
        leftUpper.x = ROT(22.5);
        leftUpper.y = 0x20;
        leftLower.x = ROT(-67.5);
        leftLower.y = 0x20;
        result = func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        if (result) {
            self->step = 1;
        }
        break;
    case 6:
        self->ext.et_801B6CA4.unk94 = 0;
        self->ext.et_801B6CA4.unk91 = 0x1F;
        self->ext.et_801B6CA4.unk90 = 0x20;
        rightUpper.x = ROT(11.25);
        rightUpper.y = 0x20;
        rightLower.x = ROT(-56.25);
        rightLower.y = 0x20;
        leftUpper.x = 0;
        leftUpper.y = 0x20;
        leftLower.x = ROT(-78.75);
        leftLower.y = 0x20;
        result = func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        if (result) {
            self->step = 1;
        }
        break;
    case 7:
        self->ext.et_801B6CA4.unk94 = 1;
        self->ext.et_801B6CA4.unk91 = 0x1D;
        self->ext.et_801B6CA4.unk90 = 0x20;
        rightUpper.x = ROT(22.5);
        rightUpper.y = 0x10;
        rightLower.x = ROT(-22.5);
        rightLower.y = 0x10;
        leftUpper.x = 0;
        leftUpper.y = 0x10;
        leftLower.x = ROT(-45);
        leftLower.y = 0x10;
        result = func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        if (result) {
            self->step = 1;
        }
        break;
    case 8:
        self->ext.et_801B6CA4.unk94 = 1;
        self->ext.et_801B6CA4.unk91 = 0x1F;
        self->ext.et_801B6CA4.unk90 = 0x21;
        rightUpper.x = ROT(33.75);
        rightUpper.y = 0x20;
        rightLower.x = ROT(-22.5);
        rightLower.y = 0x20;
        leftUpper.x = 0;
        leftUpper.y = 0x20;
        leftLower.x = ROT(-28.125);
        leftLower.y = 0x20;
        result = func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        if (result) {
            self->step = 1;
        }
        break;
    case 9:
        self->ext.et_801B6CA4.unk94 = 1;
        self->ext.et_801B6CA4.unk90 = 0x20;
        if (self->ext.et_801B6CA4.unk9A == 2) {
            leftUpper.x = 0;
            leftUpper.y = 0x18;
            leftLower.x = ROT(-22.5);
            leftLower.y = 0x18;
        } else {
            leftUpper.x = ROT(45);
            leftUpper.y = 0x10;
            leftLower.x = ROT(-22.5);
            leftLower.y = 0x10;
        }
        self->ext.et_801B6CA4.unk91 = 0x1D;
        if (self->ext.et_801B6CA4.unk9A == 1) {
            rightUpper.x = 0;
            rightUpper.y = 0x18;
            rightLower.x = ROT(-22.5);
            rightLower.y = 0x18;
        } else {
            rightUpper.x = ROT(45);
            rightUpper.y = 0x10;
            rightLower.x = ROT(-22.5);
            rightLower.y = 0x10;
        }
        func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        if (!self->ext.et_801B6CA4.unk9A) {
            self->step = 1;
        }
        break;
    case 15:
        self->ext.et_801B6CA4.unk94 = 1;
        self->ext.et_801B6CA4.unk91 = 0x1D;
        self->ext.et_801B6CA4.unk90 = 0x20;
        rightUpper.x = ROT(11.25);
        rightUpper.y = 0x20;
        rightLower.x = ROT(-22.5);
        rightLower.y = 0x20;
        leftUpper.x = 0;
        leftUpper.y = 0x20;
        leftLower.x = ROT(-45);
        leftLower.y = 0x20;
        result = func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
        if (result) {
            self->step = 1;
        }
        break;
    case 10:
        switch (self->step_s) {
        case 0:
            entity = self - 7;
            if (entity->ext.et_801B365C.unk9B == 2) {
                self->step_s++;
            }
            break;
        case 1:
            self->ext.et_801B6CA4.unk94 = 1;
            self->ext.et_801B6CA4.unk91 = 0x1D;
            self->ext.et_801B6CA4.unk90 = 0x21;
            rightUpper.x = ROT(-45);
            rightUpper.y = 0x10;
            rightLower.x = ROT(-67.5);
            rightLower.y = 0x10;
            leftUpper.x = ROT(-22.5);
            leftUpper.y = 0x10;
            leftLower.x = ROT(-90);
            leftLower.y = 0x10;
            result =
                func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
            if (result) {
                self->step_s++;
            }
            entity = self - 7;
            if (entity->ext.et_801B365C.unk9B == 3) {
                self->step_s = 3;
            }
            break;
        case 2:
            self->ext.et_801B6CA4.unk94 = 1;
            self->ext.et_801B6CA4.unk91 = 0x1D;
            self->ext.et_801B6CA4.unk90 = 0x21;
            rightUpper.x = 0;
            rightUpper.y = 6;
            rightLower.x = ROT(-22.5);
            rightLower.y = 6;
            leftUpper.x = ROT(22.5);
            leftUpper.y = 0xA;
            leftLower.x = ROT(-45);
            leftLower.y = 0xA;
            result =
                func_us_801B6520(leftUpper, leftLower, rightUpper, rightLower);
            entity = self - 7;
            if (entity->ext.et_801B365C.unk9B == 3) {
                self->step_s = 3;
            }
            break;
        case 3:
            break;
        }
        break;
    }
    prim = self->ext.et_801B6CA4.prim;
    angles = &self->ext.et_801B6CA4.unk88;
    pos.x = self->posX.i.hi;
    pos.y = self->posY.i.hi;
    prim = func_us_801B65C0(pos, angles, prim, 1);
    angles = &self->ext.et_801B6CA4.unk80;
    pos.x = self->posX.i.hi;
    pos.y = self->posY.i.hi;
    prim = func_us_801B65C0(pos, angles, prim, 0);
    if (self->palette & PAL_FLAG(0)) {
        prim = self->ext.et_801B6CA4.prim;
        while (prim) {
            prim->clut = self->palette & 0xFFF;
            prim = prim->next;
        }
    }
    entity = self - 7;
    if (entity->ext.et_801B365C.unk9B) {
        prim = self->ext.et_801B6CA4.prim;
        while (prim) {
            prim->tpage = 0x15;
            prim->clut = PAL_BREAKABLE;
            prim = prim->next;
        }
    }
}

#if TARGET == TARGET_PSP
INCLUDE_ASM("boss/bo0/nonmatchings/e_true_form", EntityTrueFormHands);
#else
void EntityTrueFormHands(Entity* self) {
    Primitive* prim;
    Entity* entity;
    s32 primIndex;

    if (self->params) {
        entity = self - 8;
    } else {
        entity = self - 9;
    }
    self->facingLeft = entity->facingLeft;
    if (entity->palette & PAL_FLAG(0)) {
        self->palette = entity->palette;
    } else {
        entity = self;
        if (!(entity->flags & 0xF)) {
            self->palette = 0x20B;
        }
    }
    if (self->flags & FLAG_DEAD) {
        self->hitboxState = 0;
    }
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180708);
        self->hitPoints = 0x80;
        self->hitboxWidth = 12;
        self->hitboxHeight = 6;
        self->parent = NULL;
        self->drawFlags |= ENTITY_ROTATE;
        if (self->params) {
            self->zPriority = D_us_801CE56C - 4;
            self->animCurFrame = 0x20;
        } else {
            self->zPriority = D_us_801CE56C + 2;
            self->animCurFrame = 0x1F;
        }
        break;
    case 1:
        if (self->flags & FLAG_DEAD) {
            self->hitboxState = 0;
            self->step = 2;
            self->step_s = 0;
        }
        break;
    case 2:
        switch (self->step_s) {
        case 0:
            MakeExplosions();
            self->animCurFrame = 0;
            self->drawFlags |= ENTITY_SCALEX | ENTITY_SCALEY;
            self->flags &= ~0xFF;
            self->scaleX = self->scaleY = 0;
            self->step_s++;
            self->ext.et_801B76E4.timer = 0x100;
            break;
        case 1:
            if (!--self->ext.et_801B76E4.timer) {
                self->step_s++;
            }
            break;
        case 2:
            self->scaleY = self->scaleX += 2;
            if (self->scaleX > 0x100) {
                self->flags &= ~FLAG_DEAD;
                self->hitPoints = 0x80;
                self->drawFlags = ENTITY_ROTATE;
                self->hitboxState = 3;
                self->palette = 0x20B;
                self->hitEffect = 0;
                self->step_s = 0;
                self->step = 1;
            }
            break;
        }
        break;
    case 3:
        self->drawFlags = ENTITY_ROTATE;
        switch (self->step_s) {
        case 0:
            self->hitboxState = 0;
            primIndex = g_api.AllocPrimitives(PRIM_GT4, 1);
            if (primIndex == -1) {
                self->step_s = 2;
                break;
            }
            self->flags |= FLAG_HAS_PRIMS;
            self->primIndex = primIndex;
            prim = &g_PrimBuf[primIndex];
            self->ext.et_801B76E4.prim = prim;
            func_us_801B13A8(prim);
            g_api.func_800EB758(
                self->posX.i.hi, self->posY.i.hi, self, self->drawFlags,
                (POLY_GT4*)prim, self->facingLeft);
            prim->tpage = 0x14;
            prim->clut += 0x20B;
            prim->priority = self->zPriority;
            prim->drawMode = DRAW_UNK02;
            self->step_s++;
            break;
        case 1:
            self->palette = PAL_BREAKABLE;
            self->unk5A = 0x54;
            if (self->params) {
                entity = self - 8;
            } else {
                entity = self - 9;
            }
            if (entity->ext.et_801B365C.unk9B) {
                prim = self->ext.et_801B76E4.prim;
                prim->drawMode = DRAW_HIDE;
                self->step_s++;
            }
            break;
        case 2:
            self->palette = PAL_FLAG(PAL_BREAKABLE);
            self->unk5A = 0x54;
            if (self->params) {
                entity = self - 8;
            } else {
                entity = self - 9;
            }
            if (entity->ext.et_801B365C.unk9B == 3) {
                prim = self->ext.et_801B76E4.prim;
                func_us_801B13A8(prim);
                g_api.func_800EB758(
                    self->posX.i.hi, self->posY.i.hi, self, self->drawFlags,
                    (POLY_GT4*)prim, self->facingLeft);
                prim->tpage = 0x15;
                prim->clut = PAL_BREAKABLE;
                prim->priority = self->zPriority;
                prim->drawMode = DRAW_UNK02;
                self->step_s++;
            }
            break;
        }
        break;
    }
    if (self->params) {
        self->zPriority = D_us_801CE56C - 4;
        entity = self - 8;
    } else {
        self->zPriority = D_us_801CE56C + 2;
        entity = self - 9;
    }
    if (entity->flags & FLAG_DEAD) {
        self->hitboxState = 0;
    }
    self->hitboxOffX = -(rcos(self->rotate - ROT(22.5)) * 10 >> 12);
    self->hitboxOffY = -(rsin(self->rotate - ROT(22.5)) * 10 >> 12);
}
#endif

void func_us_801B7BAC(Entity* self) {
    OlroxPrim* part;

    if (self->flags & FLAG_DEAD) {
        self->hitboxState = 0;
    }
    if (!self->step) {
        InitializeEntity(D_us_80180708);
        self->animCurFrame = 0;
        self->hitboxOffY = 4;
        self->hitboxWidth = 4;
        self->hitboxHeight = 0x10;
    }
    part = self->ext.et_801B5470.unk8C;
    self->posX.i.hi = part->unk28.i.hi;
    self->posY.i.hi = part->unk2C.i.hi;
}

Primitive* func_us_801B7C44(Primitive* prim, u8 count) {
    s32 i;
    Primitive* current = prim;

    while (current != NULL) {
        if (current->drawMode & DRAW_HIDE) {
            prim = current;
            for (i = 1; i < count; i++) {
                current = current->next;
                if (!current) {
                    return NULL;
                }
                if (!(current->drawMode & DRAW_HIDE)) {
                    break;
                }
            }
            if (i == count) {
                return prim;
            }
        }
        current = current->next;
    }
    return NULL;
}

void func_us_801B7CC8(Entity* self) {
    Primitive* prim;
    Primitive* src;
    Primitive* next;
    s32 i;
    Entity* entity;
    s32 count;
    s32 primIndex;

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180708);
        self->zPriority = D_us_801CE56C + 8;
        self->animCurFrame = 0;
        self->flags |= FLAG_POS_CAMERA_LOCKED;
        primIndex = g_api.func_800EDB58(PRIM_GT4, 0x108);
        if (primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        prim = &g_PrimBuf[primIndex];
        self->ext.et_801B7CC8.prim = prim;
        entity = self;
        entity -= 10;
        for (i = 0; i < 10; i++, entity++) {
            src = entity->ext.prim;
            while (src) {
                next = prim->next;
                *prim = *src;
                prim->next = next;
                prim->clut = 0x20B;
                prim->priority += 8;
                PRED(prim) = 0x80;
                src = src->next;
                prim = prim->next;
            }
        }
        self->ext.et_801B7CC8.unk9C = prim;
        while (prim) {
            prim->drawMode = DRAW_HIDE;
            prim = prim->next;
        }
        break;
    case 1:
        count = 0;
        src = self->ext.et_801B7CC8.prim;
        while (src != self->ext.et_801B7CC8.unk9C) {
            if (!(src->drawMode & DRAW_HIDE)) {
                count++;
                if (!(Random() & 0xF)) {
                    prim = self->ext.et_801B7CC8.unk9C;
                    prim = func_us_801B7C44(prim, 4);
                    if (prim) {
                        src->r0 = 0xB0;
                        src->r1 = 0x98;
                        src->r2 = 0xA0;
                        src->r3 = 0x88;
                        UnkRecursivePrimFunc2(src, 1, prim, SP(0));
                        src->drawMode = DRAW_HIDE;
                    }
                }
            }
            src = src->next;
        }
        src = self->ext.et_801B7CC8.unk9C;
        while (src) {
            if (!(src->drawMode & DRAW_HIDE)) {
                count++;
                if (src->r0 > 0x80) {
                    src->r0--;
                    if (src->r0 == 0x80) {
                        prim = self->ext.et_801B7CC8.unk9C;
                        prim = func_us_801B7C44(prim, 4);
                        if (prim) {
                            src->r0 = 0x20;
                            src->r1 = 0x14;
                            src->r2 = 0x18;
                            src->r3 = 0x10;
                            UnkRecursivePrimFunc2(src, 1, prim, SP(0));
                            src->drawMode = DRAW_HIDE;
                            src->p3 = 0;
                        } else {
                            src->r0 += (Random() & 0x1F) + 2;
                        }
                    }
                } else {
                    if (!--src->r0) {
                        src->p3 = 0;
                        src->drawMode = DRAW_HIDE;
                    } else if (src->r0 < 0x10) {
                        src->y0 += (8 - src->r0 / 2);
                        src->y1 += (8 - src->r0 / 2);
                        src->y2 += (8 - src->r0 / 2);
                        src->y3 += (8 - src->r0 / 2);
                    }
                }
            }
            src = src->next;
        }
        if (!count) {
            entity = self - 10;
            entity->ext.et_801B365C.unk9B = 2;
            self->step++;
        }
        break;
    case 2:
        entity = self - 10;
        if (entity->ext.et_801B365C.unk9B == 3) {
            prim = self->ext.et_801B7CC8.prim;
            self->ext.et_801B7CC8.unk80 = prim;
            prim->type = PRIM_G4;
            prim->x0 = prim->x1 = prim->x2 = prim->x3 = self->posX.i.hi;
            prim->y0 = prim->y1 = 0;
            prim->y2 = prim->y3 = 0xF0;
            PGREY(prim, 0) = 0;
            LOW(prim->r1) = LOW(prim->r0);
            prim->r2 = 0xF0;
            prim->g2 = 0xF0;
            prim->b2 = 0xF0;
            LOW(prim->r3) = LOW(prim->r2);
            prim->priority = D_us_801CE56C + 0x10;
            prim->drawMode = DRAW_UNK_40 | DRAW_TPAGE2 | DRAW_TPAGE |
                             DRAW_COLORS | DRAW_UNK02 | DRAW_TRANSP;
            prim = prim->next;
            self->ext.et_801B7CC8.prim = prim;
            for (i = 0; i < 6; i++, entity++) {
                entity = self - 10;
                entity += D_us_801812D8[i];
                src = entity->ext.prim;
                while (src) {
                    next = prim->next;
                    *prim = *src;
                    prim->next = next;
                    prim->clut = PAL_BREAKABLE;
                    src = src->next;
                    prim = prim->next;
                }
            }
            self->ext.et_801B7CC8.unk9C = prim;
            while (prim) {
                prim->drawMode = DRAW_HIDE;
                prim = prim->next;
            }
            self->ext.et_801B7CC8.unk84 = 0x28;
            self->step++;
        }
        break;
    case 3:
        prim = self->ext.et_801B7CC8.unk80;
        prim->x2 = prim->x0 -= 6;
        prim->x3 = prim->x1 += 6;
        prim->y0 = prim->y1 = 0;
        prim->y2 = prim->y3 = 0xF0;
        if ((prim->x0 & 0xF000) && (prim->x3 & 0xF00)) {
            prim->x0 = prim->x2 = 0;
            prim->x1 = prim->x3 = 0x100;
            prim->drawMode &= ~DRAW_UNK02;
            self->ext.et_801B7CC8.unk94 = 1;
            self->step++;
            entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
            if (entity) {
                CreateEntityFromEntity(E_ID(UNK_3E), self, entity);
                entity->facingLeft = self->facingLeft;
                self->ext.et_801B7CC8.unkA4 = entity;
            }
        }
        break;
    case 4:
        if (!--self->ext.et_801B7CC8.unk94) {
            g_api.PlaySfx(SFX_METAL_CLANG_A);
            self->ext.et_801B7CC8.unk94 = 4;
            src = self->ext.et_801B7CC8.prim;
            for (i = 0; i < self->ext.et_801B7CC8.unk84; i++) {
                src = src->next;
            }
            prim = self->ext.et_801B7CC8.unk9C;
            prim = FindFirstUnkPrim2(prim, 4);
            if (prim) {
                src->p3 = 1;
                src->r0 = 0x24;
                src->r1 = 0x28;
                src->r2 = 0x2C;
                src->r3 = 0x21;
                UnkRecursivePrimFunc2(src, 1, prim, SP(0));
                src->drawMode |= DRAW_HIDE;
                self->ext.et_801B7CC8.unk84 -= 1;
                if (self->ext.et_801B7CC8.unk84 < 0) {
                    g_api.PlaySfx(SFX_TELEPORT_BANG_B);
                    self->step++;
                }
            }
        }
    case 5:
        prim = self->ext.et_801B7CC8.unk80;
        if (g_Timer % 2) {
            prim->drawMode =
                DRAW_UNK_40 | DRAW_TPAGE2 | DRAW_TPAGE | DRAW_TRANSP;
        } else {
            prim->drawMode = DRAW_HIDE;
        }
        count = self->ext.et_801B7CC8.unk84;
        src = self->ext.et_801B7CC8.unk9C;
        self->ext.et_801B7CC8.unk88++;
        while (src) {
            if (!(src->drawMode & DRAW_HIDE)) {
                count++;
                src->r0--;
                switch ((src->r0 & 0xF0) >> 4) {
                case 3:
                case 2:
                    if (self->ext.et_801B7CC8.unk88 & 1) {
                        src->x0 += 1;
                        src->x1 += 1;
                        src->x2 += 1;
                        src->x3 += 1;
                    } else {
                        src->x0 -= 1;
                        src->x1 -= 1;
                        src->x2 -= 1;
                        src->x3 -= 1;
                    }
                    break;
                case 1:
                    if (src->r0 == 0x10) {
                        prim = self->ext.et_801B7CC8.unk9C;
                        prim = FindFirstUnkPrim2(prim, 4);
                        if (prim) {
                            src->p3 = 3;
                            src->r0 = 0xD;
                            src->r1 = 6;
                            src->r2 = 0xE;
                            src->r3 = 0x14;
                            UnkRecursivePrimFunc2(src, 1, prim, SP(0));
                            src->drawMode = DRAW_HIDE;
                            src->p3 = 0;
                        } else {
                            src->r0 += Random() & 0xF;
                        }
                    }
                    src->y0 -= 1;
                    src->y1 -= 1;
                    src->y2 -= 1;
                    src->y3 -= 1;
                    break;
                case 0:
                    src->y0 -= (8 - src->r0 / 2);
                    src->y1 -= (8 - src->r0 / 2);
                    src->y2 -= (8 - src->r0 / 2);
                    src->y3 -= (8 - src->r0 / 2);
                    if (!src->r0) {
                        src->drawMode = DRAW_HIDE;
                        src->p3 = 0;
                    }
                    break;
                }
            }
            src = src->next;
        }
        if (count < 0) {
            entity = self - 10;
            entity->ext.et_801B365C.unk9B = 2;
            entity = self->ext.et_801B7CC8.unkA4;
            entity->step++;
            self->step++;
        }
        break;
    case 6:
        prim = self->ext.et_801B7CC8.unk80;
        prim->drawMode = DRAW_UNK_40 | DRAW_TPAGE2 | DRAW_TPAGE | DRAW_TRANSP;
        prim->y0 = prim->y1 = 0;
        prim->y2 = prim->y3 = 0xF0;
        prim->x2 = prim->x0 += 2;
        prim->x3 = prim->x1 -= 2;
        if (prim->x0 > prim->x1) {
            prim->drawMode = DRAW_HIDE;
            self->ext.et_801B7CC8.unk94 = 1;
            self->step++;
        }
        break;
    case 7:
        entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
        if (entity) {
            CreateEntityFromEntity(E_ID(LIFE_UP_SPAWN), self, entity);
            entity->posY.i.hi -= 0x28;
            entity->params = 0;
            D_us_80181190 = 1;
            stopMusicFlag = 1;
            currentMusicId = MU_DANCE_OF_PALES;
            self->step++;
        }
        break;
    case 8:
        if (!g_api.func_80131F68()) {
            stopMusicFlag = 0;
            g_api.PlaySfx(currentMusicId);
            DestroyEntity(self);
        }
        break;
    }
}

// SPDX-License-Identifier: AGPL-3.0-or-later
//! O=1
// Weapon ID #29. Used by weapons:
// Fire shield, Unknown#213
#include "weapon_private.h"
#include "gen/w_029_1.h"
#include "gen/w_029_2.h"
#define g_Animset w_029_1
#define g_Animset2 w_029_2
#include "items.h"
#include "sfx.h"

static u16 D_CF000_8017A884[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x0421, 0x10A5, 0x212A, 0x31AE, 0x4233, 0x52D8, 0x108B, 0x0013,
     0x001F, 0x1D70, 0x121D, 0x165D, 0x1EBE, 0x26FE, 0x2F5F},
    {0x0000, 0x0421, 0x10A5, 0x212A, 0x31AE, 0x4233, 0x52D8, 0x108B, 0x0013,
     0x001F, 0x1D70, 0x2F5F, 0x121D, 0x165D, 0x1EBE, 0x26FE},
    {0x0000, 0x0421, 0x10A5, 0x212A, 0x31AE, 0x4233, 0x52D8, 0x108B, 0x0013,
     0x001F, 0x1D70, 0x26FE, 0x2F5F, 0x121D, 0x165D, 0x1EBE},
    {0x0000, 0x0421, 0x10A5, 0x212A, 0x31AE, 0x4233, 0x52D8, 0x108B, 0x0013,
     0x001F, 0x1D70, 0x1EBE, 0x26FE, 0x2F5F, 0x121D, 0x165D},
    {0x0000, 0x0421, 0x10A5, 0x212A, 0x31AE, 0x4233, 0x52D8, 0x108B, 0x0013,
     0x001F, 0x1D70, 0x165D, 0x1EBE, 0x26FE, 0x2F5F, 0x121D},
    {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
     0x0000, 0x0000, 0x0000, 0x165D, 0x0000, 0x0000, 0x2F5F},
    {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
     0x0000, 0x0000, 0x2F5F, 0x0000, 0x165D, 0x0000, 0x0000},
    {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
     0x0000, 0x0000, 0x0000, 0x2F5F, 0x0000, 0x165D, 0x0000},
    {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
     0x0000, 0x0000, 0x0000, 0x0000, 0x2F5F, 0x0000, 0x165D},
    {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
     0x0000, 0x0000, 0x165D, 0x0000, 0x0000, 0x2F5F, 0x0000},
    {0x0000, 0x046A, 0x00F1, 0x017A, 0x123F, 0x2B3F, 0x0C63, 0x39CE, 0x56B5,
     0x0000, 0x0000, 0x0000, 0x0000, 0x3297, 0x4FF3, 0x03C0},
    {0x0000, 0x046A, 0x00F1, 0x017A, 0x123F, 0x2B3F, 0x0C63, 0x39CE, 0x56B5,
     0x0000, 0x0000, 0x0000, 0x2E55, 0x0000, 0x03E0, 0x02C0},
    {0x0000, 0x046A, 0x00F1, 0x017A, 0x123F, 0x2B3F, 0x0C63, 0x39CE, 0x56B5,
     0x0000, 0x0000, 0x2E14, 0x0000, 0x0000, 0x03C0, 0x0240},
    {0x0000, 0x046A, 0x00F1, 0x017A, 0x123F, 0x2B3F, 0x0C63, 0x39CE, 0x56B5,
     0x0000, 0x2E14, 0x0000, 0x0000, 0x0000, 0x0280, 0x0180},
    {0x0000, 0x046A, 0x00F1, 0x017A, 0x123F, 0x2B3F, 0x0C63, 0x39CE, 0x56B5,
     0x2E55, 0x0000, 0x0000, 0x0000, 0x0000, 0x0180, 0x0180},
    {0x0000, 0x0017, 0x011B, 0x023F, 0x37FF, 0x67FF, 0x0C63, 0x39CE, 0x56B5,
     0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x03C0, 0x0240},
    {0x0000, 0x001F, 0x001A, 0x0015, 0x0011, 0x000F, 0x000D, 0x000B, 0x0009,
     0x00BF, 0x015F, 0x01FF, 0x131F, 0x2FFF, 0x4FFF, 0x7FFF},
    {0x0000, 0x001A, 0x0018, 0x0016, 0x0015, 0x0013, 0x0012, 0x0010, 0x000F,
     0x0016, 0x011F, 0x057F, 0x09DF, 0x0A3F, 0x0E9F, 0x131F},
};

static AnimationFrame D_CF000_8017AAC4[] = {
    POSE(2, 1, 1),
    POSE_LOOP(0),
};

static AnimationFrame D_CF000_8017AACC[] = {
    POSE(2, 2, 2),
    POSE_LOOP(0),
};

static AnimationFrame D_CF000_8017AAD4[] = {
    POSE(2, 3, 3),    POSE(2, 4, 3),    POSE(2, 5, 3), POSE(2, 6, 3),
    POSE(2, 7, 3),    POSE(2, 8, 3),    POSE(2, 9, 4), POSE(2, 0x0A, 1),
    POSE(2, 0x0B, 1), POSE(2, 0x0C, 1), POSE_LOOP(0),
};

static AnimationFrame D_CF000_8017AB00[] = {
    POSE(3, 0x0D, 1),  POSE(3, 0x0E, 7),  POSE(3, 0x0F, 8),  POSE(3, 0x10, 9),
    POSE(3, 0x11, 10), POSE(3, 0x12, 11), POSE(3, 0x13, 12), POSE(3, 0x14, 13),
    POSE(3, 0x15, 14), POSE(3, 0x16, 13), POSE(3, 0x17, 12), POSE(3, 0x18, 11),
    POSE(3, 0x19, 10), POSE(3, 0x1A, 9),  POSE(3, 0x1B, 8),  POSE(3, 0x1C, 7),
    POSE_LOOP(0),
};

static AnimationFrame D_CF000_8017AB44[] = {
    POSE(1, 0x24, 1), POSE(1, 0x25, 1), POSE(1, 0x26, 1), POSE(1, 0x27, 1),
    POSE(1, 0x28, 1), POSE(1, 0x29, 1), POSE(1, 0x2A, 1), POSE(1, 0x2B, 1),
    POSE(1, 0x2C, 1), POSE(1, 0x2D, 1), POSE(1, 0x2E, 1), POSE(1, 0x2F, 1),
    POSE(1, 0x30, 1), POSE_LOOP(0),
};

static AnimationFrame D_CF000_8017AB7C[] = {
    POSE(1, 0x2A, 1), POSE(1, 0x2B, 1), POSE(1, 0x2C, 1), POSE(1, 0x2D, 1),
    POSE(1, 0x2E, 1), POSE(1, 0x2F, 1), POSE(1, 0x30, 1), POSE_LOOP(0),
};

static AnimationFrame D_CF000_8017AB9C[] = {
    POSE(2, 0x21, 1), POSE(2, 0x22, 1), POSE(2, 0x23, 1), POSE(2, 0x24, 1),
    POSE(2, 0x25, 1), POSE(2, 0x26, 1), POSE(2, 0x27, 1), POSE(2, 0x28, 1),
    POSE(2, 0x29, 1), POSE(2, 0x2A, 1), POSE(2, 0x2B, 1), POSE(2, 0x2C, 1),
    POSE(2, 0x2D, 1), POSE(2, 0x2E, 1), POSE(2, 0x2F, 1), POSE(2, 0x30, 1),
    POSE_LOOP(0),
};

static AnimationFrame D_CF000_8017ABE0[] = {
    POSE(2, 0x31, 1),
    POSE(2, 0x32, 1),
    POSE(2, 0x33, 1),
    POSE_END,
};

static AnimationFrame D_CF000_8017ABF0[] = {
    POSE(2, 0x34, 2),
    POSE(2, 0x35, 2),
    POSE(2, 0x36, 2),
    POSE_END,
};

static AnimationFrame D_CF000_8017AC00[] = {
    POSE(2, 0x33, 1),
    POSE(2, 0x32, 1),
    POSE(2, 0x31, 1),
    POSE_END,
};

static AnimationFrame D_CF000_8017AC10[] = {
    POSE(2, 0x36, 2),
    POSE(2, 0x35, 2),
    POSE(2, 0x34, 2),
    POSE_END,
};

static AnimationFrame D_CF000_8017AC20[] = {
    POSE(4, 0x1D, 1),
    POSE(4, 0x1E, 1),
    POSE_LOOP(0),
};

static AnimationFrame D_CF000_8017AC2C[] = {
    POSE(2, 0x1F, 6),
    POSE(2, 0x20, 6),
    POSE_LOOP(0),
};

static AnimationFrame D_CF000_8017AC38[] = {
    POSE(3, 0x37, 17), POSE(3, 0x38, 17), POSE(3, 0x38, 17), POSE(3, 0x38, 16),
    POSE(3, 0x38, 15), POSE(3, 0x39, 1),  POSE(3, 0x3A, 1),  POSE(3, 0x3B, 1),
    POSE(3, 0x3C, 1),  POSE(3, 0x3D, 1),  POSE(3, 1, 1),     POSE(3, 1, 1),
    POSE(3, 1, 1),     POSE(3, 1, 1),     POSE(3, 1, 1),     POSE_LOOP(0),
};

static s8 D_CF000_8017AC78[] = {
    0,  0,  0,   0,   14, -7, 4,  12, 14, 13, 4,  12, -11, -7, 4,  12, 1,  -5,
    4,  12, -32, -31, 0,  0,  22, -6, 4,  12, 15, -6, 4,   12, 16, -5, 4,  12,
    17, -4, 4,   12,  18, -3, 4,  12, 19, -2, 4,  12, 20,  -1, 4,  12, 21, 0,
    4,  12, 22,  1,   4,  12, 12, -5, 4,  12, 10, -3, 4,   12, 8,  -1, 4,  12,
};

static AnimationFrame* D_CF000_8017ACC0[] = {
    D_CF000_8017AAC4, D_CF000_8017AACC, D_CF000_8017AC2C, D_CF000_8017AC38,
    D_CF000_8017AC20, D_CF000_8017AB9C, D_CF000_8017AB7C, D_CF000_8017AB44,
    D_CF000_8017AB00, D_CF000_8017AAD4, D_CF000_8017ABE0, D_CF000_8017ABF0,
    D_CF000_8017AC00, D_CF000_8017AC10,
};

static u16 D_CF000_8017ACF8[] = {
    0x0000, 0x0001, 0x0002, 0x0003, 0x0004, 0x0000,
};

static u16 D_CF000_8017AD04[] = {
    0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x0000,
};

static u16 D_CF000_8017AD10[] = {
    0x000A, 0x000F, 0x000B, 0x000F, 0x000C,
    0x000F, 0x000D, 0x000F, 0x000E, 0x000F,
};

static AnimationFrame D_CF000_8017AD24[] = {
    POSE(3, 0x3F, 6), POSE(3, 0x40, 6), POSE(3, 0x3F, 6),
    POSE(3, 0x40, 6), POSE(3, 0x41, 6), POSE(3, 0x42, 6),
    POSE(3, 0x41, 6), POSE(3, 0x42, 6), POSE_LOOP(0),
};

static u16* g_WeaponCluts[] = {
    D_CF000_8017A884,
    D_CF000_8017A884,
};

#include "shared.h"

typedef struct {
    f32 posX;
    f32 posY;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 spawnDelay;
    s16 unk14;
    s16 state;
} FireShieldDragon;

static FireShieldDragon D_CF000_8017C9A0[2][20];

void EntityWeaponAttack(Entity* self) {
    s32 anim;
    s32 handButton;
    s32 unkAC_offset;

    anim = 0;
    unkAC_offset = 0;
    if (g_HandId != 0) {
        handButton = PAD_CIRCLE;
    } else {
        handButton = PAD_SQUARE;
    }
    if (!(handButton & g_Player.padPressed) && (self->step < 3)) {
        self->poseTimer = 0;
        self->pose = 0;
        self->step = 3;
    }
    if (self->step != 4) {
        self->posX.val = PLAYER.posX.val;
        self->posY.val = PLAYER.posY.val;
        self->facingLeft = PLAYER.facingLeft;
    }
    if ((g_Player.status & PLAYER_STATUS_UNK10000) && (self->step != 4)) {
        self->zPriority = PLAYER.zPriority + 2;
        self->step = 4;
        if (g_Player.vram_flag & TOUCHING_GROUND) {
            self->velocityX = PLAYER.velocityX;
        } else {
            self->velocityX = PLAYER.velocityX * 2;
        }
        self->velocityY = FIX(-3.5);
        self->ext.weapon.lifetime = 128;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        self->animCurFrame = 0x3E;
    }
    if ((PLAYER.step == 2) && (PLAYER.step_s != 2)) {
        unkAC_offset++;
    }
    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);
        if (self->params & ANIMSET_OVL_FLAG) {
            self->animSet = ANIMSET_OVL(18);
            self->ext.weapon.angle = 0x128;
            self->unk5A = 0x66;
        } else {
            self->animSet = ANIMSET_OVL(16);
            self->ext.weapon.angle = 0x110;
            self->unk5A = 0x64;
        }
        self->flags = FLAG_POS_PLAYER_LOCKED + FLAG_UNK_20000;
        self->zPriority = PLAYER.zPriority - 2;
        g_Player.unk48 = 1;
        SetWeaponProperties(self, 0);
        self->step++;
    case 1:
        self->ext.weapon.anim = unkAC_offset + 10;
        if (self->poseTimer < 0) {
            self->step++;
        }
        break;
    case 2:
        switch (PLAYER.ext.player.anim) {
        case 9:
        case 10:
        case 11:
            anim++;
        case 7:
            anim++;
        case 8:
            anim++;
        case 12:
            anim++;
        case 13:
            anim++;
        case 24:
        case 25:
            anim++;
        case 14:
        case 15:
            anim++;
        case 26:
            anim += 2;
            self->pose = PLAYER.pose;
            break;
        default:
            self->pose = 0;
            anim = anim + unkAC_offset;
            break;
        }
        self->ext.weapon.anim = anim;
        self->poseTimer = 2;
        break;
    case 3:
        g_Player.unk48 = 0;
        self->ext.weapon.anim = unkAC_offset + 12;
        if (self->poseTimer < 0) {
            DestroyEntity(self);
            return;
        }
        break;
    case 4:
        self->hitboxState = 0;
        g_Player.unk48 = 0;
        self->drawFlags |= ENTITY_ROTATE;
        self->posY.val += self->velocityY;
        self->posX.val += self->velocityX;
        self->velocityY += FIX(20.0 / 128);
        self->rotate = self->rotate + 0x80;
        if (--self->ext.weapon.lifetime < 16) {
            self->drawFlags |= ENTITY_BLINK;
        }
        if (--self->ext.weapon.lifetime == 0) {
            DestroyEntity(self);
            return;
        }
        break;
    }
    if (self->step != 4) {
        g_api.PlayAnimation(D_CF000_8017AC78, D_CF000_8017ACC0);
        if (g_GameTimer % 5 == 0) {
            g_api.CreateEntFactoryFromEntity(self, WFACTORY(0x38, 0), 0);
        }
    }
    self->palette =
        self->ext.weapon.angle + D_CF000_8017ACF8[g_GameTimer / 2 % 5];
    self->drawFlags = PLAYER.drawFlags;
    self->scaleY = PLAYER.scaleY;
    self->rotPivotY = PLAYER.rotPivotY;
    return;
}

s32 func_ptr_80170004(Entity* self) {
    if (self->ext.weapon.parent->ext.weapon.equipId != ITEM_FIRE_SHIELD) {
        DestroyEntity(self);
        return;
    }
    if (self->step == 0) {
        self->animSet = self->ext.weapon.parent->animSet;
        self->zPriority = self->ext.weapon.parent->zPriority + 4;
        self->unk5A = self->ext.weapon.parent->unk5A;
        self->ext.weapon.angle = self->ext.weapon.parent->ext.weapon.angle;
        self->animCurFrame = self->ext.weapon.parent->animCurFrame;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        self->drawFlags = ENTITY_OPACITY | ENTITY_MASK_R;
        self->opacity = 0x80;
        self->ext.weapon.unk7E = 0x14;
        self->step++;
    } else {
        if (self->opacity >= 7) {
            self->opacity -= 7;
        }

        if (--self->ext.weapon.unk7E == 0) {
            DestroyEntity(self);
            return;
        }
    }
    self->palette =
        self->ext.weapon.angle + D_CF000_8017AD04[g_GameTimer / 2 % 5];
}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 29; }

void EntityWeaponShieldSpell(Entity* self) {
    Primitive* prim;
    s32 var_v0;
    u16 selfX;
    u16 selfY;

    switch (self->step) {
    case 0:
        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, 1);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        SetSpriteBank1(g_Animset);
        if (g_HandId != 0) {
            self->animSet = ANIMSET_OVL(18);
            self->ext.weapon.childPalette = PAL_UNK_128;
            self->unk5A = 0x66;
            self->ext.shield.unk7C = 0;
            self->ext.shield.unk7D = 0x80;
        } else {
            self->animSet = ANIMSET_OVL(16);
            self->ext.weapon.childPalette = PAL_UNK_110;
            self->unk5A = 0x64;
            self->ext.shield.unk7C = 0x80;
            self->ext.shield.unk7D = 0;
        }
        self->posY.i.hi -= 8;
        self->flags =
            FLAG_KEEP_ALIVE_OFFCAMERA | FLAG_HAS_PRIMS | FLAG_UNK_10000;
        self->zPriority = PLAYER.zPriority - 2;
        self->facingLeft = PLAYER.facingLeft;
        self->animCurFrame = 0x3E;
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
        self->scaleY = 0;
        self->scaleX = 0;
        prim = &g_PrimBuf[self->primIndex];
        prim->clut = PAL_UNK_19F;
        prim->tpage = 0x19;
        prim->u0 = prim->u2 = 0x80;
        prim->u1 = prim->u3 = 0xCF;
        prim->v0 = prim->v1 = self->ext.shield.unk7C;
        prim->v2 = prim->v3 = self->ext.shield.unk7C + 0x4F;
        self->ext.weapon.angSpd = 0;
        prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 = prim->b1 =
            prim->r2 = prim->g2 = prim->b2 = prim->r3 = prim->g3 = prim->b3 =
                0x80;
        prim->priority = self->zPriority - 4;
        prim->drawMode =
            DRAW_UNK_40 | DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;
        SetSpeedX(FIX(-2));
        self->velocityY = 0;
        DestroyEntityWeapon(1);
        g_api.PlaySfx(SFX_ANIME_SWORD_C);
        g_unkGraphicsStruct.unk28 = 1;
        self->step++;
        break;

    case 1:
        DecelerateX(FIX(1.0 / 16));
        self->velocityY -= FIX(20.0 / 128);
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        self->scaleX += 12;
        self->scaleY = self->scaleX;
        self->ext.weapon.angSpd = self->scaleX * 40 / 256;

        if (self->scaleX >= 0x100) {
            self->ext.weapon.angSpd = 0x28;
            self->scaleX = 0x100;
            self->scaleY = 0x100;
            self->ext.weapon.angle = 8;
            self->step++;
        }
        self->palette =
            self->ext.weapon.childPalette + D_CF000_8017ACF8[g_Timer / 2 % 5];
        break;
    case 2:
        if (--self->ext.weapon.angle == 0) {
            self->step++;
        }
        self->palette =
            self->ext.weapon.childPalette + D_CF000_8017ACF8[g_Timer / 2 % 5];
        break;
    case 3:
        self->palette = self->ext.weapon.childPalette +
                        D_CF000_8017ACF8[g_GameTimer / 2 % 5];
        self->scaleX -= 0x10;
        self->scaleY = self->scaleX;
        if (self->scaleX <= 0) {
            self->scaleX = 0;
            self->anim = D_CF000_8017AD24;
            self->pose = 0;
            self->poseTimer = 0;
            self->flags |= FLAG_UNK_100000;
            self->ext.weapon.angle = 0x20;
            self->palette = self->ext.weapon.childPalette;
            self->zPriority = 0x1B6;
            g_api.PlaySfx(SFX_TRANSFORM);
            self->step++;
        }
        break;
    case 4:
        self->ext.weapon.angSpd += 8;
        self->scaleX += 0x10;
        if (self->scaleX >= 0x100) {
            self->scaleX = 0x100;
        }
        self->scaleY = self->scaleX;
        prim = &g_PrimBuf[self->primIndex];
        if (prim->b3 >= 9) {
            prim->b3 -= 4;
        }
        prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 = prim->b1 =
            prim->r2 = prim->g2 = prim->b2 = prim->r3 = prim->g3 = prim->b3;
        if (--self->ext.weapon.angle == 0) {
            prim->drawMode |= DRAW_HIDE;
            g_api.PlaySfx(SFX_FIREBALL_SHOT_A);
            // TODO: FACTORY()
            g_api.CreateEntFactoryFromEntity(
                self, ((g_HandId + 1) << 14) + 102, 0);
            self->ext.weapon.angle = 0x18;
            g_unkGraphicsStruct.unk28 = 0;
            self->step++;
        }
        break;
    case 5:
        if (--self->ext.weapon.angle == 0) {
            self->step++;
        }
        break;
    case 6:
        self->scaleX -= 0x10;
        self->scaleY = self->scaleX;
        if (self->scaleX <= 0) {
            DestroyEntity(self);
            return;
        }
        break;
    }
    selfX = self->posX.i.hi;
    selfY = self->posY.i.hi;
    prim = &g_PrimBuf[self->primIndex];
    prim->x0 = prim->x2 = selfX - self->ext.weapon.angSpd;
    prim->x1 = prim->x3 = (selfX + self->ext.weapon.angSpd) - 1;
    prim->y0 = prim->y1 = selfY - self->ext.weapon.angSpd;
    prim->y2 = prim->y3 = (selfY + self->ext.weapon.angSpd) - 1;
    return;
}

void func_ptr_80170024(Entity* self) {
    // All these variables are kind of guessing names, behavior of this
    // function is a little unclear.
    Primitive* firstPrim;
    s16 prev_x2;
    s16 prev_y2;
    s16 dragonNumber;
    Primitive* prim;
    s16 angle1;
    s16 temp_s1;
    s16 angle2;
    s32 centerX;
    s32 nextX;
    s32 centerY;
    s32 nextY;
    s16 prev_x3;
    s16 prev_x4;
    s32 unkCosine;
    s32 unkSine;
    s16 size;
    s32 i;
    s16 facingLeft;
    s16 nextX_copy;
    s16 nextY_copy;

    FireShieldDragon* var_s7;

    dragonNumber = (u8)self->params;
    facingLeft = self->facingLeft;
    switch (self->step) {
    case 0:
        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, 0x13);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        if (g_HandId != 0) {
            self->ext.weapon.childPalette = PAL_UNK_128;
            self->ext.shield.unk7D = 0x80;
        } else {
            self->ext.weapon.childPalette = PAL_UNK_110;
            self->ext.shield.unk7D = 0;
        }
        self->flags |= FLAG_KEEP_ALIVE_OFFCAMERA | FLAG_HAS_PRIMS;
        self->ext.shield.unk9C = 0x40;

        for (i = 0, prim = &g_PrimBuf[self->primIndex]; prim != NULL; i++,
            prim = prim->next) {
            prim->tpage = 0x19;
            prim->clut = self->ext.weapon.childPalette;
            prim->priority = 0x1BC;
            prim->drawMode = DRAW_DEFAULT;
            prim->u0 = prim->u2 = 0x50;
            prim->v0 = prim->v1 = self->ext.shield.unk7D + 8;
            prim->u1 = prim->u3 = 0x7F;
            prim->v2 = prim->v3 = self->ext.shield.unk7D + 0x2F;
            if (i == 0) { // for the first prim. Maybe this is the dragon head
                          // or something?
                prim->u0 = prim->u1 = 0;
                prim->u2 = prim->u3 = 0x57;
                prim->v0 = prim->v2 = self->ext.shield.unk7D + 0x30;
                prim->v1 = prim->v3 = self->ext.shield.unk7D + 0x6F;
            }
            prim->priority = 0x1BA;
        }
        var_s7 = &D_CF000_8017C9A0[dragonNumber][0];
        for (i = 0; i < 20; i++) {
            var_s7->unk8 = 0;
            if (facingLeft) {
                var_s7->unk8 = 0x800;
            }
            var_s7->unk8 += (dragonNumber * 0x540);
            var_s7->unkA = 0xC00;
            var_s7->posX.val = self->posX.val;
            var_s7->posY.val = self->posY.val;
            var_s7->unkC = 0x70;
            var_s7->unk10 = 20;
            if (i == 19) {
                var_s7->unk10 = 0;
            }
            if (i == 18) {
                var_s7->unk10 = 10;
            }
            var_s7->spawnDelay = i * 2 + 1;
            var_s7->unkE = 0xC00;
            var_s7->unk14 = 256;
            var_s7->state = 0;
            var_s7++;
        }
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        self->hitboxHeight = 20;
        self->hitboxWidth = 20;
        self->step += 1;
        break;
    case 1:
        var_s7 = &D_CF000_8017C9A0[dragonNumber][0];
        for (i = 0; i < 20; var_s7++, i++) {
            if (var_s7->state != 0) {
                var_s7->unkE += 0x80;
                var_s7->unk14 -= 4;
                temp_s1 = rsin(var_s7->unkE) / 2 + 0x1000;
                if (var_s7->unk14 < 0) {
                    var_s7->unk14 = 0;
                }
                unkCosine =
                    ((rcos(var_s7->unk8) * var_s7->unkC) >> 0xC) * temp_s1;
                unkSine =
                    -((rsin(var_s7->unk8) * var_s7->unkC) >> 0xC) * temp_s1;
                var_s7->posX.val += unkCosine;
                var_s7->posY.val += unkSine;
                if (!facingLeft) {
                    var_s7->unk8 += ((s16)var_s7->unkA >> 4);
                } else {
                    var_s7->unk8 -= ((s16)var_s7->unkA >> 4);
                }
            }
            switch (var_s7->state) {
            case 0:
                if (--var_s7->spawnDelay == 0) {
                    var_s7->state++;
                }
                break;
            case 1:
                var_s7->unkA -= 40;
                if (var_s7->unkE > 0x1400) {
                    var_s7->state++;
                }
                break;
            case 2:
                var_s7->unkA -= 80;
                var_s7->unkC -= 4;
                if (var_s7->unkC < 0x40) {
                    if (!(self->params & 0x7F)) {
                        g_api.PlaySfx(SFX_FIREBALL_SHOT_A);
                    }
                    var_s7->state++;
                }
                break;
            case 3:
                var_s7->unkE -= 0x60;
                var_s7->unkA -= 48;

                if ((var_s7->posX.val < FIX(-288) ||
                     var_s7->posX.val > FIX(288)) ||
                    (var_s7->posY.val < FIX(0) ||
                     var_s7->posY.val > FIX(256))) {
                    var_s7->unkA = 0;
                }
                var_s7->unkC += 2;
                if (var_s7->unkC > 0x100) {
                    DestroyEntity(self);
                    return;
                }
                break;
            }
        }
        self->ext.shield.unk9C += 2;
        if (self->ext.shield.unk9C > 0x100) {
            self->ext.shield.unk9C = 0x100;
        }
    }
    firstPrim = prim = &g_PrimBuf[self->primIndex];
    var_s7 = &D_CF000_8017C9A0[dragonNumber][0];
    for (i = 0; i < 19; i++, prim = prim->next) {
        prim->clut =
            self->ext.weapon.childPalette + D_CF000_8017AD10[g_Timer / 2 % 10];
        prim->x0 = prev_x2;
        prim->y0 = prev_y2;
        prim->x1 = prev_x3;
        prim->y1 = prev_x4;
        var_s7++;
        size = var_s7->unk10 *
               (rsin(var_s7->unkE) * var_s7->unk14 / 256 + 4096) / 4096;
        centerX = var_s7->posX.i.hi;
        centerY = var_s7->posY.i.hi;
        angle1 = var_s7->unk8 - 0x400;
        angle2 = var_s7->unk8 + 0x400;
        prev_x2 = prim->x2 = centerX + (((rcos(angle1) >> 4) * size) >> 8);
        prev_y2 = prim->y2 = centerY - (((rsin(angle1) >> 4) * size) >> 8);
        prim->x3 = prev_x3 = centerX + (((rcos(angle2) >> 4) * size) >> 8);
        prim->y3 = prev_x4 = centerY - (((rsin(angle2) >> 4) * size) >> 8);
    }

    var_s7 = &D_CF000_8017C9A0[dragonNumber][0];
    size = ((self->ext.shield.unk9C * 54 / 256) *
            (rsin(var_s7->unkE) * var_s7->unk14 / 256 + 4096)) /
           4096;
    nextX = (var_s7 + 1)->posX.i.hi;
    nextX_copy = nextX;
    nextY = (var_s7 + 1)->posY.i.hi;
    nextY_copy = nextY;
    angle1 = var_s7->unk8 - 0x199;
    angle2 = var_s7->unk8 + 0x199;
    firstPrim->x0 = nextX + (((rcos(angle1) >> 4) * size) >> 8);
    firstPrim->y0 = nextY - (((rsin(angle1) >> 4) * size) >> 8);
    firstPrim->x1 = nextX + (((rcos(angle2) >> 4) * size) >> 8);
    firstPrim->y1 = nextY - (((rsin(angle2) >> 4) * size) >> 8);
    angle1 = var_s7->unk8 + 0x999;
    angle2 = var_s7->unk8 + 0x667;
    firstPrim->x2 = nextX + (((rcos(angle1) >> 4) * size) >> 8);
    firstPrim->y2 = nextY - (((rsin(angle1) >> 4) * size) >> 8);
    firstPrim->x3 = nextX + (((rcos(angle2) >> 4) * size) >> 8);
    firstPrim->y3 = nextY - (((rsin(angle2) >> 4) * size) >> 8);
    self->posX.i.hi = nextX_copy;
    self->posY.i.hi = nextY_copy;
    // TODO: FACTORY()
    g_api.CreateEntFactoryFromEntity(self, ((g_HandId + 1) << 14) + 100, 0);
}

void func_ptr_80170028(Entity* self) {
    if (self->ext.weapon.parent->entityId == 0) {
        DestroyEntity(self);
        return;
    }
    if (self->step == 0) {
        self->ext.weapon.equipId = self->ext.weapon.parent->ext.weapon.equipId;
        SetWeaponProperties(self, 0);
        self->hitboxHeight = 14;
        self->hitboxWidth = 14;
        self->ext.weapon.angle = 10;
        self->step++;
        return;
    }
    if (--self->ext.weapon.angle == 0) {
        DestroyEntity(self);
    }
}

void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

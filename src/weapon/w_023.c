// SPDX-License-Identifier: AGPL-3.0-or-later
// Weapon ID #23. Used by weapons:
// Herald shield, Unknown#207
#include "weapon_private.h"
#include "gen/w_023_1.h"
#include "gen/w_023_2.h"
#define g_Animset w_023_1
#define g_Animset2 w_023_2
#include "sfx.h"

static SVECTOR D_A5000_8017C97C[16];

static u16 D_A5000_8017A8A4[N_ARRAY_PAL][COLORS_PER_PAL] = {
    {0x0000, 0x9821, 0x8D2F, 0x9594, 0xA219, 0x92FF, 0x9099, 0x98DF, 0xB4E8,
     0x9084, 0xA109, 0xAD6C, 0xBA11, 0xC654, 0xD2D8, 0xE35C},
    {0x0000, 0x9463, 0xB527, 0xCDAC, 0xDA52, 0xEB18, 0xBF5C, 0xB555, 0xCE3F,
     0x9CC8, 0x910E, 0x9973, 0xAA1A, 0xAE9E, 0xC6FE, 0xE35D},
    {0x0000, 0x815B, 0x819C, 0x921D, 0x969E, 0xAF5F, 0xD7DF, 0xFFFF, 0xE900,
     0xED40, 0xF180, 0xF604, 0xFA85, 0xFF4B, 0xFFD5, 0xFFDC},
    {0x0000, 0x8400, 0x8420, 0x8421, 0x8821, 0x8841, 0x8842, 0x8C42, 0x8C62,
     0x8C63, 0x9063, 0x9083, 0x9084, 0x9484, 0x94A4, 0x94A5},
};

static AnimationFrame D_A5000_8017A924[] = {
    POSE(2, 1, 1),
    POSE_LOOP(0),
};

static AnimationFrame D_A5000_8017A92C[] = {
    POSE(2, 2, 2),
    POSE_LOOP(0),
};

static AnimationFrame D_A5000_8017A934[] = {
    POSE(2, 3, 3),  POSE(2, 4, 3),  POSE(2, 5, 3), POSE(2, 6, 3),
    POSE(2, 7, 3),  POSE(2, 8, 3),  POSE(2, 9, 4), POSE(2, 10, 1),
    POSE(2, 11, 1), POSE(2, 12, 1), POSE_LOOP(0),
};

static AnimationFrame D_A5000_8017A960[] = {
    POSE(3, 13, 1),  POSE(3, 14, 7),  POSE(3, 15, 8),  POSE(3, 16, 9),
    POSE(3, 17, 10), POSE(3, 18, 11), POSE(3, 19, 12), POSE(3, 20, 13),
    POSE(3, 21, 14), POSE(3, 22, 13), POSE(3, 23, 12), POSE(3, 24, 11),
    POSE(3, 25, 10), POSE(3, 26, 9),  POSE(3, 27, 8),  POSE(3, 28, 7),
    POSE_LOOP(0),
};

static AnimationFrame D_A5000_8017A9A4[] = {
    POSE(1, 36, 1), POSE(1, 37, 1), POSE(1, 38, 1), POSE(1, 39, 1),
    POSE(1, 40, 1), POSE(1, 41, 1), POSE(1, 42, 1), POSE(1, 43, 1),
    POSE(1, 44, 1), POSE(1, 45, 1), POSE(1, 46, 1), POSE(1, 47, 1),
    POSE(1, 48, 1), POSE_LOOP(0),
};

static AnimationFrame D_A5000_8017A9DC[] = {
    POSE(1, 42, 1), POSE(1, 43, 1), POSE(1, 44, 1), POSE(1, 45, 1),
    POSE(1, 46, 1), POSE(1, 47, 1), POSE(1, 48, 1), POSE_LOOP(0),
};

static AnimationFrame D_A5000_8017A9FC[] = {
    POSE(2, 33, 1), POSE(2, 34, 1), POSE(2, 35, 1), POSE(2, 36, 1),
    POSE(2, 37, 1), POSE(2, 38, 1), POSE(2, 39, 1), POSE(2, 40, 1),
    POSE(2, 41, 1), POSE(2, 42, 1), POSE(2, 43, 1), POSE(2, 44, 1),
    POSE(2, 45, 1), POSE(2, 46, 1), POSE(2, 47, 1), POSE(2, 48, 1),
    POSE_LOOP(0),
};

static AnimationFrame D_A5000_8017AA40[] = {
    POSE(2, 49, 1),
    POSE(2, 50, 1),
    POSE(2, 51, 1),
    POSE_END,
};

static AnimationFrame D_A5000_8017AA50[] = {
    POSE(2, 52, 2),
    POSE(2, 53, 2),
    POSE(2, 54, 2),
    POSE_END,
};

static AnimationFrame D_A5000_8017AA60[] = {
    POSE(2, 51, 1),
    POSE(2, 50, 1),
    POSE(2, 49, 1),
    POSE_END,
};

static AnimationFrame D_A5000_8017AA70[] = {
    POSE(2, 54, 2),
    POSE(2, 53, 2),
    POSE(2, 52, 2),
    POSE_END,
};

static AnimationFrame D_A5000_8017AA80[] = {
    POSE(4, 29, 1),
    POSE(4, 30, 1),
    POSE_LOOP(0),
};

static AnimationFrame D_A5000_8017AA8C[] = {
    POSE(2, 31, 6),
    POSE(2, 32, 6),
    POSE_LOOP(0),
};

static AnimationFrame D_A5000_8017AA98[] = {
    POSE(3, 55, 17), POSE(3, 56, 17), POSE(3, 56, 17), POSE(3, 56, 16),
    POSE(3, 56, 15), POSE(3, 57, 1),  POSE(3, 58, 1),  POSE(3, 59, 1),
    POSE(3, 60, 1),  POSE(3, 61, 1),  POSE(3, 1, 1),   POSE(3, 1, 1),
    POSE(3, 1, 1),   POSE(3, 1, 1),   POSE(3, 1, 1),   POSE_LOOP(0),
};

static s8 D_A5000_8017AAD8[][4] = {
    {0x00, 0x00, 0x00, 0x00}, {0x0E, 0xF9, 0x04, 0x0C},
    {0x0E, 0x0D, 0x04, 0x0C}, {0xF5, 0xF9, 0x04, 0x0C},
    {0x01, 0xFB, 0x04, 0x0C}, {0xE0, 0xE1, 0x00, 0x00},
    {0x16, 0xFA, 0x04, 0x0C}, {0x0F, 0xFA, 0x04, 0x0C},
    {0x10, 0xFB, 0x04, 0x0C}, {0x11, 0xFC, 0x04, 0x0C},
    {0x12, 0xFD, 0x04, 0x0C}, {0x13, 0xFE, 0x04, 0x0C},
    {0x14, 0xFF, 0x04, 0x0C}, {0x15, 0x00, 0x04, 0x0C},
    {0x16, 0x01, 0x04, 0x0C}, {0x0C, 0xFB, 0x04, 0x0C},
    {0x0A, 0xFD, 0x04, 0x0C}, {0x08, 0xFF, 0x04, 0x0C},
};

static AnimationFrame* D_A5000_8017AB20[] = {
    D_A5000_8017A924, D_A5000_8017A92C, D_A5000_8017AA8C, D_A5000_8017AA98,
    D_A5000_8017AA80, D_A5000_8017A9FC, D_A5000_8017A9DC, D_A5000_8017A9A4,
    D_A5000_8017A960, D_A5000_8017A934, D_A5000_8017AA40, D_A5000_8017AA50,
    D_A5000_8017AA60, D_A5000_8017AA70,
};

static AnimationFrame D_A5000_8017AB58[] = {
    POSE(2, 63, 6), POSE(2, 64, 6), POSE(2, 65, 6),
    POSE(2, 66, 6), POSE(3, 67, 6), POSE_LOOP(0),
};

static s32 D_A5000_8017AB70[] = {
    0x0,    0x200,  0x400,  0x600,  0x800,  0xA00,  0xC00,  0xE00,
    0x1000, 0x1200, 0x1400, 0x1600, 0x1800, 0x1A00, 0x1C00, 0x1E00,
};

static u8 D_A5000_8017ABB0[] = {
    0x80, 0x00, 0xBF, 0x00, 0x80, 0x3F, 0xBF, 0x3F, 0xBF, 0x00, 0x80,
    0x00, 0xBF, 0x3F, 0x80, 0x3F, 0x80, 0x3F, 0xBF, 0x3F, 0x80, 0x00,
    0xBF, 0x00, 0xBF, 0x3F, 0x80, 0x3F, 0xBF, 0x00, 0x80, 0x00,
};

static SVECTOR D_A5000_8017ABD0 = {-48, 0, 32, 0};

static SVECTOR D_A5000_8017ABD8 = {0, 0, 32, 0};

static SVECTOR D_A5000_8017ABE0 = {-48, 0, 0, 0};

static SVECTOR D_A5000_8017ABE8 = {0, 0, 0, 0};

static SVECTOR D_A5000_8017ABF0 = {0, 0, 32, 0};

static SVECTOR D_A5000_8017ABF8 = {48, 0, 32, 0};

static SVECTOR D_A5000_8017AC00 = {0, 0, 0, 0};

static SVECTOR D_A5000_8017AC08 = {48, 0, 0, 0};

static SVECTOR D_A5000_8017AC10 = {-48, 0, 0, 0};

static SVECTOR D_A5000_8017AC18 = {0, 0, 0, 0};

static SVECTOR D_A5000_8017AC20 = {-48, 0, -32, 0};

static SVECTOR D_A5000_8017AC28 = {0, 0, -32, 0};

static SVECTOR D_A5000_8017AC30 = {0, 0, 0, 0};

static SVECTOR D_A5000_8017AC38 = {48, 0, 0, 0};

static SVECTOR D_A5000_8017AC40 = {0, 0, -32, 0};

static SVECTOR D_A5000_8017AC48 = {48, 0, -32, 0};

static SVECTOR* D_A5000_8017AC50[] = {
    &D_A5000_8017ABD0, &D_A5000_8017ABD8, &D_A5000_8017ABE8, &D_A5000_8017ABE0,
    &D_A5000_8017ABF0, &D_A5000_8017ABF8, &D_A5000_8017AC08, &D_A5000_8017AC00,
    &D_A5000_8017AC10, &D_A5000_8017AC18, &D_A5000_8017AC28, &D_A5000_8017AC20,
    &D_A5000_8017AC30, &D_A5000_8017AC38, &D_A5000_8017AC48, &D_A5000_8017AC40,
};

static SVECTOR* D_A5000_8017AC90[] = {
    &D_A5000_8017C97C[0],
    &D_A5000_8017C97C[1],
    &D_A5000_8017C97C[3],
    &D_A5000_8017C97C[2],
    &D_A5000_8017C97C[4],
    &D_A5000_8017C97C[5],
    &D_A5000_8017C97C[7],
    &D_A5000_8017C97C[6],
    &D_A5000_8017C97C[8],
    &D_A5000_8017C97C[9],
    &D_A5000_8017C97C[11],
    &D_A5000_8017C97C[10],
    &D_A5000_8017C97C[12],
    &D_A5000_8017C97C[13],
    &D_A5000_8017C97C[15],
    &D_A5000_8017C97C[14],
    NULL,
    NULL,
};

static VECTOR D_A5000_8017ACD8 = {0, 0, 640, 0};

static u16* g_WeaponCluts[] = {
    D_A5000_8017A8A4,
    D_A5000_8017A8A4,
};

#include "shared.h"

void EntityWeaponAttack(Entity* self) {
    s32 anim1;
    s32 anim2;
    s32 attackButton;

    anim1 = 0;
    anim2 = 0;
    if (g_HandId) {
        attackButton = PAD_CIRCLE;
    } else {
        attackButton = PAD_SQUARE;
    }
    if (!(attackButton & g_Player.padPressed) && (self->step < 3)) {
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
        self->ext.timer.t = 0x80;
        self->flags = FLAG_POS_CAMERA_LOCKED;
        self->animCurFrame = 0x3E;
    }
    if ((PLAYER.step == Player_Crouch) && (PLAYER.step_s != 2)) {
        anim2++;
    }
    if (self->step == 1 || self->step == 2) {
        if (self->ext.shield.unk84 == 0) {
            if (self->hitFlags == 3) {
                g_api.AddHearts(1);
                self->hitFlags = 0;
                self->ext.shield.unk84 = 0x20;
            }
        }
    }
    if (self->ext.shield.unk84 != 0) {
        self->ext.shield.unk84--;
    }
    switch (self->step) {
    case 0:
        SetSpriteBank1(g_Animset);
        if (g_HandId != 0) {
            self->animSet = ANIMSET_OVL(0x12);
            self->palette = PAL_UNK_128;
            self->unk5A = 0x66;
        } else {
            self->animSet = ANIMSET_OVL(0x10);
            self->palette = PAL_UNK_110;
            self->unk5A = 0x64;
        }
        self->flags = FLAG_POS_PLAYER_LOCKED | FLAG_UNK_20000;
        self->zPriority = PLAYER.zPriority - 2;
        g_Player.unk48 = 1;
        SetWeaponProperties(self, 0);
        self->step++;
        /* fallthrough */
    case 1:
        self->ext.shield.anim = anim2 + 10;
        if (self->poseTimer < 0) {
            self->step++;
        }
        break;
    case 2:
        switch (PLAYER.ext.player.anim) {
        case 9:
        case 10:
        case 11:
            anim1++;
            /* fallthrough */
        case 7:
            anim1++;
            /* fallthrough */
        case 8:
            anim1++;
            /* fallthrough */
        case 12:
            anim1++;
            /* fallthrough */
        case 13:
            anim1++;
            /* fallthrough */
        case 24:
        case 25:
            anim1++;
            /* fallthrough */
        case 14:
        case 15:
            anim1++;
            /* fallthrough */
        case 26:
            anim1 += 2;
            self->pose = PLAYER.pose;
            break;
        default:
            self->pose = 0;
            anim1 += anim2;
            break;
        }
        self->ext.shield.anim = anim1;
        self->poseTimer = 2;
        break;
    case 3:
        g_Player.unk48 = 0;
        self->ext.shield.anim = anim2 + 12;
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
        self->rotate += ROT(11.25);
        if (--self->ext.timer.t < 0x10) {
            self->drawFlags |= ENTITY_BLINK;
        }
        if (--self->ext.timer.t == 0) {
            DestroyEntity(self);
            return;
        }
        break;
    }
    if (self->step != 4) {
        g_api.PlayAnimation(D_A5000_8017AAD8[0], D_A5000_8017AB20);
    }
    self->drawFlags = PLAYER.drawFlags;
    self->scaleY = PLAYER.scaleY;
    self->rotPivotY = PLAYER.rotPivotY;
}

s32 func_ptr_80170004(Entity* self) {}

void func_ptr_80170008(Entity* self) {}

void func_ptr_8017000C(Entity* self) {}

s32 func_ptr_80170010(Entity* self) {}

s32 func_ptr_80170014(Entity* self) {}

int GetWeaponId(void) { return 23; }

void EntityWeaponShieldSpell(Entity* self) {
    s16 back;
    s16 front;
    s16 top;
    s16 bottom;

    Entity* unusedEnt;
    Primitive* prim;
    Primitive* prevPrim;
    Primitive* nextPrim;
    s32 i;
    s16 selfY;
    s16 baseCoord; // used for multiple stuff. Sometimes selfX, but not always

    s16 angle;

    switch (self->step) {
    case 0:
        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, 18);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        SetSpriteBank1(g_Animset);
        if (g_HandId != 0) {
            self->animSet = ANIMSET_OVL(0x12);
            self->palette = PAL_UNK_128;
            self->ext.shield.childPalette = 0x129;
            self->unk5A = 0x66;
            self->ext.shield.unk7C = 0;
            self->ext.shield.unk7D = 0x80;
        } else {
            self->animSet = ANIMSET_OVL(0x10);
            self->palette = PAL_UNK_110;
            self->ext.shield.childPalette = PAL_UNK_111;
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

        self->scaleX = self->scaleY = 0;
        prim = &g_PrimBuf[self->primIndex];
        prim->clut = PAL_UNK_19F;
        prim->tpage = 0x19;

        prim->u0 = prim->u2 = 0x80;
        prim->u1 = prim->u3 = 0x80 + 0x4F;
        prim->v0 = prim->v1 = self->ext.shield.unk7C + 0;
        prim->v2 = prim->v3 = self->ext.shield.unk7C + 0x4F;

        self->ext.shield.unk82 = 0;
        prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 = prim->b1 =
            prim->r2 = prim->g2 = prim->b2 = prim->r3 = prim->g3 = prim->b3 =
                0x80;
        prim->priority = self->zPriority - 10;
        prim->drawMode =
            DRAW_UNK_40 | DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;
        prim = prim->next;
        prim->clut = self->ext.shield.childPalette;
        prim->tpage = 0x19;
        prim->u0 = prim->u1 = 0;
        prim->u2 = prim->u3 = 0x7F;
        prim->v3 = prim->v1 = self->ext.shield.unk7D + 0x38;
        prim->v2 = prim->v0 = self->ext.shield.unk7D + 0x7F;
        prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 = prim->b1 =
            prim->r2 = prim->g2 = prim->b2 = prim->r3 = prim->g3 = prim->b3 =
                0x80;
        prim->priority = 0x1B8;
        prim->drawMode = DRAW_HIDE;
        for (i = 0; i < 16; i++) {
            prevPrim = prim;
            prim = prim->next;
            nextPrim = prim->next;
            *prim = *prevPrim;
            prim->next = nextPrim;
            prim->u1 = prim->u0 = i * 96 / 12;
            prim->u2 = prim->u3 = (i + 1) * 96 / 12 - 1;
            prim->clut = PAL_FILL_WHITE;
            prim->priority = 0x1BA;
            prim->drawMode |=
                (DRAW_TPAGE2 + DRAW_TPAGE + DRAW_COLORS + DRAW_TRANSP);
        }
        self->ext.shield.unk8A = 0x80;
        self->ext.shield.unk90 = 0x100;
        self->ext.shield.unk92 = self->ext.shield.unk94 = 0;
        self->ext.shield.unk84 = self->ext.shield.unk86 = 0;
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

        self->ext.shield.unk82 = self->scaleX * 0x28 / 256;
        if (self->scaleX >= 0x100) {
            self->ext.shield.unk82 = 0x28;
            self->scaleY = self->scaleX = 0x100;
            self->ext.shield.unk80 = 8;
            self->step++;
        }
        break;
    case 2:
        if (--self->ext.shield.unk80 == 0) {
            self->ext.shield.unk80 = 0x10;
            self->step++;
        }
        break;
    case 3:
        prim = &g_PrimBuf[self->primIndex];
        if (!(self->ext.shield.unk80 & 1)) {
            prim->priority = 0x1B8;
        } else {
            prim->priority = self->zPriority - 2;
        }
        self->scaleX -= 0x10;
        if (self->scaleX <= 0) {
            self->scaleX = 0;
        }
        self->scaleY = self->scaleX;
        if (--self->ext.shield.unk80 == 0) {
            self->animCurFrame = 0;
            prim = prim->next;
            prim->drawMode &= ~DRAW_HIDE;
            prim = prim->next;
            for (i = 0; i < 16; i++) {
                prim->drawMode &= ~DRAW_HIDE;
                prim = prim->next;
            }
            self->ext.shield.unk80 = 0;
            g_api.PlaySfx(SFX_TRANSFORM_3X);
            self->step++;
        }
        break;
    case 4:
        self->ext.shield.unk82 += 8;
        self->scaleX += 12;
        if (self->scaleX >= 0x100) {
            self->scaleX = 0x100;
        }
        self->ext.shield.unk84 = self->scaleX * 36 / 256;
        self->ext.shield.unk86 = self->scaleX * 64 / 256;
        prim = &g_PrimBuf[self->primIndex];
        if (prim->b3 > 8) {
            prim->b3 -= 4;
        }
        prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 = prim->b1 =
            prim->r2 = prim->g2 = prim->b2 = prim->r3 = prim->g3 = prim->b3;
        if (self->scaleX == 0x100) {
            prim->b3 = 6;
            prim = &g_PrimBuf[self->primIndex];
            prim->drawMode |= DRAW_HIDE;
            prim->b3 = 4;
            prim = prim->next;
            prim->drawMode &= ~DRAW_HIDE;
            // Weapon function 10, func_ptr_80170028
            unusedEnt = g_api.CreateEntFactoryFromEntity(
                self, ((g_HandId + 1) << 0xE) + 94, 0);
            self->step++;
        }
        self->ext.shield.unk80++;
        break;
    case 5:
        self->ext.shield.unk90 -= 10;
        if (self->ext.shield.unk90 < 0) {
            self->ext.shield.unk90 = 0;
            self->step++;
            self->ext.shield.unk80 = 0;
        }
        break;
    case 6:
        if (self->ext.shield.unk80 == 0x30) {
            // Weapon function #9, func_ptr_80170024
            unusedEnt = g_api.CreateEntFactoryFromEntity(
                self, ((g_HandId + 1) << 0xE) + 90, 0);
            // Blueprint 55 has child 39, EntityPlayerPinkEffect
            unusedEnt =
                g_api.CreateEntFactoryFromEntity(self, FACTORY(55, 9), 0);
        }
        if (++self->ext.shield.unk80 == 0x70) {
            // Blueprint 55 has child 39, EntityPlayerPinkEffect
            unusedEnt =
                g_api.CreateEntFactoryFromEntity(self, FACTORY(55, 10), 0);
            self->step++;
        }
        break;
    case 7:
        self->ext.shield.unk90 += 6;
        if (self->ext.shield.unk90 > 0x130) {
            prim = g_PrimBuf[self->primIndex].next;
            prim->drawMode |= DRAW_HIDE;
            self->step++;
        }
        break;
    case 8:
        self->ext.shield.unk90 -= 10;
        self->ext.shield.unk92 += 3;
        self->ext.shield.unk94 += 3;
        if (self->ext.shield.unk90 < 0) {
            g_unkGraphicsStruct.unk28 = 0;
            DestroyEntity(self);
            return;
        }
        break;
    }
    baseCoord = self->posX.i.hi;
    selfY = self->posY.i.hi;
    prim = &g_PrimBuf[self->primIndex];
    if (prim->b3 > 8) {
        if (g_Timer & 1) {
            prim->drawMode |= DRAW_HIDE;
        } else {
            prim->drawMode &= ~DRAW_HIDE;
        }
    }
    prim->x0 = prim->x2 = baseCoord - self->ext.shield.unk82;
    prim->x1 = prim->x3 = (baseCoord + self->ext.shield.unk82) - 1;
    prim->y0 = prim->y1 = selfY - self->ext.shield.unk82;
    prim->y2 = prim->y3 = (selfY + self->ext.shield.unk82) - 1;
    prim = prim->next;
    top = prim->y0 = prim->y1 = selfY - self->ext.shield.unk86;
    bottom = prim->y2 = prim->y3 = (selfY + self->ext.shield.unk86) - 1;
    if (!self->facingLeft) {
        back = prim->x0 = prim->x2 = baseCoord - self->ext.shield.unk84;
        front = prim->x1 = prim->x3 = (baseCoord + self->ext.shield.unk84) - 1;
    } else {
        front = prim->x1 = prim->x3 = baseCoord - self->ext.shield.unk84;
        back = prim->x0 = prim->x2 = (baseCoord + self->ext.shield.unk84) - 1;
    }

    front++;
    bottom++;
    prim = prim->next;
    for (i = 0; i < 16; i++) {
        angle = D_A5000_8017AB70[i];
        baseCoord = (rsin(angle) >> 5) * self->ext.shield.unk92 / 256;
        prim->x0 = back + baseCoord;
        prim->x1 = (front + baseCoord) - 1;
        angle = D_A5000_8017AB70[(i + 1) % 16];
        baseCoord = (rsin(angle) >> 5) * self->ext.shield.unk92 / 256;
        prim->x2 = back + baseCoord;
        prim->x3 = (front + baseCoord) - 1;
        angle = D_A5000_8017AB70[(i + 6) % 16];
        baseCoord = (rsin(angle) >> 5) * self->ext.shield.unk94 / 256;
        prim->y0 = top + (((bottom - top) * i) / 16) - baseCoord;
        prim->y2 = top + (((bottom - top) * (i + 1)) / 16) - baseCoord;
        angle = D_A5000_8017AB70[(i + 1) % 16];
        baseCoord = (rsin(angle) >> 5) * self->ext.shield.unk94 / 256;
        prim->y1 = top + ((i * (bottom - top)) / 16) - baseCoord;
        prim->y3 = top + (((bottom - top) * (i + 1)) / 16) - baseCoord;

        angle = D_A5000_8017AB70[i];
        prim->b0 = prim->b1 =
            ((rsin(angle) + 0x1000) >> 6) * self->ext.shield.unk90 / 256;
        angle = D_A5000_8017AB70[(i + 1) % 16];
        prim->b2 = prim->b3 =
            ((rsin(angle) + 0x1000) >> 6) * self->ext.shield.unk90 / 256;
        prim->r0 = prim->g0 = prim->r1 = prim->g1 = prim->r2 = prim->g2 =
            prim->r3 = prim->g3 = 0;
        D_A5000_8017AB70[i] += self->ext.shield.unk8A;
        prim = prim->next;
    }
}

void func_ptr_80170024(Entity* self) {
    s32 unused1;
    s32 unusedFlag;
    SVECTOR rotation_axis;
    VECTOR transfer_vector;
    MATRIX m2;
    MATRIX m1;
    VECTOR rotTransOutput;

    Primitive* prim;
    s32 i;
    u16 clut;
    SVECTOR* arrayVec;
    SVECTOR** vecs;
    u16 uvOffset;
    s32 rotTransResult;

    if (g_HandId != 0) {
        clut = 0x12B;
        uvOffset = 0x80;
    } else {
        clut = 0x113;
        uvOffset = 0;
    }
    switch (self->step) {
    case 0:
        self->primIndex = g_api.AllocPrimitives(PRIM_GT4, 4);
        if (self->primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        self->flags |= FLAG_KEEP_ALIVE_OFFCAMERA | FLAG_HAS_PRIMS;
        self->ext.heraldSwirl.unk82 = 0;
        self->ext.timer.t = 0;
        self->ext.heraldSwirl.unk7E = 0;
        self->ext.heraldSwirl.unk9A = 0x140;
        self->posY.i.hi += 0x48;
        self->velocityY = FIX(-7.0 / 8);
        prim = &g_PrimBuf[self->primIndex];
        for (i = 0; prim != NULL; i++, prim = prim->next) {
            prim->tpage = 0x19;
            prim->clut = clut;
            prim->u0 = D_A5000_8017ABB0[i * 8];
            prim->v0 = D_A5000_8017ABB0[i * 8 + 1] + uvOffset;
            prim->u1 = D_A5000_8017ABB0[i * 8 + 2];
            prim->v1 = D_A5000_8017ABB0[i * 8 + 3] + uvOffset;
            prim->u2 = D_A5000_8017ABB0[i * 8 + 4];
            prim->v2 = D_A5000_8017ABB0[i * 8 + 5] + uvOffset;
            prim->u3 = D_A5000_8017ABB0[i * 8 + 6];
            prim->v3 = D_A5000_8017ABB0[i * 8 + 7] + uvOffset;
            prim->priority = 0;
            prim->drawMode =
                DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;
        }
        rotation_axis.vx = 0x80;
        rotation_axis.vy = 0;
        rotation_axis.vz = 0xC0;
        self->ext.heraldSwirl.unk9C = 0;
        RotMatrix(&rotation_axis, &m1);
        TransMatrix(&m1, &D_A5000_8017ACD8);
        SetRotMatrix(&m1);
        SetTransMatrix(&m1);
        for (i = 0; i < 16; i++) {
            RotTrans(D_A5000_8017AC50[i], &rotTransOutput, &unusedFlag);
            arrayVec = D_A5000_8017AC90[i];
            arrayVec->vx = rotTransOutput.vx;
            arrayVec->vy = rotTransOutput.vy - 0x18;
            arrayVec->vz = rotTransOutput.vz - D_A5000_8017ACD8.vz;
        }
        self->step++;
        break;

    case 1:
        if (self->posY.i.hi < 0x10) {
            DestroyEntity(self);
            return;
        }
        self->posY.val += self->velocityY;
        self->ext.heraldSwirl.unk9C += 10;
        if (self->ext.heraldSwirl.unk9C >= 0xF8) {
            self->ext.heraldSwirl.unk80 = 0x20;
            self->step++;
        }
        break;

    case 2:
        self->posY.val += self->velocityY;
        if (--self->ext.heraldSwirl.unk80 == 0) {
            self->step++;
        }
        break;
    case 3:
        self->posY.val += self->velocityY;
        self->ext.heraldSwirl.unk9C -= 10;
        if (self->ext.heraldSwirl.unk9C < 9) {
            DestroyEntity(self);
            return;
        }
        break;
    }
    self->ext.heraldSwirl.unk7E += 0x40;
    rotation_axis.vx = 0;
    rotation_axis.vy = self->ext.heraldSwirl.unk7E;
    rotation_axis.vz = 0;
    transfer_vector.vz = self->ext.heraldSwirl.unk9A;
    transfer_vector.vx = 0;
    transfer_vector.vy = 0;
    SetGeomScreen(0x200);
    SetGeomOffset(self->posX.i.hi, self->posY.i.hi);
    RotMatrix(&rotation_axis, &m2);
    TransMatrix(&m2, &transfer_vector);
    SetRotMatrix(&m2);
    SetTransMatrix(&m2);
    vecs = &D_A5000_8017AC90[0];
    prim = &g_PrimBuf[self->primIndex];
    for (i = 0; i < 4; i++, prim = prim->next, vecs += 4) {
        rotTransResult = RotTransPers4(
            vecs[0], vecs[1], vecs[2], vecs[3], &prim->x0, &prim->x1, &prim->x3,
            &prim->x2, &unused1, &unusedFlag);
        prim->drawMode |= DRAW_HIDE;
        if (0 < rotTransResult && rotTransResult <= 0x1BE) {
            prim->r0 = prim->g0 = prim->b0 = prim->r1 = prim->g1 = prim->b1 =
                prim->r2 = prim->g2 = prim->b2 = prim->r3 = prim->g3 =
                    prim->b3 = self->ext.heraldSwirl.unk9C;
            prim->priority = 0x1BC;
            prim->drawMode &= ~DRAW_HIDE;
            prim->type = PRIM_GT4;
        }
    }
}

void func_ptr_80170028(Entity* self) {

    switch (self->step) {
    case 0:
        self->palette = self->ext.weapon.parent->palette;
        self->unk5A = self->ext.weapon.parent->unk5A;
        self->anim = D_A5000_8017AB58;
        self->flags |= (FLAG_KEEP_ALIVE_OFFCAMERA | FLAG_UNK_100000);
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;

        self->scaleX = self->scaleY = 0;
        self->posY.i.hi += 40;
        self->velocityY = FIX(-1.5);
        self->ext.weapon.unk7E = 0;
        // Note: This is a weird use of the lifetime, it's not a lifetime! It's
        // just caching the initial X position.
        self->ext.weapon.lifetime = self->posX.i.hi;
        self->pose = rand() % 5;
        self->poseTimer = 2;
        self->ext.weapon.unk7E = 0x400;
        self->ext.weapon.angle = (self->params & 0xFF) * 4;
        self->step++;
        return;
    case 1:
        // Actually, looks like it's using unk80 as the life timer.
        if (--self->ext.weapon.angle == 0) {
            self->animSet = self->ext.weapon.parent->animSet;
            self->ext.weapon.angle = 0x40;
            self->step++;
        }
        return;
    case 2:
        if (--self->ext.weapon.angle == 0) {
            DestroyEntity(self);
            return;
        }
        self->posY.val += self->velocityY;
        self->ext.weapon.unk7E = (self->ext.weapon.unk7E + 0x80) & 0xFFF;
        self->posX.i.hi = self->ext.weapon.lifetime +
                          ((rcos(self->ext.weapon.unk7E) * 2) >> 8);
        if (self->ext.weapon.unk7E < 0x800) {
            self->zPriority = 0x1B4;
        } else {
            self->zPriority = 0x1BC;
        }
        self->scaleX = self->scaleY =
            -(rsin(self->ext.weapon.unk7E) >> 5) + 0xC0;
        break;
    }
}
void WeaponUnused2C(void) {}

void WeaponUnused30(void) {}

void WeaponUnused34(void) {}

void WeaponUnused38(void) {}

void WeaponUnused3C(void) {}

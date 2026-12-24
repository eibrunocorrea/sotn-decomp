// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rbo2.h"
#include "sfx.h"

s16 _LimitAngleChange(s16 delta, s16 base, s16 target);

typedef struct {
    s16 eArrayOffset;
    s16 eArrayParentOffset;
    u16 length;
    u16 animCurFrame;
    u16 zOffset;
    u16 rotate;
} unkStr_092650E0;

typedef struct {
    u16 animSet;
    u16 unk5A;
    u16 palette;
    u16 blendMode;
    AnimateEntityFrame* anim;
} EInitUnk22;

extern EInit g_EInitDeath2;
extern EInit D_us_801804E8;

static s32 D_us_80180784 = 0;
static s32 D_us_80180788 = 0;

static unkStr_092650E0 D_us_8018078C[] = {
    {1, 0, 0xFFE8, 1, 1, 0xFF00},   {3, 1, 24, 7, 2, 0x0000},
    {4, 3, 18, 8, 3, 0x0000},       {5, 4, 0, 10, 4, 0x0000},
    {6, 1, 24, 11, 0xFFFF, 0x0000}, {7, 6, 18, 12, 0xFFFE, 0x0000},
    {8, 7, 0, 14, 0xFFFD, 0x0000},  {9, 0, 26, 3, 1, 0x0000},
    {10, 9, 18, 4, 2, 0x0000},      {11, 10, 12, 5, 3, 0x0000},
    {12, 11, 0, 6, 4, 0x0000},      {0, 0, 0, 0, 0, 0x0000},
};

// entity offsets from the current entity, zero terminated
static s16 D_us_8018081C[] = {1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0};
static s16 D_us_80180834[] = {1, 3, 4, 6, 7, 5, 8, 0};
static s16 D_us_80180844[] = {1, 3, 4, 6, 7, 5, 8, 9, 10, 11, 12, 0};

// target angles for each part and keyframe tables {duration, angles}
static s16 D_us_8018085C[] = {-0x100, -0x100, 0x180, 0x180, 0x200, 0x180,
                              0x200,  0x100,  0x180, 0x200, 0x380, 0x0};
static s16 D_us_80180874[] = {-0x140, 0x100, 0x100, 0x1C0, 0x240, 0x180,
                              0x300,  0x140, 0x1C0, 0x240, 0x3C0, 0x0};
static s16 D_us_8018088C[] = {0x0,   -0x100, 0x180, 0x0,   0x240, 0x200,
                              0x300, -0x40,  0x100, 0x180, 0x240, 0x0};
static unkStr_801CDD80 D_us_801808A4[] = {
    {32, D_us_8018085C}, {64, D_us_80180874}, {48, D_us_8018088C}, {0, NULL}};
static s16 D_us_801808C4[] = {
    -0x80, -0x40, 0x200, -0x80, 0x180, 0x200, 0x300, 0x0};
static s16 D_us_801808D4[] = {
    0x20, -0x140, 0x100, 0x80, 0x2C0, 0x240, 0x380, 0x0};
static unkStr_801CDD80 D_us_801808E4[] = {
    {16, D_us_8018088C},
    {24, D_us_801808C4},
    {16, D_us_8018088C},
    {64, D_us_801808D4},
    {0, NULL}};
static s16 D_us_8018090C[] = {
    0x100, 0x400, 0x680, 0x480, 0x700, 0x700, 0x900, 0x0};
static s16 D_us_8018091C[] = {
    0x180, 0x600, 0x700, 0x780, 0x880, 0x740, 0x980, 0x0};
static s16 D_us_8018092C[] = {
    -0x180, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x0};
static s16 D_us_8018093C[] = {
    -0x300, 0x100, 0x180, 0x180, 0x200, 0x180, 0x200, 0x0};
static s16 D_us_8018094C[] = {
    -0x2C0, 0x120, 0x1C0, 0x1C0, 0x280, 0x180, 0x200, 0x0};
static unkStr_801CDD80 D_us_8018095C[] = {
    {32, D_us_8018090C},
    {32, D_us_8018091C},
    {4, D_us_8018092C},
    {2, D_us_8018093C},
    {32, D_us_8018094C},
    {64, D_us_8018088C},
    {0, NULL}};
static s16 D_us_80180994[] = {
    0x100, 0x600, 0x800, -0x80, 0x380, 0x800, 0x400, 0x0};
static s16 D_us_801809A4[] = {
    0x200, 0x680, 0x900, 0xC0, 0x380, 0xA80, 0x400, 0x0};
static s16 D_us_801809B4[] = {
    -0x180, 0x300, 0x480, -0x200, 0x200, 0x400, 0x400, 0x0};
static s16 D_us_801809C4[] = {
    -0x1C0, 0x380, 0x4C0, -0x180, 0x240, 0x480, 0x400, 0x0};
static s16 D_us_801809D4[] = {
    -0x80, -0x100, 0x200, 0x40, 0x180, 0x280, 0x200, 0x0};
static unkStr_801CDD80 D_us_801809E4[] = {
    {32, D_us_80180994}, {24, D_us_801809A4}, {4, D_us_801809B4},
    {32, D_us_801809C4}, {64, D_us_801809D4}, {0, NULL}};
static s16 D_us_80180A14[] = {
    -0x180, -0x100, 0x100, -0x180, 0x200, 0x180, 0x280, 0x0};
static s16 D_us_80180A24[] = {
    -0x1C0, -0x100, 0x140, -0x180, 0x1C0, 0x180, 0x280, 0x0};
static unkStr_801CDD80 D_us_80180A34[] = {
    {6, D_us_80180A14}, {8, D_us_80180A24}, {16, D_us_8018088C}, {0, NULL}};
static s16 D_us_80180A54[] = {
    0x180, -0x100, 0x80, 0x0, 0x0, 0xC0, 0x0, 0x0, -0x40, -0x80, -0x80, 0x0};
static s16 D_us_80180A6C[] = {0x200, -0x100, -0x100, -0x80, -0x80,  -0x100,
                              -0x80, 0x0,    -0x40,  -0x80, -0x100, 0x0};
static unkStr_801CDD80 D_us_80180A84[] = {
    {6, D_us_80180A54}, {64, D_us_80180A6C}, {0, NULL}};

static s16 D_us_80180A9C[] = {9, 10, 11, 12, 0, 0};
static s16 D_us_80180AA8[] = {0x100, 0x120, 0x20, -0xC0};
static s16 D_us_80180AB0[] = {-0x80, 0x0, 0x180, 0x300};
static unkStr_801CDD80 D_us_80180AB8[] = {
    {64, D_us_80180AA8}, {64, D_us_80180AB0}, {0, NULL}};

// unreferenced animation
static u8 D_us_80180AD0[] = {
    0x03, 0x01, 0x03, 0x02, 0x03, 0x03, 0x03, 0x04, 0x03, 0x05,
    0x03, 0x06, 0x03, 0x07, 0x03, 0x08, 0x03, 0x09, 0x03, 0x0A,
    0x03, 0x0B, 0x03, 0x0C, 0x03, 0x0D, 0xFF, 0x00};
static AnimateEntityFrame D_us_80180AEC[] = {
    {3, 1}, {3, 2}, {3, 3},  {3, 4},  {3, 5},  {3, 6},  {3, 7},
    {3, 8}, {3, 9}, {3, 10}, {3, 11}, {3, 12}, {3, 13}, {0xFF, 0}};
// unreferenced animation
static u8 D_us_80180B08[] = {
    0x02, 0x01, 0x02, 0x02, 0x02, 0x03, 0x02, 0x04, 0x02, 0x05,
    0x02, 0x06, 0x02, 0x07, 0x02, 0x08, 0x02, 0x09, 0x02, 0x0A,
    0x02, 0x0B, 0x02, 0x0C, 0x02, 0x0D, 0xFF, 0x00};
static AnimateEntityFrame D_us_80180B24[] = {
    {2, 1}, {2, 2},  {2, 3},  {2, 4},  {2, 5},  {2, 6},  {2, 7},   {2, 8},
    {2, 9}, {2, 10}, {2, 11}, {2, 12}, {2, 13}, {2, 14}, {0xFF, 0}};
static EInitUnk22 D_us_80180B44[] = {
    {ANIMSET_OVL(6), 0x0058, 4, BLEND_ADD | BLEND_TRANSP, D_us_80180B24},
    {ANIMSET_OVL(5), 0x0059, 8, BLEND_ADD | BLEND_TRANSP, D_us_80180AEC},
};

s32 g_BossMgrState = 0;

void func_801CE1E8(s32 step);
void func_801CDF1C(s16* entIndices, unkStr_801CDD80* arg1, s32 arg2);
void polarPlacePartsWithAngvel(s16* entOffsets);
void polarPlacePartsList(s16* offsets);

void func_us_8019DA04(Entity* self) {
    Entity* entity;
    s16* offsets;
    unkStr_092650E0* parts;
    Entity* part;
    s32 i;
    s32 posX;
    s32 angle;
    s32 posY;
    s32 facingLeft;
    s32 index;
    s16 newAngle;
    s32 pad[10];

    if ((self->flags & FLAG_DEAD) && self->step != 6) {
        func_801CE1E8(6);
    }
    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitDeath2);
        self->animCurFrame = 2;
        self->hitboxHeight = 12;
        self->facingLeft = (GetSideToPlayer() & 1) ^ 1;
        for (parts = D_us_8018078C, part = self, i = 0; parts->eArrayOffset;
             parts++, i++) {
            entity = self + parts->eArrayOffset;
            CreateEntityFromCurrentEntity(E_ID(UNK_1C), entity);
            entity->ext.GH_Props.length = parts->length;
            entity->ext.GH_Props.parent = self + parts->eArrayParentOffset;
            entity->ext.GH_Props.unkAC = parts->rotate;
            entity->params = i;
            entity->zPriority = self->zPriority + parts->zOffset;
            entity->parent = self;
            entity->nextPart = part;
            part = entity;
        }
        self->parent = NULL;
        self->nextPart = part;
        polarPlacePartsList(D_us_8018081C);
        self->ext.skullLord.unk84 = ROT(45);
        func_801CE1E8(1);
        // fallthrough
    case 1:
        offsets = D_us_80180844;
        func_801CDF1C(offsets, D_us_801808A4, 0);
        polarPlacePartsWithAngvel(offsets);
        if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
            func_801CE1E8(2);
        }
        break;
    case 2:
        if (!self->step_s) {
            self->ext.GH_Props.timer = ((Random() & 3) << 5) + 0x40;
            self->step_s++;
        }
        MoveEntity();
        facingLeft = (GetSideToPlayer() & 1) ^ 1;
        if (self->facingLeft != facingLeft) {
            if (self->facingLeft) {
                self->posX.i.hi += 12;
            } else {
                self->posX.i.hi -= 12;
            }
            self->facingLeft = facingLeft;
        }
        entity = &PLAYER;
        angle = self->ext.skullLord.unk84;
        posX = entity->posX.i.hi + ((rcos(angle) * 96) >> 12);
        posY = entity->posY.i.hi - ((rsin(angle) * 96) >> 12);
        posX -= self->posX.i.hi;
        posY -= self->posY.i.hi;
        angle = ratan2(posY, posX);
        newAngle =
            _LimitAngleChange(ROT(4.21875), self->ext.skullLord.unk82, angle);
        self->velocityX = (rcos(newAngle) << 16) >> 12;
        self->velocityY = (rsin(newAngle) << 16) >> 12;
        self->ext.skullLord.unk82 = newAngle;
        posX = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
        if (posX > 0x180) {
            self->ext.skullLord.unk84 = ROT(135);
        }
        if (posX < 0x80) {
            self->ext.skullLord.unk84 = ROT(45);
        }
        offsets = D_us_80180834;
        func_801CDF1C(offsets, D_us_801808E4, 0);
        polarPlacePartsWithAngvel(offsets);
        offsets = D_us_80180A9C;
        func_801CDF1C(offsets, D_us_80180AB8, 1);
        polarPlacePartsWithAngvel(offsets);
        polarPlacePartsList(D_us_8018081C);
        if (!self->ext.GH_Props.timer) {
            facingLeft = (GetSideToPlayer() & 1) ^ 1;
            if (facingLeft == self->facingLeft && GetDistanceToPlayerX() > 80) {
                func_801CE1E8(4);
            } else {
                func_801CE1E8(3);
            }
        } else {
            self->ext.GH_Props.timer--;
            if (self->hitFlags & 3) {
                func_801CE1E8(5);
            }
        }
        break;
    case 3:
        if (!self->step_s) {
            self->velocityX = 0;
            self->velocityY = 0;
            self->step_s++;
        }
        MoveEntity();
        self->velocityY -= self->velocityY / 16;
        offsets = D_us_80180834;
        func_801CDF1C(offsets, D_us_8018095C, 0);
        polarPlacePartsWithAngvel(offsets);
        offsets = D_us_80180A9C;
        func_801CDF1C(offsets, D_us_80180AB8, 1);
        polarPlacePartsWithAngvel(offsets);
        polarPlacePartsList(D_us_8018081C);
        index = self->ext.GH_Props.unkB0[0];
        if (index >= 2 && index < 5) {
            D_us_80180788 = 1;
        } else {
            D_us_80180788 = 0;
        }
        if (!self->ext.GH_Props.unkB4[0] && self->ext.GH_Props.unkB0[0] == 2) {
            self->velocityY = FIX(4);
            PlaySfxPositional(SFX_BONE_SWORD_SWISH_A);
        }
        if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
            func_801CE1E8(2);
        }
        break;
    case 4:
        switch (self->step_s) {
        case 0:
            offsets = D_us_80180834;
            func_801CDF1C(offsets, D_us_801809E4, 0);
            polarPlacePartsWithAngvel(offsets);
            if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
                self->step_s++;
            }
            if (!self->ext.GH_Props.unkB4[0] &&
                self->ext.GH_Props.unkB0[0] == 3) {
                D_us_80180784 = 1;
            }
            break;
        case 1:
            if (!D_us_80180784) {
                func_801CE1E8(2);
            }
            break;
        }
        offsets = D_us_80180A9C;
        func_801CDF1C(offsets, D_us_80180AB8, 1);
        polarPlacePartsWithAngvel(offsets);
        polarPlacePartsList(D_us_8018081C);
        break;
    case 5:
        if (!self->step_s) {
            if (GetSideToPlayer() & 1) {
                self->velocityX = FIX(2);
            } else {
                self->velocityX = FIX(-2);
            }
            self->velocityY = 0;
            self->step_s++;
        }
        MoveEntity();
        self->velocityX -= self->velocityX >> 4;
        offsets = D_us_80180834;
        func_801CDF1C(offsets, D_us_80180A34, 0);
        polarPlacePartsWithAngvel(offsets);
        polarPlacePartsList(D_us_8018081C);
        if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
            func_801CE1E8(2);
            facingLeft = (GetSideToPlayer() & 1) ^ 1;
            if (facingLeft == self->facingLeft && GetDistanceToPlayerX() > 80) {
                func_801CE1E8(4);
            } else {
                func_801CE1E8(3);
            }
        }
        break;
    case 6:
        switch (self->step_s) {
        case 0:
            g_BossMgrState |= 0x10;
            self->hitboxState = 0;
            if (GetSideToPlayer() & 1) {
                self->velocityX = FIX(2);
            } else {
                self->velocityX = FIX(-2);
            }
            self->velocityY = 0;
            self->step_s++;
            // fallthrough
        case 1:
            MoveEntity();
            self->velocityX -= self->velocityX >> 4;
            offsets = D_us_80180834;
            func_801CDF1C(offsets, D_us_80180A34, 0);
            polarPlacePartsWithAngvel(offsets);
            polarPlacePartsList(D_us_8018081C);
            if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
                self->step_s++;
            }
            break;
        case 2:
            offsets = D_us_80180844;
            func_801CDF1C(offsets, D_us_80180A84, 0);
            polarPlacePartsWithAngvel(offsets);
            if (!self->ext.GH_Props.unkB4[0] && !self->ext.GH_Props.unkB0[0]) {
                self->ext.GH_Props.timer = 0x40;
                g_BossMgrState |= 0x20;
                self->velocityX = 0;
                self->step_s++;
            }
            break;
        case 3:
            if (!--self->ext.GH_Props.timer) {
                self->step_s++;
                self->ext.GH_Props.timer = 0x80;
                g_api.PlaySfx(SFX_BOSS_LARGE_FLAMES);
            }
            break;
        case 4:
            entity = AllocEntity(&g_Entities[64], &g_Entities[256]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1F), self, entity);
                entity->params = 1;
                entity->posY.i.hi = 0xF0;
                entity->posX.i.hi += (rand() & 0x1F) - 0x10;
                entity->zPriority =
                    self->zPriority + 8 - (self->ext.GH_Props.timer >> 4);
            }
            if (!--self->ext.GH_Props.timer) {
                self->animCurFrame = 0;
                self->hitboxState = 0;
                g_BossMgrState |= 0x40;
                self->step_s++;
            }
            break;
        case 5:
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
    offsets = D_us_8018081C;
    while (*offsets) {
        entity = self + *offsets;
        entity->facingLeft = self->facingLeft;
        entity->ext.GH_Props.unkA8 = 0;
        offsets++;
    }
    posX = self->posX.i.hi + g_Tilemap.scrollX.i.hi;
    posY = self->posY.i.hi + g_Tilemap.scrollY.i.hi;
    if (self->velocityX < 0) {
        if (posX < 0x20) {
            self->posX.i.hi = 0x20 - g_Tilemap.scrollX.i.hi;
        }
    } else if (posX > 0x1E0) {
        self->posX.i.hi = 0x1E0 - g_Tilemap.scrollX.i.hi;
    }
    if (self->velocityY < 0) {
        if (posY < 0x30) {
            self->posY.i.hi = 0x30 - g_Tilemap.scrollY.i.hi;
        }
    } else if (posY > 0xB0) {
        self->posY.i.hi = 0xB0 - g_Tilemap.scrollY.i.hi;
    }
}

void func_us_8019E558(Entity* self) {
    u32 pad[10];
    Entity* entity;
    s16 angle;
    unkStr_092650E0* parts;

    switch (self->step) {
    case 0:
        if (self->params == 3 || self->params == 6) {
            InitializeEntity(D_us_801804E8);
        } else {
            InitializeEntity(g_EInitDeath2);
        }
        parts = &D_us_8018078C[self->params];
        self->animCurFrame = parts->animCurFrame;
        self->drawFlags |= ENTITY_ROTATE;
        // fallthrough
    case 1:
        self->rotate = self->ext.GH_Props.rotate;
        if (g_BossMgrState & 0x10) {
            self->step = 2;
        }
        break;
    case 2:
        self->rotate = self->ext.GH_Props.rotate;
        if (!(Random() & 0x3F)) {
            PlaySfxPositional(SFX_EXPLODE_A);
            entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1F), self, entity);
                entity->params = 0;
                entity->zPriority = self->zPriority + 1;
            }
        }
        if (g_BossMgrState & 0x40) {
            self->animCurFrame = 0;
            self->step = 3;
        }
        break;
    case 3:
        self->animCurFrame = 0;
        self->hitboxState = 0;
        return;
    }
    switch (self->params) {
    case 3:
        switch (self->step_s) {
        case 0:
            self->animCurFrame = 10;
            if (D_us_80180784) {
                entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
                if (entity != NULL) {
                    CreateEntityFromEntity(E_ID(UNK_1D), self, entity);
                    entity->facingLeft = self->facingLeft;
                    entity->ext.et_8019E920.parent = self;
                    self->ext.GH_Props.unk90 = 0;
                    self->step_s++;
                } else {
                    D_us_80180784 = 0;
                }
            }
            break;
        case 1:
            self->animCurFrame = 9;
            if (self->ext.GH_Props.unk90) {
                D_us_80180784 = 0;
                self->step_s = 0;
            }
            break;
        }
        if ((g_BossMgrState & 0x20) && self->animCurFrame == 10) {
            entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1D), self, entity);
                entity->facingLeft = self->facingLeft;
                entity->rotate = self->rotate;
                entity->zPriority = self->zPriority;
                self->animCurFrame = 9;
                self->step_s = 8;
            }
        }
        // fallthrough
    case 6:
        angle = self->rotate;
        self->hitboxOffX = (rsin(angle) * -12) >> 12;
        self->hitboxOffY = (rcos(angle) * 12) >> 12;
        if (D_us_80180788) {
            self->hitboxState = 1;
        } else {
            self->hitboxState = 0;
        }
        if ((g_BossMgrState & 0x20) && self->animCurFrame == 14) {
            entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1D), self, entity);
                entity->facingLeft = self->facingLeft;
                entity->rotate = self->rotate;
                entity->zPriority = self->zPriority;
                self->animCurFrame = 13;
            }
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        self->hitboxState = 0;
        break;
    }
}

void func_us_8019E920(Entity* self) {
    Entity* entity;
    s16 angle;
    s32 posX;
    s32 posY;
    s32 distance;

    if ((g_BossMgrState & 0x10) && self->step != 3) {
        self->hitboxState = 0;
        if (self->step) {
            SetStep(3);
        }
    }
    switch (self->step) {
    case 0:
        InitializeEntity(D_us_801804E8);
        self->animCurFrame = 15;
        self->drawFlags = ENTITY_ROTATE;
        if (self->facingLeft) {
            self->ext.et_8019E920.unk82 = 0;
        } else {
            self->ext.et_8019E920.unk82 = ROT(180);
        }
        self->ext.et_8019E920.unk8C = FIX(8);
        // fallthrough
    case 1:
        MoveEntity();
        self->rotate -= ROT(22.5);
        if (!(g_Timer & 7)) {
            PlaySfxPositional(SFX_BONE_SWORD_SWISH_C);
        }
        entity = &PLAYER;
        posX = entity->posX.i.hi;
        posY = entity->posY.i.hi;
        posX -= self->posX.i.hi;
        posY -= self->posY.i.hi;
        angle = ratan2(posY, posX);
        angle =
            LimitAngleChange(ROT(1.40625), self->ext.et_8019E920.unk82, angle);
        self->velocityX = (self->ext.et_8019E920.unk8C * rcos(angle)) >> 12;
        self->velocityY = (self->ext.et_8019E920.unk8C * rsin(angle)) >> 12;
        angle = self->ext.et_8019E920.unk82;
        if (!(g_Timer & 3)) {
            entity = AllocEntity(&g_Entities[224], &g_Entities[256]);
            if (entity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1E), self, entity);
                entity->params = self->animCurFrame;
                entity->facingLeft = self->facingLeft;
                entity->rotate = self->rotate;
            }
        }
        self->ext.et_8019E920.unk8C -= self->ext.et_8019E920.unk8C >> 4;
        if (self->ext.et_8019E920.unk8C < FIX(0.25)) {
            self->ext.et_8019E920.unk80 = 0x20;
            self->step++;
        }
        break;
    case 2:
        MoveEntity();
        self->rotate -= ROT(22.5);
        if (!(g_Timer & 7)) {
            PlaySfxPositional(SFX_BONE_SWORD_SWISH_C);
        }
        entity = self->ext.et_8019E920.parent;
        posY = entity->posY.i.hi;
        posX = entity->posX.i.hi;
        posX -= self->posX.i.hi;
        posY -= self->posY.i.hi;
        angle = ratan2(posY, posX);
        distance = SquareRoot0(posX * posX + posY * posY);
        if (distance > 32) {
            angle = LimitAngleChange(
                ROT(8.4375), self->ext.et_8019E920.unk82, angle);
        } else {
            angle = LimitAngleChange(
                ROT(4.21875), self->ext.et_8019E920.unk82, angle);
        }
        self->velocityX = (rcos(angle) << 18) >> 12;
        self->velocityY = (rsin(angle) << 18) >> 12;
        self->ext.et_8019E920.unk82 = angle;
        if (distance < 8) {
            PlaySfxPositional(SFX_SWITCH_CLICK);
            entity->ext.GH_Props.unk90 = 1;
            DestroyEntity(self);
        }
        break;
    case 3:
        switch (self->step_s) {
        case 0:
            self->hitboxState = 0;
            self->velocityX = 0;
            self->velocityY = 0;
            self->flags |= FLAG_DESTROY_IF_OUT_OF_CAMERA;
            self->step_s++;
            // fallthrough
        case 1:
            MoveEntity();
            self->velocityY += FIX(0.25);
            self->rotate -= ROT(11.25);
            break;
        }
        break;
    }
}

extern EInit D_us_801804DC;

void func_us_8019ECCC(Entity* self) {
    s32 params;
    s32 rotate;

    if (g_BossMgrState & 0x10) {
        DestroyEntity(self);
        return;
    }
    if (!self->step) {
        InitializeEntity(D_us_801804DC);
        params = self->params;
        rotate = self->rotate;
        self->drawFlags = ENTITY_OPACITY;
        self->blendMode = BLEND_ADD | BLEND_TRANSP;
        self->opacity = 0x60;
        self->animCurFrame = params;
        if (rotate) {
            self->drawFlags |= ENTITY_ROTATE;
        }
    }
    self->opacity -= 8;
    if (!self->opacity) {
        DestroyEntity(self);
    }
}

// variant of polarPlacePart (src/st/giantbro_helpers.h)
void func_us_8019ED80(Entity* self) {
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
            func_us_8019ED80(ent);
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
            func_us_8019ED80(entity);
        }
        offsets++;
    }
}

// decompiled in src/boss/bo1/e_explosion_flame.c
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
            CreateEntityFromEntity(E_UNK_1F, g_CurrentEntity, newEntity);
            newEntity->ext.et_8019D330.unk89 = 6 - i;
            newEntity->ext.et_8019D330.unk88 = variant;
            newEntity->params = 2;
            newEntity->ext.et_8019D330.unk84 = angle;
            newEntity->zPriority = g_CurrentEntity->zPriority + 1;
        }
    }
}

extern EInit g_EInitParticle;

void func_us_8019F260(Entity* self) {
    EInitUnk22* initEntry;
    Entity* newEntity;
    s32 params;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitParticle);
        params = self->params & 0xF;
        initEntry = &D_us_80180B44[params];
        self->palette = initEntry->palette + PAL_EXPLOSION_FLAME;
        self->blendMode = initEntry->blendMode;
        self->animSet = initEntry->animSet;
        self->unk5A = initEntry->unk5A;
        self->ext.et_801A518C.anim = initEntry->anim;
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
        if (!self->step_s) {
            self->velocityY = FIX(-0.25);
            self->step_s++;
        }
        MoveEntity();
        if (!AnimateEntity(self->ext.et_801A518C.anim, self)) {
            DestroyEntity(self);
        }
        break;
    case 2:
        if (!self->step_s) {
            self->drawFlags = ENTITY_OPACITY;
            self->opacity = 0x60;
            self->facingLeft = Random() & 1;
            self->velocityX = (Random() << 8) - FIX(0.5);
            self->velocityY = FIX(-2.5);
            self->ext.et_801A518C.acceleration = -(Random() << 4) - FIX(0.0625);
            self->step_s++;
        }
        MoveEntity();
        self->velocityY += (s32)self->ext.et_801A518C.acceleration;
        self->opacity += 0xFF;
        if (self->pose == 8 && !self->poseTimer) {
            newEntity = AllocEntity(&g_Entities[64], &g_Entities[256]);
            if (newEntity != NULL) {
                CreateEntityFromEntity(E_ID(UNK_1F), self, newEntity);
                newEntity->params = 1;
                newEntity->zPriority = self->zPriority - 1;
            }
        }
        if (!AnimateEntity(self->ext.et_801A518C.anim, self)) {
            DestroyEntity(self);
        }
        break;
    }
}

extern EInit g_EInitInteractable;
extern u32 g_CutsceneFlags;

void EntityBossFightManager(Entity* self) {
    Entity* entity;
    u32 posX;
    s32 posY;

    switch (self->step) {
    case 0:
        InitializeEntity(g_EInitInteractable);
        self->flags |= FLAG_UNK_10000;
        // fallthrough

    case 1:
        posX = PLAYER.posX.i.hi + g_Tilemap.scrollX.i.hi;
        if ((posX - 0x41) < 0x17F) {
            g_BossMgrState |= BOSS_MGR_ROOM_ENTERED;
            self->step++;
        }
        break;

    case 2:
        if (g_CastleFlags[DEATH_FIGHT_CS] ||
            (g_PlayableCharacter != PLAYER_ALUCARD) ||
            (g_DemoMode != Demo_None)) {
            posX = PLAYER.posX.i.hi + g_Tilemap.scrollX.i.hi;
            if ((posX - 0x81) >= 0xFF) {
                break;
            }
        } else if (!(g_CutsceneFlags & 2)) {
            break;
        }
        g_api.TimeAttackController(
            TIMEATTACK_EVENT_DEATH_DEFEAT, TIMEATTACK_SET_VISITED);
        stopMusicFlag = true;
        currentMusicId = MU_DEATH_BALLAD;
        g_BossMgrState |= BOSS_MGR_DEATH_FIGHT_ON;
        self->step++;
        break;

    case 3:
        if (g_api.func_80131F68() == false) {
            stopMusicFlag = false;
            g_api.PlaySfx(currentMusicId);
            self->step++;
        }
        // fallthrough

    case 4:
        if (g_BossMgrState & BOSS_MGR_DEATH_DEFEAT) {
            g_api.TimeAttackController(
                TIMEATTACK_EVENT_DEATH_DEFEAT, TIMEATTACK_SET_RECORD);
            g_api.PlaySfx(SET_UNK_90);
            currentMusicId = MU_ABANDONED_PIT;
            self->step++;
        }
        break;

    case 5:
        if (g_BossMgrState & BOSS_MGR_DEATH_REWARD_READY) {
            self->step++;
        }
        break;

    case 6:
        posX = 0x100 - g_Tilemap.scrollX.i.hi;
        posY = 0x80 - g_Tilemap.scrollY.i.hi;
        entity = AllocEntity(&g_Entities[160], &g_Entities[192]);
        if (entity != NULL) {
            CreateEntityFromEntity(E_LIFE_UP_SPAWN, self, entity);
            entity->posX.i.hi = posX;
            entity->posY.i.hi = posY;
            entity->params = 0x15;
            stopMusicFlag = true;
            currentMusicId = MU_ABANDONED_PIT;
            g_BossMgrState |= BOSS_MGR_DEATH_REWARD_SPAWNED;
            self->step++;
        }
        break;

    case 7:
        if (g_api.func_80131F68() == false) {
            stopMusicFlag = false;
            g_api.PlaySfx(currentMusicId);
            self->step++;
        }
        break;
    }

    FntPrint("set_step %x\n", self->step);
    FntPrint("boss_flag %x\n", g_BossMgrState);
}

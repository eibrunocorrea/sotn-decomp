// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo6.h"

Point16 D_us_801824EC[] = {
    {7, -2}, {16, -2}, {5, -18}, {-14, -18}, {-23, -6}, {-24, -6}, {-25, -6},
};
Point16 D_us_80182508[] = {
    {7, 11}, {16, 11}, {5, -5}, {-14, -5}, {-23, 11}, {-24, 11}, {-25, 11},
};
Point16 D_us_80182524[] = {
    {-15, -4}, {-14, -14}, {-9, -6}, {-18, -6}, {-9, 2}, {-11, -9}, {-16, -10},
    {-7, 0}, {-14, 0},
};
s16 D_us_80182548[] = {15, 14, 18, 9, 9, 16, 11, 14, 7, 0};
Point16 D_us_8018255C[] = {
    {-15, 9}, {-14, -1}, {-9, 7}, {-18, 9}, {-9, 15}, {-11, 4}, {-16, 3},
    {-7, 13}, {-14, 13},
};
s16 D_us_80182580[] = {15, 14, 18, 9, 9, 16, 11, 14, 7, 0};
Point16 D_us_80182594[] = {
    {-15, -6}, {-14, -16}, {-9, -8}, {-18, -6}, {-9, 0}, {-11, -11},
    {-16, -12}, {-7, -2}, {-14, -2},
};
s16 D_us_801825B8[] = {15, 14, 18, 9, 9, 16, 11, 14, 7, 0};
// unused
s16 D_us_801825CC[] = {1, 0, 5, 0, 2, 0, 7, 0, 4, 0, 8, 0, 3, 0, 6, 0};
Point32 D_us_801825EC[] = {
    {FIX(4), FIX(2)}, {FIX(4), FIX(-2.5)}, {FIX(16), 0}, {FIX(16), 0},
    {FIX(-20), 0}, {FIX(-32), 0}, {FIX(-52), 0},
};
Point32 D_us_80182624[] = {
    {0, 0}, {FIX(-2.5), 0}, {FIX(-0.125), FIX(2)}, {FIX(-0.125), FIX(-2)},
    {FIX(0.5), 0}, {FIX(-2), FIX(1.5)}, {FIX(-2), FIX(-1.5)},
    {FIX(0.5), FIX(1.5)}, {FIX(0.5), FIX(-1.5)},
};
s32 D_us_8018266C[] = {1, 1, 5, 6, 0, 1, 1, 0, 0};
s32 D_us_80182690[] = {2, 5, 2, 0, 7, 2, 0, 2, 0};
s32 D_us_801826B4[] = {3, 6, 0, 3, 8, 0, 3, 0, 3};
s32 D_us_801826D8[] = {4, 0, 7, 8, 4, 0, 0, 4, 4};
s32 D_us_801826FC[] = {5, 5, 5, 0, 0, 5, 1, 2, 0};
s32 D_us_80182720[] = {6, 6, 0, 6, 0, 1, 6, 0, 3};
s32 D_us_80182744[] = {7, 0, 7, 0, 7, 1, 0, 7, 4};
s32 D_us_80182768[] = {8, 0, 0, 8, 8, 4, 3, 7, 8};
s32 D_us_8018278C[] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
u16 D_us_801827B0[] = {0x8239, 0x823A, 0x823B, 0x0};
s16 D_us_801827B8[] = {
    0x10, 0xE, 0xC, 0xA, 0x8, 0x6, 0x4, 0x2, 0xF, 0xD, 0xB, 0x9, 0x7, 0x5, 0x3,
    0xFF,
};
u16 D_us_801827D8[] = {0, 2, 4, 6, 8, 10, 12, 14, 1, 3, 5, 7, 9, 11, 13, 15};
s16 D_us_801827F8[] = {0xA, 0xB, 0xD, 0x11, 0xF, 0xC, 0x12, 0xE, 0x10, 0x0};
s16 D_us_8018280C[] = {0xA, 0xB, 0x11, 0xD, 0xF, 0x12, 0xC, 0x10, 0xE, 0x0};
s16 D_us_80182820[] = {0x1, 0x2, 0x4, 0x8, 0x6, 0x3, 0x9, 0x5, 0x7, 0x0};
s16 D_us_80182834[] = {0x1, 0x2, 0x8, 0x4, 0x6, 0x9, 0x3, 0x7, 0x5, 0x0};
s16 D_us_80182848[] = {
    0x13, 0x14, 0x16, 0x1A, 0x18, 0x15, 0x1B, 0x17, 0x19, 0x0,
};
s16 D_us_8018285C[] = {
    0x13, 0x14, 0x1A, 0x16, 0x18, 0x1B, 0x15, 0x19, 0x17, 0x0,
};
s16 D_us_80182870[] = {
    0x50, 0x58, 0x51, 0x59, 0x52, 0x5A, 0x53, 0x5B, 0x54, 0x5C, 0x55, 0x5D,
    0x56, 0x5E, 0x57, 0x0,
};

extern EInit D_us_8018040C;
extern EInit D_us_80180418;
extern u32 D_us_801D0874;
extern s32 D_us_801D0878;
void RicEntityWhip(Entity* self) {
    byte stackpad[40];
    s16 sp4E;
    s16 radius;
    s32 sp44;
    s32 sp40;
    s32 prevX;
    s32 prevY;
    s16 isFlameWhip;
    s32 aimPath;
    s32 newY;
    s16 angle;
    s32 diffY;
    s16 psp_s4;
    s32 diffX;
    s32 newX;
    Primitive* prim;
    s32 psp_s0;

    psp_s4 = self->params & 0xFF;
    isFlameWhip = self->params & 0xFF00;
    if (psp_s4 == 0) {
        if (self->ext.whip.unkA6) {
            self->ext.whip.unkA6--;
        }
    }
    if (g_Ric.unk46 == 0) {
        DestroyEntity(self);
        return;
    }
    if (self->step == 2 && g_Ric.unk46 == 2) {
        self->step = 1;
        self->velocityX = 0;
        self->velocityY = 0;
        self->palette = PAL_FLAG(0x248);
        if (RIC.facingLeft == 0) {
            self->ext.whip.unk88 = 2;
        } else {
            self->ext.whip.unk88 = 3;
        }
        self->ext.whip.unk8C = 0x600;
    }
    if (self->step) {
        diffX = self->posX.val - self->ext.whip.curX;
        diffY = self->posY.val - self->ext.whip.curY;
        self->ext.whip.prevX += diffX;
        self->ext.whip.prevY += diffY;
    }
    aimPath = g_Ric.padPressed & (PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT);
    // @bug: up+down or left+right are not handled, psp_s0 will be undefined.
    // this never happens due to physical limitatitions of the PS controller.
    ASSERT(aimPath != (PAD_UP | PAD_DOWN));
    ASSERT(aimPath != (PAD_LEFT | PAD_RIGHT));
    if (aimPath == PAD_UP) {
        psp_s0 = D_us_8018266C[self->ext.whip.unk88];
    }
    if (aimPath == PAD_DOWN) {
        psp_s0 = D_us_801826D8[self->ext.whip.unk88];
    }
    if (aimPath == PAD_RIGHT) {
        psp_s0 = D_us_80182690[self->ext.whip.unk88];
    }
    if (aimPath == PAD_LEFT) {
        psp_s0 = D_us_801826B4[self->ext.whip.unk88];
    }
    if (aimPath == (PAD_UP + PAD_RIGHT)) {
        psp_s0 = D_us_801826FC[self->ext.whip.unk88];
    }
    if (aimPath == (PAD_UP + PAD_LEFT)) {
        psp_s0 = D_us_80182720[self->ext.whip.unk88];
    }
    if (aimPath == (PAD_DOWN + PAD_RIGHT)) {
        psp_s0 = D_us_80182744[self->ext.whip.unk88];
    }
    if (aimPath == (PAD_DOWN + PAD_LEFT)) {
        psp_s0 = D_us_80182768[self->ext.whip.unk88];
    }
    if (aimPath == 0) {
        psp_s0 = D_us_8018278C[self->ext.whip.unk88];
    }

    self->ext.whip.unk86 = 0;
    if (psp_s4 == 0) {
        if (self->step == 1) {
            if (RIC.step == PL_S_CROUCH) {
                if (RIC.facingLeft == 0) {
                    newX = D_us_80182580[psp_s0];
                } else {
                    newX = D_us_8018255C[psp_s0].x;
                }
                newY = D_us_8018255C[psp_s0].y;
            } else if (RIC.step == PL_S_STAND) {
                if (RIC.facingLeft == 0) {
                    newX = D_us_80182548[psp_s0];
                } else {
                    newX = D_us_80182524[psp_s0].x;
                }
                newY = D_us_80182524[psp_s0].y;
            } else {
                if (RIC.facingLeft == 0) {
                    newX = D_us_801825B8[psp_s0];
                } else {
                    newX = D_us_80182594[psp_s0].x;
                }
                newY = D_us_80182524[psp_s0].y;
            }
        } else {
            if (RIC.step == PL_S_CROUCH) {
                newX = D_us_80182508[RIC.pose].x;
                newY = D_us_80182508[RIC.pose].y;
            } else {
                newX = D_us_801824EC[RIC.pose].x;
                newY = D_us_801824EC[RIC.pose].y;
            }
            if (RIC.facingLeft == 0) {
                newX = -newX;
            }
        }
        newX <<= 16;
        newY <<= 16;
        newX += RIC.posX.val;
        newY += RIC.posY.val;
    } else {
        self--;
        newX = self->posX.val;
        newY = self->posY.val;
        self++;
    }
    switch (self->step) {
    case 0:
        if (isFlameWhip) {
            InitializeEntity(D_us_80180418);
        } else {
            InitializeEntity(D_us_8018040C);
        }
        self->animSet = ANIMSET_OVL(3);
        self->animCurFrame = 0x1E;
        self->palette = PAL_FLAG(0x238);
        self->unk5A = 0x24;
        if (psp_s4 < 8) {
            self->hitboxWidth = 3;
            self->hitboxHeight = 3;
            self->hitboxOffX = 0;
            self->hitboxOffY = 0;
        }
        if (psp_s4 == 0) {
            self->zPriority = RIC.zPriority - 2;
        }
        if (psp_s4 == 7) {
            self->animCurFrame = 0x1F;
            self->hitboxWidth++;
            self->hitboxHeight++;
        }
        self->zPriority = RIC.zPriority + 4;
        self->flags = FLAG_UNK_10000000 | FLAG_POS_CAMERA_LOCKED;
        self->posX.val = newX;
        self->posY.val = newY;
        self->ext.whip.prevX = self->posX.val;
        self->ext.whip.prevY = self->posY.val;
        self->ext.whip.curX = self->ext.whip.prevX;
        self->ext.whip.curY = self->ext.whip.prevY;
        self->ext.whip.unk8C = 0x500;
        self->primIndex = g_api.AllocPrimitives(PRIM_LINE_G2, 1);
        if (self->primIndex != -1) {
            self->flags |= FLAG_HAS_PRIMS;
            prim = &g_PrimBuf[self->primIndex];
            prim->r0 = prim->g0 = prim->b0 = 0x7F;
            prim->r1 = prim->g1 = prim->b1 = 0x1F;
            prim->priority = RIC.zPriority + 2;
            prim->drawMode =
                DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP;
        }
        self->step = 2;
        RicEntityWhip(self);
        break;
    case 1:
        if (isFlameWhip == 0) {
            if (self->palette < PAL_FLAG(0x248) &&
                self->palette >= PAL_FLAG(0x240)) {
                if (self->ext.whip.unkA4) {
                    self->ext.whip.unkA4--;
                } else {
                    self->palette++;
                }
            }
        } else if (self->ext.whip.unkA4) {
            if (!(psp_s4 & 1)) {
                RicCreateEntFactoryFromEntity(self, BP_20, 0);
                self->ext.whip.unkA4 = 0;
            }
        }
        if (psp_s4 < 8) {
            if (self->ext.whip.unk84) {
                if (--self->ext.whip.unk84 == 0) {
                    if (self->velocityY < 0) {
                        self->velocityY = 0;
                    }
                    self->velocityX = 0;
                }
            } else {
                self->velocityX = self->velocityX * 3 / 4;
            }
            if (self->ext.whip.unk88 == psp_s0) {
                break;
            }
            if (psp_s4 == 0) {
                if (isFlameWhip) {
                    if (self->ext.whip.unkA6 == 0) {
                        g_api.PlaySfx(SFX_RIC_WHIP_RATTLE_A);
                        self->ext.whip.unkA6 = 0x20;
                    }
                } else {
                    if (self->ext.whip.unkA6 == 0) {
                        g_api.PlaySfx(SFX_RIC_WHIP_RATTLE_A);
                        self->ext.whip.unkA6 = 0x20;
                    }
                }
                if (isFlameWhip == 0) {
                    RicCreateEntFactoryFromEntity(self, FACTORY(BP_18, 0), 0);
                } else {
                    RicCreateEntFactoryFromEntity(self, FACTORY(BP_18, 1), 0);
                }
            }

            self->ext.whip.unk84 = 6;
            if (psp_s0 == 0) {
                if (RIC.facingLeft == 0) {
                    diffX = D_us_80182548[0];
                } else {
                    diffX = D_us_80182524[0].x;
                }
                diffY = D_us_80182524[0].y;
                diffX += RIC.posX.i.hi;
                diffY += RIC.posY.i.hi;
                diffX <<= 16;
                diffY <<= 16;

                diffX -= self->posX.val;
                diffY -= self->posY.val;
                angle = ratan2(-diffY, diffX);
                radius = 0x80;
                self->velocityX = (radius * rcos(angle)) >> 4;
                self->velocityY = -(radius * rsin(angle)) >> 4;
            } else {
                self->velocityY = D_us_80182624[psp_s0].x;
                self->velocityX = D_us_80182624[psp_s0].y;
            }
            self->ext.whip.unk88 = psp_s0;
        }
        break;
    case 2:
        if (psp_s4 > 7) {
            if (self->flags & FLAG_HAS_PRIMS) {
                if (RIC.pose == 5) {
                    g_api.FreePrimitives(self->primIndex);
                    self->flags &= ~FLAG_HAS_PRIMS;
                }
            }
            if (RIC.pose == 6) {
                if (RIC.poseTimer > 14) {
                    self->palette = PAL_FLAG(0x238);
                } else if (RIC.poseTimer == 0) {
                    self->palette = PAL_FLAG(0x238);
                } else if ((RIC.poseTimer == 11 || RIC.poseTimer == 12) ||
                           (RIC.poseTimer == 13 || RIC.poseTimer == 14)) {
                    self->palette = PAL_FLAG(0x23C);
                } else {
                    self->palette = D_us_801827B0[RIC.poseTimer % 3];
                }
            }
        } else {
            self->velocityX = D_us_801825EC[RIC.pose].x;
            self->velocityY = D_us_801825EC[RIC.pose].y;
            switch (RIC.pose) {
            case 0:
                radius = 0x800;
                angle = (rand() & 0x3FF) - 0x200;
                self->velocityX = (radius * rcos(angle)) >> 4;
                self->velocityY = -(radius * rsin(angle)) >> 4;
                break;
            case 1:
                radius = 0x800;
                angle = (rand() & 0x3FF) - 0x400;
                self->velocityX = (radius * rcos(angle)) >> 4;
                self->velocityY = -(radius * rsin(angle)) >> 3;
                self->ext.whip.unk8C = 0x600;
                break;
            case 4:
                self->ext.whip.unk8C = 0x3C0;
                if (RIC.poseTimer == 1) {
                    self->velocityX = FIX(-8);
                }
                break;
            case 5:
                self->ext.whip.unk8C += 0xC0;
                if (self->flags & FLAG_HAS_PRIMS) {
                    g_api.FreePrimitives(self->primIndex);
                    self->flags &= ~FLAG_HAS_PRIMS;
                }
                break;
            case 6:
                if (isFlameWhip) {
                    if (RIC.poseTimer == D_us_801827B8[psp_s4]) {
                        RicCreateEntFactoryFromEntity(self, BP_20, 0);
                    }
                }
                if (psp_s4 == (0x10 - RIC.poseTimer)) {
                    self->ext.whip.unk8C = 0x600;
                }
                // This very well might be a switch
                if (RIC.poseTimer > 14) {
                    self->palette = PAL_FLAG(0x238);
                } else if (RIC.poseTimer == 0) {
                    self->palette = PAL_FLAG(0x238);
                } else if (RIC.poseTimer == 11 || RIC.poseTimer == 12 ||
                           RIC.poseTimer == 13 || RIC.poseTimer == 14) {
                    self->palette = PAL_FLAG(0x23C);
                } else {
                    self->palette = D_us_801827B0[RIC.poseTimer % 3];
                }
                break;
            }
            if (RIC.facingLeft == 0) {
                self->velocityX = -self->velocityX;
            }
            self->velocityX = self->velocityX / 2;
            self->velocityY = self->velocityY / 2;
        }
        break;
    }
    sp4E = self->ext.whip.unk8C;
    prevX = self->posX.val;
    prevY = self->posY.val;
    if (psp_s4 == 0) {
        self->posX.val = newX;
        self->posY.val = newY;
    } else if (psp_s4 > 7) {
        diffX = (self - 8)->posX.val;
        diffY = (self - 8)->posY.val;
        sp44 = (self - 7)->posX.val;
        sp40 = (self - 7)->posY.val;
        self->posX.val = (diffX + sp44) / 2;
        self->posY.val = (diffY + sp40) / 2;
    } else {
        sp44 = self->posX.val - self->ext.whip.prevX;
        sp40 = self->posY.val - self->ext.whip.prevY;
        if (self->step == 1) {
            if (self->velocityY < FIX(0.5)) {
                self->posX.val += sp44 * 16 / 16;
                self->posY.val += sp40 * 16 / 16;
            }
            if (self->velocityY >= FIX(0.5) && self->velocityY < FIX(1.25)) {
                self->posX.val += sp44 * 15 / 16;
                self->posY.val += sp40 * 15 / 16;
            }
            if (self->velocityY >= FIX(1.25) || self->velocityY < 0) {
                self->posX.val += sp44 * 13 / 16;
                self->posY.val += sp40 * 13 / 16;
            }
        } else {
            self->posX.val += sp44 * 3 / 4;
            self->posY.val += sp40 * 3 / 4;
        }
        if (self->velocityY < FIX(8) || self->velocityY < 0) {
            self->velocityY += 0xA00;
        }
        self->posX.val += self->velocityX;
        self->posY.val += self->velocityY;
        diffY = self->posY.val - newY;
        diffX = self->posX.val - newX;
        if (((sp4E * sp4E) >> 0x10) < ((diffY * (diffY >> 0x10)) >> 0x10) +
                                          ((diffX * (diffX >> 0x10)) >> 0x10)) {
            angle = ratan2(-diffY, diffX);
            diffX = (rcos(angle) * sp4E) >> 4;
            diffY = -(rsin(angle) * sp4E) >> 4;
            self->posX.val = newX + diffX;
            self->posY.val = newY + diffY;
        }
    }
    self->ext.whip.prevX = prevX;
    self->ext.whip.prevY = prevY;
    self->ext.whip.curX = self->posX.val;
    self->ext.whip.curY = self->posY.val;
    self->ext.whip.unkA0 = sp40;
    if (psp_s4 == 0) {
        D_us_801D0874 = psp_s0;
        D_us_801D0878 = self->ext.whip.unk88;
    }
    if (self->primIndex != -1 && (self->flags & FLAG_HAS_PRIMS)) {
        prim = &g_PrimBuf[self->primIndex];
        prim->x0 = self->posX.i.hi;
        prim->y0 = self->posY.i.hi;
        prim->x1 = self->ext.whip.prevX >> 0x10;
        prim->y1 = self->ext.whip.prevY >> 0x10;
        if (RIC.pose == 4) {
            prim->priority = RIC.zPriority + 4;
        } else {
            prim->priority = RIC.zPriority + 2;
        }
    }
    if (isFlameWhip) {
        if (psp_s4 != 7) {
            angle = (((g_GameTimer >> 2) & 7) + D_us_801827D8[psp_s4]) * 512;
            self->opacity = (rsin(angle) >> 6) + 0x80;
            self->drawFlags |= ENTITY_OPACITY;
            self->blendMode = BLEND_TRANSP | BLEND_ADD;
        }
        self->palette = PAL_FLAG(PAL_CC_FIRE_EFFECT);
    }
}

extern u32 D_us_801D0874;

void RicEntityArmBrandishWhip(Entity* entity) {
    if (g_Ric.unk46 == 0) {
        DestroyEntity(entity);
        return;
    }
    entity->facingLeft = RIC.facingLeft;
    if (entity->step == 0) {
        entity->flags = FLAG_UNK_10000000 | FLAG_POS_CAMERA_LOCKED;
        entity->animSet = ANIMSET_OVL(3);
        entity->unk5A = 0x24;
        entity->palette = PAL_FLAG(0x220);
        entity->zPriority = RIC.zPriority + 2;
    }
    if (RIC.step == PL_S_CROUCH) {
        if (RIC.facingLeft) {
            entity->animCurFrame = D_us_8018280C[D_us_801D0874];
        } else {
            entity->animCurFrame = D_us_801827F8[D_us_801D0874];
        }
    } else if (RIC.step == PL_S_STAND) {
        if (RIC.facingLeft) {
            entity->animCurFrame = D_us_80182834[D_us_801D0874];
        } else {
            entity->animCurFrame = D_us_80182820[D_us_801D0874];
        }
    } else if (RIC.facingLeft) {
        entity->animCurFrame = D_us_8018285C[D_us_801D0874];
    } else {
        entity->animCurFrame = D_us_80182848[D_us_801D0874];
    }
    entity->posX.val = RIC.posX.val;
    entity->posY.val = RIC.posY.val;
}

// same as `ric` `func_80167964` except `g_Ric`/`g_Player` reference and lookup
// table
void func_us_801C2688(Entity* entity) {
    if (g_Ric.unk46 == 0) {
        DestroyEntity(entity);
        return;
    }
    if (entity->step == 0) {
        entity->flags = FLAG_UNK_10000000 | FLAG_POS_CAMERA_LOCKED;
    }
    if (!(entity->params & 0xFF00)) {
        g_Entities[D_us_80182870[entity->poseTimer]].palette = PAL_FLAG(0x240);
    }
    g_Entities[D_us_80182870[entity->poseTimer]].ext.player.unkA4 = 4;
    entity->poseTimer++;
    if (entity->poseTimer == 15) {
        DestroyEntity(entity);
    }
}

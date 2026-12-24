// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rbo1.h"

static u8 anim_1[] = {0x40, 0x01, 0xFF, 0x00};
static u8 anim_2[] = {2, 0x25, 2, 0x26, 2, 0x27, 2, 0x26, 0, 0};

ObjInit2 BackgroundBlockInit[] = {
    {.animSet = ANIMSET_DRA(6),
     .zPriority = 0x1FA,
     .facingLeft = 0,
     .unk5A = 0,
     .palette = 0,
     .drawFlags = ENTITY_DEFAULT,
     .blendMode = BLEND_TRANSP,
     .flags = 0,
     .animFrames = anim_1},
    {.animSet = ANIMSET_OVL(1),
     .zPriority = 0xC0,
     .facingLeft = 0,
     .unk5A = 0,
     .palette = 0,
     .drawFlags = ENTITY_SCALEX | ENTITY_SCALEY,
     .blendMode = BLEND_TRANSP | BLEND_ADD,
     .flags = 0,
     .animFrames = anim_2},
};

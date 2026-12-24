// SPDX-License-Identifier: AGPL-3.0-or-later
#include "te2.h"

extern EInit g_EInitMudman;
extern EInit g_EInitMudmanAttackHitbox;

#define D_us_801809EC g_EInitMudmanAttackHitbox
#define E_ID_4E E_MUDMAN_ATTACK_HITBOX
#define MUDMAN_TPAGE 0x12
#define MUDMAN_CLUT PAL_MUDMAN
#include "../e_mudman.h"

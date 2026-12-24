// SPDX-License-Identifier: AGPL-3.0-or-later
#include "te2.h"

#include <gen/sprite_banks.h>

// the asset tool stops after 24 banks, these two follow spriteBanks
extern s16* sprites_te2_23[];
extern s16* sprites_te2_24[];
s16** g_SpriteBanksExtra[] = {sprites_te2_23, sprites_te2_24};

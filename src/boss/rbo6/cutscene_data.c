// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rbo6.h"
#include <cutscene.h>

// unused
s32 D_us_8018171C = 0;

// Dracula's lines before the fight, then the ones after it
u8 cutscene_script[] = {
#include "gen/cutscene_script_psx.h"
#include "gen/cutscene_script_dracula_psx.h"
#include "gen/cutscene_events.h"
};

// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo6.h"
#include <cutscene.h>

// flags read by the scripts' SCRIPT_SWITCH
s8 D_us_8019A0C8[4] = {0};
s8 D_us_8019A0CC[4] = {0};

u8 cutscene_script_0[] = {
#include "gen/cutscene_script_0.h"
// +0x211
#include "gen/cutscene_script_1.h"
// +0x22B
#include "gen/cutscene_script_2.h"
#include "gen/cutscene_events.h"
};

// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo2.h"
#include <cutscene.h>

// Both dialogue scripts (the second one starts at 0xF9) and their events
u8 cutscene_data[] = {
#include "gen/cutscene_data.h"
#include "gen/cutscene_events.h"
};

// SPDX-License-Identifier: AGPL-3.0-or-later
// bo6.h is not included: GCC emits .bss in the order of first declaration and
// its extern of g_Ric would move it to the front
#include <stage.h>
#include <cutscene.h>

s32 g_SkipCutscene;
Dialogue g_Dialogue;
// unused
u8 D_us_801D1158[0x68];
s32 D_us_801D11C0;
u32 g_CutsceneFlags;
s32 D_us_801D11C8[32];
s32 D_us_801D1248[32];
PlayerState g_Ric;
s32 g_IsCutsceneDone;
s32 D_us_801D169C;
STATIC_PAD_BSS(4);
u32 D_us_801D16A4;

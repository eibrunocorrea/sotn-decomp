// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo6.h"

// Richter's animations, mostly the same as src/ric/pl_anims.c
extern AnimationFrame ric_anim_stand[];

AnimationFrame* D_us_80181F14[] = {ric_anim_stand, ric_anim_stand};
AnimationFrame D_us_80181F1C[] = {POSE(64, 38, 1), POSE_LOOP(0)};
AnimationFrame D_us_80181F24[] = {
    POSE(2, 55, 1),  POSE(1, 144, 1),  POSE(2, 145, 1), POSE(3, 144, 1),
    POSE(4, 145, 1), POSE(12, 144, 1), POSE(4, 16, 1),  POSE_JUMP(1),
};
AnimationFrame ric_anim_stand[] = {
    POSE(7, 1, 1),  POSE(7, 2, 1),  POSE(7, 3, 1),  POSE(7, 2, 1),
    POSE(7, 1, 1),  POSE(7, 2, 1),  POSE(7, 3, 1),  POSE(7, 2, 1),
    POSE(7, 1, 1),  POSE(7, 2, 1),  POSE(7, 3, 1),  POSE(7, 2, 1),
    POSE(7, 1, 1),  POSE(7, 2, 1),  POSE(7, 3, 1),  POSE(7, 2, 1),
    POSE(7, 1, 1),  POSE(7, 2, 1),  POSE(7, 3, 1),  POSE(7, 2, 1),
    POSE(8, 1, 1),  POSE(8, 2, 1),  POSE(8, 3, 1),  POSE(8, 2, 1),
    POSE(9, 1, 1),  POSE(9, 2, 1),  POSE(9, 3, 1),  POSE(9, 2, 1),
    POSE(10, 1, 1), POSE(10, 2, 1), POSE(10, 3, 1), POSE(10, 2, 1),
    POSE(11, 1, 1), POSE(11, 2, 1), POSE(11, 3, 1), POSE(11, 2, 1),
    POSE(12, 1, 1), POSE(12, 2, 1), POSE(13, 3, 1), POSE(13, 2, 1),
    POSE(15, 1, 1), POSE(15, 2, 1), POSE(15, 3, 1), POSE(128, 2, 1),
    POSE(4, 4, 1),  POSE(4, 5, 1),  POSE(4, 6, 1),  POSE(64, 7, 1),
    POSE_END,
};
AnimationFrame D_us_80182008[] = {POSE(64, 7, 1), POSE_LOOP(0)};
AnimationFrame D_us_80182010[] = {
    POSE(3, 8, 1),  POSE(6, 9, 1),  POSE(5, 10, 1), POSE(6, 11, 1),
    POSE(7, 12, 1), POSE(6, 13, 1), POSE(5, 14, 1), POSE(6, 15, 1),
    POSE(4, 8, 1),  POSE_LOOP(0),
};
AnimationFrame D_us_80182038[] = {
    POSE(1, 16, 2),
    POSE(1, 17, 3),
    POSE(16, 18, 3),
    POSE_END,
};
AnimationFrame D_us_80182048[] = {POSE(64, 18, 3), POSE_END};
AnimationFrame D_us_80182050[] = {POSE(16, 152, 3), POSE_END};
AnimationFrame D_us_80182058[] = {
    POSE(1, 16, 2),
    POSE(1, 17, 3),
    POSE(1, 18, 3),
    POSE_END,
};
AnimationFrame D_us_80182068[] = {
    POSE(1, 18, 3),
    POSE(1, 17, 3),
    POSE(1, 16, 2),
    POSE_END,
};
AnimationFrame D_us_80182078[] = {
    POSE(8, 19, 4), POSE(3, 21, 2),  POSE(5, 22, 2), POSE(3, 21, 2),
    POSE(6, 23, 2), POSE(80, 24, 2), POSE_END,
};
AnimationFrame D_us_80182094[] = {
    POSE(8, 20, 4), POSE(3, 21, 2),  POSE(5, 22, 2), POSE(3, 21, 2),
    POSE(6, 23, 2), POSE(80, 24, 2), POSE_END,
};
AnimationFrame D_us_801820B0[] = {POSE(6, 23, 2), POSE(80, 24, 2), POSE_END};
AnimationFrame D_us_801820BC[] = {
    POSE(2, 19, 4),
    POSE(6, 23, 2),
    POSE(80, 24, 2),
    POSE_END,
};
AnimationFrame D_us_801820CC[] = {
    POSE(4, 32, 4),  POSE(3, 33, 6), POSE(2, 34, 6),
    POSE(16, 34, 6), POSE(1, 34, 6), POSE_END,
};
AnimationFrame D_us_801820E4[] = {
    POSE(4, 32, 4),  POSE(3, 33, 6),  POSE(3, 34, 6), POSE(3, 35, 6),
    POSE(2, 36, 6),  POSE(1, 28, 5),  POSE(1, 27, 5), POSE(32, 37, 2),
    POSE(18, 25, 4), POSE(48, 24, 2), POSE_END,
};
AnimationFrame D_us_80182110[] = {
    POSE(2, 38, 1), POSE(2, 39, 1), POSE(2, 40, 1),  POSE(2, 41, 1),
    POSE(2, 42, 1), POSE(2, 43, 1), POSE(16, 44, 1), POSE_END,
};
AnimationFrame D_us_80182130[] = {
    POSE(2, 47, 3), POSE(2, 48, 3), POSE(2, 49, 3),  POSE(2, 50, 3),
    POSE(2, 51, 3), POSE(2, 52, 3), POSE(16, 53, 3), POSE_END,
};
AnimationFrame D_us_80182150[] = {
    POSE(2, 54, 4), POSE(2, 55, 4), POSE(2, 40, 2),  POSE(2, 41, 2),
    POSE(2, 42, 2), POSE(2, 43, 2), POSE(16, 44, 2), POSE_END,
};
AnimationFrame D_us_80182170[] = {
    POSE(2, 38, 1), POSE(2, 39, 1),  POSE(2, 40, 1), POSE(2, 41, 1),
    POSE(3, 42, 1), POSE(16, 45, 1), POSE(6, 46, 1), POSE_END,
};
AnimationFrame D_us_80182190[] = {
    POSE(2, 38, 1), POSE(2, 39, 1), POSE(2, 40, 1), POSE(2, 41, 1),
    POSE(2, 42, 1), POSE(6, 45, 1), POSE(2, 46, 1), POSE(2, 40, 1),
    POSE(2, 41, 1), POSE(3, 42, 1), POSE(2, 45, 1), POSE_LOOP(7),
};
AnimationFrame D_us_801821C0[] = {
    POSE(2, 54, 4), POSE(2, 55, 4),  POSE(2, 40, 2), POSE(2, 41, 2),
    POSE(3, 42, 2), POSE(16, 45, 2), POSE(6, 46, 2), POSE_END,
};
AnimationFrame D_us_801821E0[] = {
    POSE(5, 19, 0),  POSE(1, 26, 0),   POSE(1, 25, 0),
    POSE(6, 125, 0), POSE(32, 126, 0), POSE_LOOP(4),
};
AnimationFrame D_us_801821F8[] = {
    POSE(3, 129, 9), POSE(3, 130, 9), POSE(3, 131, 9),
    POSE(3, 132, 9), POSE(3, 133, 9), POSE(3, 134, 9),
    POSE(3, 127, 9), POSE(3, 128, 9), POSE_LOOP(0),
};
AnimationFrame D_us_8018221C[] = {POSE(64, 32, 4), POSE_END};
AnimationFrame D_us_80182224[] = {
    POSE(1, 206, 1), POSE(1, 207, 1), POSE(1, 206, 1), POSE(3, 207, 1),
    POSE(3, 206, 1), POSE(5, 207, 1), POSE(1, 38, 1),  POSE(1, 46, 1),
    POSE(32, 2, 1),  POSE_END,
};
AnimationFrame D_us_8018224C[] = {
    POSE(1, 183, 4), POSE(2, 184, 4), POSE(1, 182, 4),  POSE(1, 183, 4),
    POSE(1, 185, 4), POSE(1, 182, 4), POSE(1, 183, 4),  POSE(1, 186, 4),
    POSE(1, 182, 4), POSE(1, 183, 4), POSE(1, 188, 4),  POSE(1, 183, 4),
    POSE(1, 187, 4), POSE(1, 183, 4), POSE(32, 182, 4), POSE_END,
};
AnimationFrame D_us_8018228C[] = {
    POSE(1, 200, 3), POSE(1, 201, 3), POSE(1, 200, 3), POSE(2, 201, 3),
    POSE(2, 200, 3), POSE(3, 201, 3), POSE(3, 200, 3), POSE(5, 201, 3),
    POSE(1, 47, 3),  POSE(1, 17, 3),  POSE_END,
};
AnimationFrame D_us_801822B8[] = {POSE(128, 208, 1), POSE_END};
AnimationFrame D_us_801822C0[] = {POSE(128, 209, 3), POSE_END};
AnimationFrame D_us_801822C8[] = {POSE(128, 210, 4), POSE_END};
AnimationFrame D_us_801822D0[] = {POSE(128, 17, 0), POSE_END};
AnimationFrame D_us_801822D8[] = {
    POSE(2, 24, 1),   POSE(2, 135, 2),   POSE(2, 136, 2),  POSE(1, 66, 3),
    POSE(8, 137, 10), POSE(16, 138, 10), POSE(8, 137, 10), POSE(2, 66, 3),
    POSE(2, 65, 3),   POSE(2, 17, 3),    POSE_END,
};
AnimationFrame D_us_80182304[] = {
    POSE(22, 140, 17),
    POSE(128, 141, 17),
    POSE_END,
};
AnimationFrame D_us_80182310[] = {
    POSE(3, 27, 4), POSE(3, 26, 4), POSE(3, 25, 4), POSE(48, 24, 2), POSE_END,
};
AnimationFrame D_us_80182324[] = {
    POSE(1, 155, 4),
    POSE(1, 156, 4),
    POSE(16, 155, 4),
    POSE_END,
};
AnimationFrame D_us_80182334[] = {
    POSE(2, 164, 0),   POSE(2, 165, 0), POSE(1, 164, 0), POSE(1, 165, 0),
    POSE(13, 164, 0),  POSE(2, 166, 0), POSE(3, 167, 0), POSE(2, 166, 0),
    POSE(128, 166, 0), POSE(2, 38, 0),  POSE_END,
};
AnimationFrame D_us_80182360[] = {
    POSE(1, 8, 0),   POSE(1, 56, 0),   POSE(1, 146, 0), POSE(1, 147, 0),
    POSE(1, 148, 0), POSE(1, 149, 0),  POSE(1, 150, 0), POSE(1, 151, 0),
    POSE(1, 148, 0), POSE(1, 149, 0),  POSE(1, 150, 0), POSE(1, 151, 0),
    POSE(1, 147, 0), POSE(1, 148, 0),  POSE(1, 149, 0), POSE(1, 150, 0),
    POSE(1, 151, 0), POSE(16, 146, 0), POSE(2, 55, 0),  POSE(1, 144, 0),
    POSE(2, 145, 0), POSE(3, 144, 0),  POSE(4, 145, 0), POSE(12, 144, 0),
    POSE(4, 16, 0),  POSE_END,
};
AnimationFrame D_us_801823C8[] = {
    POSE(4, 162, 1), POSE(1, 168, 1),  POSE(2, 169, 1), POSE(24, 168, 1),
    POSE(4, 172, 1), POSE(1, 170, 1),  POSE(2, 171, 1), POSE(24, 170, 1),
    POSE(8, 172, 1), POSE(5, 173, 1),  POSE(4, 172, 1), POSE(3, 173, 1),
    POSE(2, 174, 1), POSE(2, 173, 1),  POSE(1, 174, 1), POSE(1, 175, 1),
    POSE(1, 174, 1), POSE(12, 175, 1), POSE(1, 176, 1), POSE(2, 177, 1),
    POSE(1, 178, 1), POSE(1, 179, 1),  POSE(1, 180, 1), POSE(1, 181, 1),
    POSE(1, 180, 1), POSE(1, 179, 1),  POSE(1, 178, 1), POSE(48, 176, 1),
    POSE_END,
};
AnimationFrame D_us_8018243C[] = {
    POSE(5, 19, 0),    POSE(1, 26, 0),    POSE(1, 25, 0),   POSE(6, 125, 0),
    POSE(131, 126, 0), POSE(128, 126, 0), POSE(128, 25, 0), POSE_END,
};
AnimationFrame D_us_8018245C[] = {POSE(12, 25, 0), POSE_END};
AnimationFrame D_us_80182464[] = {POSE(6, 26, 0), POSE_END};
AnimationFrame D_us_8018246C[] = {
    POSE(2, 55, 1),  POSE(1, 144, 1), POSE(2, 145, 1), POSE(3, 144, 1),
    POSE(4, 145, 1), POSE(5, 145, 1), POSE(5, 144, 1), POSE(5, 145, 1),
    POSE(5, 145, 1), POSE(5, 144, 1), POSE(5, 145, 1), POSE(12, 144, 1),
    POSE(16, 38, 1), POSE_END,
};
FrameProperty D_us_801824A4[] = {
    {0, 0, 0, 0},   {1, 3, 6, 20},   {2, 5, 7, 12},   {3, 12, 8, 12},
    {0, -1, 6, 16}, {0, 1, 8, 8},    {0, -5, 7, 5},   {-64, -88, 0, 0},
    {-4, 0, 6, 17}, {0, 0, 9, 16},   {-1, 17, 12, 7}, {-7, 10, 8, 5},
    {-2, 6, 8, 8},  {-6, 6, 7, 17},  {4, 6, 10, 9},   {-3, 3, 9, 20},
    {0, 8, 8, 8},   {-1, 10, 12, 7},
};

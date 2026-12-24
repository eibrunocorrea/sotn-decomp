// SPDX-License-Identifier: AGPL-3.0-or-later
#include "te1.h"

#define EntitySpectralSword EntitySpectralSwordNO2
#define EntitySpectralSwordAura EntitySpectralSwordNO2Aura
#define g_EInitSpectralSwordAura g_EInitSpectralSwordNO2Aura
#define g_EInitSpectralSword g_EInitSpectralSwordNO2
#define PAL_UNK_242 (PAL_SPECTRAL_SWORD + 1)
#define E_UNK_3F E_SPECTRAL_SWORD_NO2_AURA

extern EInit g_EInitSpectralSwordNO2;
extern EInit g_EInitSpectralSwordNO2Aura;
extern EInit g_EInitPoltergeist;

#include "../e_spectral_sword_no2.h"

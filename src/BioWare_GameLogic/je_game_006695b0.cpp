// Function: je_game_006695b0
// Address:  0x006695b0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:25:36.077Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006695b0
/*
 * Notes:
 * Role & Subsystem:
 * CGameControlState::SetNormalizedValue is a clamped floating-point setter in BioWare_GameLogic.cpp (called from several gameplay and rendering controllers) that clamps an input scalar to the closed unit interval [0.0f, 1.0f] and stores the result into the float member at offset +0x290.
 * 
 * Parameters & Layout:
 * - this (ECX): CGameControlState* (__thiscall, callee-cleaned 4 bytes).
 *   - +0x290 (m_fNormalizedValue): float field holding the clamped [0.0f, 1.0f] value.
 * - fValue ([esp+0x4]): float input value to clamp.
 * 
 * Algorithm & Side Effects:
 * Evaluates AURORA_MIN(AURORA_MAX(fValue, 0.0f), 1.0f):
 * - If fValue <= 0.0f (or NaN), stores 0.0f (0x00000000) to m_fNormalizedValue.
 * - Else if fValue < 1.0f, stores fValue directly to m_fNormalizedValue.
 * - Else (fValue >= 1.0f), stores 1.0f (0x3F800000) to m_fNormalizedValue.
 * 
 * Compiler Codegen Notes:
 * Using nested MIN/MAX ternary macros (AURORA_MIN(AURORA_MAX(fValue, 0.0f), 1.0f)) rather than hand-written nested if/else statements causes MSVC 7.1 (/O2) to constant-fold the (0.0f < 1.0f) branch and lay out the three tail-duplicated stores in exact binary order: in-range copy (mov eax, [esp+0x4]; mov [ecx+0x290], eax; ret 4), lower clamp (mov [ecx+0x290], 0x0; ret 4), and upper clamp (mov [ecx+0x290], 0x3F800000; ret 4), with exact x87 comparisons test ah, 0x41 / jne and test ah, 0x5 / jp.
 */

#include "je_common.h"

#define AURORA_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define AURORA_MIN(a, b) (((a) < (b)) ? (a) : (b))

class CGameControlState {
public:
    unsigned char m_pad000[0x290];
    float m_fNormalizedValue;

    void SetNormalizedValue(float fValue);
};

void CGameControlState::SetNormalizedValue(float fValue) {
    m_fNormalizedValue = AURORA_MIN(AURORA_MAX(fValue, 0.0f), 1.0f);
}

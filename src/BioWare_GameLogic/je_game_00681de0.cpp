// Function: je_game_00681de0
// Address:  0x00681de0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:32:11.798Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681de0
/*
 * Notes:
 * Role & Subsystem:
 * Lower-bound-clamped floating-point setter (CCameraController::SetMinDistance) in BioWare_GameLogic.cpp. Stores a single-precision float parameter at object offset +0x310 and enforces a minimum floor of 3.0f.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 1 stack argument, ret 0x4).
 * - fDistance (float, [esp+0x4]): requested floating-point value.
 * - Struct offset +0x310: m_fMinDistance (float) — target floating-point member updated by this setter.
 * 
 * Algorithm & Edge Cases:
 * Writes fDistance into m_fMinDistance, then checks `if (fDistance < 3.0f)` and overwrites m_fMinDistance with 3.0f (`0x40400000` IEEE-754) if below the threshold. Because `test ah, 0x5; jp` branches on both `>= 3.0f` and unordered (NaN), a NaN input is stored as-is without being clamped to 3.0f.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2) loads `fDistance` into both x87 `ST(0)` (`fld`) and integer `EAX` (`mov`) to perform the `fcomp` against the 3.0f constant while interleaving the bit-exact integer store `mov DWORD PTR [ecx+0x310], eax` before `fnstsw ax; test ah, 0x5; jp`. On the clamped path, it writes the immediate IEEE-754 constant `0x40400000` directly to `[ecx+0x310]`.
 */

#include "je_common.h"

class CCameraController {
public:
    uint8_t m_pad00[0x310];
    float m_fMinDistance;

    void SetMinDistance(float fDistance);
};

void CCameraController::SetMinDistance(float fDistance) {
    this->m_fMinDistance = fDistance;
    if (fDistance < 3.0f) {
        this->m_fMinDistance = 3.0f;
    }
}

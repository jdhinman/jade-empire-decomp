// Function: je_game_0050f930
// Address:  0x0050f930 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:46:30.925Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050f930
/*
 * Notes:
 * Role & Subsystem:
 * CGameEffect::SetFloat sets one of the four floating-point parameter slots on a BioWare Aurora gameplay effect object (originally .\cgameeffect.cpp, line 372 / 0x174). Gameplay effects (buffs, debuffs, damage-over-time, speed/stat modifiers, etc.) store typed payload parameters in fixed-size inline arrays on CGameEffect.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CGameEffect* with m_fFloatList[4] (float[4]) at byte offset 0x58.
 * - nIndex (int, stack arg 1): zero-based slot index in [0, 3].
 * - fValue (float, stack arg 2, callee-cleaned via ret 0x8): floating-point value to store into m_fFloatList[nIndex].
 * - g_pExoBase (CExoBase* at global address 0x76c588): global Aurora base singleton whose m_pExoDebug (CExoDebug*, offset 0x08) handles runtime assertion logging.
 * 
 * Algorithm & Side Effects:
 * 1. Validates nIndex against the fixed 4-element bounds (nIndex < 0 || nIndex >= 4).
 * 2. If out of range, invokes g_pExoBase->m_pExoDebug->Assert(0x174, ".\cgameeffect.cpp", 0) to log/trigger a debug assertion.
 * 3. Writes fValue into this->m_fFloatList[nIndex] (at [this + nIndex*4 + 0x58]).
 * 
 * Edge Cases & Invariants:
 * The assertion is non-aborting in release builds and does not return early on an out-of-range index; callers must supply nIndex in 0..3 to avoid writing outside m_fFloatList.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), __thiscall saves nIndex in ESI and this in EDI, checks test esi, esi / jl and cmp esi, 4 / jl around the assertion call, and copies the float argument via x87 fld DWORD PTR [esp+0x10] / fstp DWORD PTR [edi+esi*4+0x58] before popping EDI/ESI and returning with ret 0x8.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CGameEffect {
public:
    uint8_t m_pad00[0x58];
    float m_fFloatList[4];

    void SetFloat(int nIndex, float fValue);
};

void CGameEffect::SetFloat(int nIndex, float fValue) {
    if (nIndex < 0 || nIndex >= 4) {
        g_pExoBase->m_pExoDebug->Assert(0x174, ".\\cgameeffect.cpp", 0);
    }
    m_fFloatList[nIndex] = fValue;
}

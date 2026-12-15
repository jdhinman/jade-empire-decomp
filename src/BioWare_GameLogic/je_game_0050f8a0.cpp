// Function: je_game_0050f8a0
// Address:  0x0050f8a0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:21:51.181Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050f8a0
/*
 * Notes:
 * Sets one of the 8 integer parameter slots on a gameplay effect (`CGameEffect::SetInteger`, `BioWare_GameLogic.cpp` / `.\cgameeffect.cpp` line 346, VA 0x0050f8a0, 68 bytes, __thiscall void).
 * 
 * Parameters & layout:
 * - `this` (ECX): `CGameEffect` instance holding an 8-element `int m_nParamInteger[8]` array starting at offset +0x38 (spanning +0x38..+0x57).
 * - `nIndex` ([esp+4]): Zero-based parameter slot index (valid range 0..7).
 * - `nValue` ([esp+8]): 32-bit integer value to store in `m_nParamInteger[nIndex]`.
 * 
 * Algorithm & edge cases:
 * - Validates `nIndex` against `[0, 8)`. If `nIndex < 0` or `nIndex >= 8`, invokes `g_pExoBase->m_pExoDebug->Assert(346, ".\\cgameeffect.cpp", 0)` via `g_pExoBase` (global at 0x0076c588, `m_pExoDebug` at +0x8, `Assert` at 0x006531f0).
 * - Regardless of whether the assert returns, unconditionally writes `m_nParamInteger[nIndex] = nValue` (no clamping or early return, so out-of-bounds indices corrupt adjacent `CGameEffect` fields if asserts are non-fatal).
 * 
 * Codegen details:
 * - Preserves `nIndex` in `esi` and `this` in `edi` across the `Assert` call. MSVC 7.1 `/O2` tail-duplicates the post-branch store and epilogue (`mov ecx/edx, [esp+0x10]; mov [edi+esi*4+0x38], ecx/edx; pop edi; pop esi; ret 8`), using `ecx` on the assert path and `edx` on the fast path.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CGameEffect {
public:
    unsigned char m_pad00[0x38];
    int m_nParamInteger[8];

    void SetInteger(int nIndex, int nValue);
};

void CGameEffect::SetInteger(int nIndex, int nValue) {
    if (nIndex < 0 || nIndex >= 8) {
        g_pExoBase->m_pExoDebug->Assert(346, ".\\cgameeffect.cpp", 0);
    }
    m_nParamInteger[nIndex] = nValue;
}

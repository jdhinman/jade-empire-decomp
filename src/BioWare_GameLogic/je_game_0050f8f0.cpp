// Function: je_game_0050f8f0
// Address:  0x0050f8f0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:16:31.200Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050f8f0
/*
 * Notes:
 * Subsystem & Role:
 * `CGameEffect::GetFloat` (`BioWare_GameLogic.cpp`, original source `.\cgameeffect.cpp` line 359 / `0x167`, VA `0x0050f8f0`, 51 bytes) is a `__thiscall` accessor on `CGameEffect` that returns one of the four floating-point parameter slots stored in an Aurora engine game effect. It is called from six effect-handling sites (`0x00505f20`, `0x00507060`, `0x0050c260`, `0x0050cca0`, `0x0050cd30`, `0x0050cd80`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `edi`): `CGameEffect*` instance.
 *   - `+0x58`: `float m_fFloat[4]` — inline array of 4 float parameter slots (`0..3`).
 * - `int nIndex` (`[esp+0x4]`, saved in `esi`): 0-based index into `m_fFloat`.
 * - Global `g_pExoBase` (`0x0076c588`): `CExoBase*` holding `CExoDebug* m_pExoDebug` at `+0x08`, whose `Assert(int nLine, const char* pszFile, const char* pszMessage)` is at `0x006531f0`.
 * 
 * Algorithm & Edge Cases:
 * 1. Checks whether `nIndex < 0 || nIndex >= 4`.
 * 2. If out of range, invokes `g_pExoBase->m_pExoDebug->Assert(359, ".\\cgameeffect.cpp", 0)`. Note that execution still falls through to index `m_fFloat[nIndex]` after the assertion returns (no clamping or fallback value).
 * 3. Loads `m_fFloat[nIndex]` onto x87 `ST(0)` via `fld DWORD PTR [edi+esi*4+0x58]` and returns (`ret 0x4`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (`/O2`) preserves `nIndex` in `esi` and `this` in `edi` across the conditional `CExoDebug::Assert` call, keeping the signed range check as `test esi, esi; jl` followed by `cmp esi, 4; jl`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug; // +0x08
};

extern CExoBase* g_pExoBase;

class CGameEffect {
public:
    uint8_t m_pad00[0x58];
    float m_fFloat[4]; // +0x58

    float GetFloat(int nIndex);
};

float CGameEffect::GetFloat(int nIndex) {
    if (nIndex < 0 || nIndex >= 4) {
        g_pExoBase->m_pExoDebug->Assert(0x167, ".\\cgameeffect.cpp", 0);
    }
    return m_fFloat[nIndex];
}

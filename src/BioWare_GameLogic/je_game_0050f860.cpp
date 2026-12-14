// Function: je_game_0050f860
// Address:  0x0050f860 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:15:15.204Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050f860
/*
 * Notes:
 * CGameEffect::GetInteger (0x0050f860, 51 bytes, BioWare_GameLogic.cpp / cgameeffect.cpp) retrieves an integer parameter from a BioWare Aurora/Odyssey `CGameEffect` object's 8-element integer parameter array, logging a `CExoDebug::Assert` diagnostic when the requested index is out of range.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CGameEffect` instance.
 *   - `+0x38` (`m_nParamInteger[8]`): Fixed-size array of eight 32-bit signed integer effect parameters (32 bytes total, `+0x38`..`+0x57`).
 * - `nIndex` ([esp+0x4]): Zero-based parameter slot index (valid range `0 <= nIndex < 8`).
 * - Global `g_pExoBase` (`0x0076c588`): Global `CExoBase` singleton providing `m_pcExoDebug` at `+0x08`.
 * 
 * Algorithm & Side Effects:
 * Checks `nIndex < 0 || nIndex >= 8`. If out of bounds, calls `g_pExoBase->m_pcExoDebug->Assert(0x14c, ".\\cgameeffect.cpp", NULL)` (`0x006531f0`, line 332). Regardless of whether the assertion fires, returns `m_nParamInteger[nIndex]`. Frequently invoked by effect application and gameplay handlers (including `0x004e0d90`, `0x00505a80`, `0x00505f20`, `0x00507060`, `0x005075e0`, and `0x00507710`).
 * 
 * Edge Cases & Codegen:
 * Because `CExoDebug::Assert` is non-fatal in release builds, an out-of-range index still performs the indexed load `[edi+esi*4+0x38]`. Under MSVC 7.1 `/O2`, saving `nIndex` in `esi` and `this` in `edi` across the conditional assert call yields a single shared indexed return, matching all 18 instructions and 51 bytes.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* pFileName, const char* pMessage);
};

class CExoBase {
public:
    uint32_t   m_nReserved0;
    uint32_t   m_nReserved4;
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

class CGameEffect {
public:
    uint8_t m_pad00[0x38];
    int     m_nParamInteger[8];

    int GetInteger(int nIndex);
};

int CGameEffect::GetInteger(int nIndex) {
    if (nIndex < 0 || nIndex >= 8) {
        g_pExoBase->m_pcExoDebug->Assert(0x14c, ".\\cgameeffect.cpp", 0);
    }
    return m_nParamInteger[nIndex];
}

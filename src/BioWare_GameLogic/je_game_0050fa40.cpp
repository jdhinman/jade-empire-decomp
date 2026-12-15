// Function: je_game_0050fa40
// Address:  0x0050fa40 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:50:18.773Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fa40
/*
 * Notes:
 * CGameEffect::SetString(int nIndex, const CEffectString& sValue) (0x0050fa40, 64 B) sets one of six string parameter slots on a game effect instance, defined in cgameeffect.cpp (line 424 / 0x1a8) in the BioWare game logic subsystem.
 * 
 * Parameters & Key Struct Offsets (`CGameEffect`, `this` in ECX via `__thiscall`, 2 stack args `ret 0x8`):
 * - `nIndex` (`[esp+0x8]` after `push esi`): Zero-based string slot index in range `[0, 5]`.
 * - `sValue` (`[esp+0x10]` after `push esi; push edi`): Const reference/pointer to the 12-byte string object (`m_sString`, `m_nBufferLength`, `m_nStringLength`) to copy into the slot.
 * - `CGameEffect +0x68` (`CEffectString m_aStrings[6]`): Fixed-size array of six 12-byte string objects (stride 0x0c, spanning `+0x68..+0xaf`).
 * 
 * Algorithm & Side Effects:
 * 1. Validates `0 <= nIndex < 6`. If `nIndex < 0 || nIndex >= 6`, reports an assertion via `g_pExoBase->m_pExoDebug->Assert(0x1a8, ".\\cgameeffect.cpp", NULL)` (`g_pExoBase` at 0x76c588, `m_pExoDebug` at +0x8, `Assert` at 0x6531f0).
 * 2. Computes `&m_aStrings[nIndex]` (`this + 0x68 + nIndex * 12`) and invokes `CExoString::operator=` (0x653700) to copy `sValue` into the target slot.
 * 
 * Edge Cases & Compiler Codegen:
 * - Because `Assert` is non-fatal when logging, an out-of-range `nIndex` still proceeds to index `m_aStrings[nIndex]`.
 * - MSVC 7.1 `/O2 /Oy` preserves `nIndex` in `esi` and `this` in `edi`, multiplying `nIndex * 12` via `lea edx, [esi+esi*2]; lea ecx, [edi+edx*4+0x68]` with 0 stack delta.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint32_t m_pad00[2];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CEffectString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    CEffectString& operator=(const CEffectString& other);
};

class CGameEffect {
public:
    uint8_t m_pad00[0x68];
    CEffectString m_aStrings[6];

    void SetString(int nIndex, const CEffectString& sValue);
};

void CGameEffect::SetString(int nIndex, const CEffectString& sValue) {
    if (nIndex < 0 || nIndex >= 6) {
        g_pExoBase->m_pExoDebug->Assert(0x1A8, ".\\cgameeffect.cpp", 0);
    }
    m_aStrings[nIndex] = sValue;
}

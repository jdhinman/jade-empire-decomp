// Function: je_game_0050f970
// Address:  0x0050f970 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:37:42.793Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050f970
/*
 * Notes:
 * CGameEffect::GetObjectID(int nIndex) is a bounds-checked element accessor on BioWare's Aurora Engine game effect object (source path .\cgameeffect.cpp, assertion at line 0x181 / 385).
 * 
 * Struct layout and parameters:
 * - this (ECX): CGameEffect instance.
 *   - +0xb0 (uint32_t m_aObjectIDs[4]): fixed-size 4-element array of 32-bit object IDs / handles associated with the effect.
 * - nIndex ([esp+0x4]): zero-based slot index expected in the half-open range [0, 4).
 * - g_pExoBase (0x0076c588): global engine base pointer; g_pExoBase->m_pExoDebug (+0x08) provides the Assert(int nLine, const char* szFile, const char* szMessage) diagnostic method (0x006531f0).
 * 
 * Algorithm and edge cases:
 * Validates that 0 <= nIndex < 4. If nIndex is out of range (nIndex < 0 or nIndex >= 4), reports a non-fatal debug assertion via g_pExoBase->m_pExoDebug->Assert(0x181, ".\\cgameeffect.cpp", NULL), then still computes and returns the reference &m_aObjectIDs[nIndex] (callers must supply a valid index in release builds to avoid out-of-bounds access).
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) preserves nIndex in ESI and this in EDI across the conditional Assert call, then computes the returned reference address in a single lea eax, [edi+esi*4+0xb0] before popping EDI/ESI and returning with ret 4.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug; // +0x08
};

extern CExoBase* g_pExoBase;

class CGameEffect {
public:
    uint8_t m_pad00[0xb0];
    uint32_t m_aObjectIDs[4]; // +0xb0

    uint32_t& GetObjectID(int nIndex);
};

uint32_t& CGameEffect::GetObjectID(int nIndex) {
    if (nIndex < 0 || nIndex >= 4) {
        g_pExoBase->m_pExoDebug->Assert(0x181, ".\\cgameeffect.cpp", 0);
    }
    return m_aObjectIDs[nIndex];
}

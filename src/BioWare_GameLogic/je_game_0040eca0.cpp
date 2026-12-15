// Function: je_game_0040eca0
// Address:  0x0040eca0 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:49:01.624Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0040eca0
/*
 * Notes:
 * CGameObject::GetFlagBit (0x0040eca0, BioWare_GameLogic.cpp, originally inline in cgameobject.h:90) is a 64-byte __thiscall accessor that reads a single flag bit from a CGameObject's bitfield with a bounds assertion.
 * 
 * Parameters & Layout:
 * - Implicit `this` in ECX points to `CGameObject`, with its 32-bit flag word array `m_nBitFlags` starting at offset `+0x4`.
 * - Takes one stack argument `uint32_t nBit` at `[esp+0x4]`, cleaned by the callee via `ret 0x4`.
 * - Global `g_pExoBase` (0x0076c588) holds `CExoDebug* m_pExoDebug` at offset `+0x8`, whose `Assert(int nLine, const char* szFile, const char* szMessage)` resides at 0x006531f0.
 * 
 * Algorithm & Edge Cases:
 * - Bounds-checks the byte index `(nBit >> 3) >= 4` (i.e., `nBit >= 32`). If out of range, invokes `g_pExoBase->m_pExoDebug->Assert(90, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", NULL)` and continues execution.
 * - Extracts the bit via `(m_nBitFlags[nBit >> 5] >> (nBit & 0x1f)) & 1`, returning 0 or 1 in EAX.
 * 
 * Codegen Notes:
 * - MSVC 7.1 optimizes `(nBit >> 3) >= 4` into `mov eax, esi; and al, 0xf8; cmp eax, 0x20; jb` by masking off the low 3 bits instead of shifting right.
 * - Uses `esi` for `nBit` and `edi` for `this` with zero stack frame (`stack_delta == 0`).
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug; // +0x8
};

extern CExoBase* g_pExoBase;

class CGameObject {
public:
    unsigned char m_pad00[0x4];
    uint32_t m_nBitFlags[1]; // +0x4

    int GetFlagBit(uint32_t nBit);
};

int CGameObject::GetFlagBit(uint32_t nBit)
{
    if ((nBit >> 3) >= 4) {
        g_pExoBase->m_pExoDebug->Assert(90, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", 0);
    }
    return (m_nBitFlags[nBit >> 5] >> (nBit & 0x1f)) & 1;
}

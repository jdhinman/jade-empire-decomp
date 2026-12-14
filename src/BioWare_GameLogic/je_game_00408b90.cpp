// Function: je_game_00408b90
// Address:  0x00408b90 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:26:47.640Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408b90
/*
 * Notes:
 * CGameEntryInfo::operator= (0x00408b90, 53 bytes, BioWare_GameLogic.cpp) is a __thiscall copy-assignment operator (or copy constructor) for a 0x50-byte game-logic entry descriptor containing four 32-bit header fields followed by a fixed 64-byte character buffer.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): destination `CGameEntryInfo` object (returned as `CGameEntryInfo&` in EAX).
 * - `rhs` (`[esp+0x4]`): `const CGameEntryInfo&` source object to copy from.
 * - `+0x00..+0x0f`: four 32-bit scalar fields (`m_nField00`, `m_nField04`, `m_nField08`, `m_nField0C`).
 * - `+0x10..+0x4f`: `char m_szName[0x40]` (64-byte fixed string buffer).
 * 
 * Algorithm & Edge Cases:
 * - Copies the four 32-bit fields sequentially from `rhs` to `*this`, then calls CRT `strncpy(m_szName, rhs.m_szName, 0x40)` (`0x006b2db0`) to copy up to 64 bytes of the string buffer (zero-padding any trailing bytes if `rhs.m_szName` is shorter than 64 bytes, without guaranteeing a trailing NUL if the source is 64 non-NUL chars).
 * - Performs no self-assignment check (`this == &rhs`) and returns `*this`.
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), `this` is saved in `esi`, the four 32-bit copies alternate `ecx`/`edx`, and the fourth store (`mov DWORD PTR [esi+0xc], edx`) is scheduled across the `strncpy` argument setup (`add eax, 0x10; push 0x40; push eax; lea eax, [esi+0x10]; push eax`) immediately before `call strncpy`.
 */

#include "je_common.h"

extern "C" char* __cdecl strncpy(char* pDest, const char* pSrc, size_t nCount);

class CGameEntryInfo {
public:
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    char m_szName[0x40];

    CGameEntryInfo& operator=(const CGameEntryInfo& rhs);
};

CGameEntryInfo& CGameEntryInfo::operator=(const CGameEntryInfo& rhs) {
    m_nField00 = rhs.m_nField00;
    m_nField04 = rhs.m_nField04;
    m_nField08 = rhs.m_nField08;
    m_nField0C = rhs.m_nField0C;
    strncpy(m_szName, rhs.m_szName, 0x40);
    return *this;
}

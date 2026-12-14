// Function: je_crt_00653f20
// Address:  0x00653f20 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:45:20.526Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653f20
/*
 * Notes:
 * Role & Subsystem:
 * Substring search method `CExoString::Find(const CExoString&)` in Engine_Runtime_CRT.cpp (VA 0x00653F20, 46 bytes; called across AI, gameplay, and UI subsystems including 0x00425780, 0x0042F560, 0x00480B10, 0x004B3610, 0x004B6D40, and 0x00525B10). Locates the first occurrence of a substring within an Aurora `CExoString` buffer.
 * 
 * Parameters & Struct Layout:
 * Uses `__thiscall` with `this` in `ECX` and one stack parameter `const CExoStringView& sSubString` (`[esp+0x4]`, `ret 0x4`). Returns the zero-based character index in `EAX`, or `-1` if not found. The string object layout has `char* m_sString` at `+0x00` and `uint32_t m_nBufferLength` at `+0x04`.
 * 
 * Algorithm & Side Effects:
 * Read-only query with no state mutations. First checks whether `this->m_sString` (`[this+0x0]`) is null and whether `sSubString.m_sString` is null; either case returns `-1`. Otherwise calls CRT `strstr(m_sString, sSubString.m_sString)` (VA `0x006B40C0`). If `strstr` returns null, returns `-1`; otherwise returns `pMatch - m_sString`.
 * 
 * Edge Cases & Invariants:
 * Null string buffers are safely handled and return `-1`. If `sSubString.m_sString` points to an empty string (`""`) and `m_sString` is non-null, `strstr` returns `m_sString` and `Find` returns `0`.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) preserves `this` in `ESI`, merges all three failure branches onto a shared `or eax, 0xffffffff; pop esi; ret 0x4` epilogue, and reloads `m_sString` for `sub eax, DWORD PTR [esi]` on the success path (`stack_delta = 0`).
 */

#include "je_common.h"

extern "C" char* __cdecl strstr(const char* sHaystack, const char* sNeedle);

class CExoStringView {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    int FindSubstring(const CExoStringView& sSubString);
};

int CExoStringView::FindSubstring(const CExoStringView& sSubString)
{
    if (m_sString == 0 || sSubString.m_sString == 0)
    {
        return -1;
    }

    char* pMatch = strstr(m_sString, sSubString.m_sString);
    if (pMatch == 0)
    {
        return -1;
    }

    return static_cast<int>(pMatch - m_sString);
}

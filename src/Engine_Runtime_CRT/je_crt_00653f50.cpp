// Function: je_crt_00653f50
// Address:  0x00653f50 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:44:47.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653f50
/*
 * Notes:
 * Searches a `CExoString` buffer for the first occurrence of a single-byte character, returning its zero-based index or `-1` if absent (`CExoString::Find(char)` in `Engine_Runtime_CRT.cpp`).
 * 
 * Parameters & Layout:
 * - `this` (`CExoString*`, in `ecx`): Aurora string object with `m_sString` (`char*` at `+0x0`) and `m_nBufferLength` (`uint32_t` at `+0x4`).
 * - `cChar` (`char`, `[esp+0x4]`): target character to locate.
 * - Return value (`int`, in `eax`): zero-based index of the first matching byte, or `-1` (`0xffffffff`) if `m_sString` is null or `cChar` is not found before `'\0'`.
 * 
 * Algorithm & Side Effects:
 * - Pure read-only linear scan with no allocations or mutations.
 * - Guards against a null `m_sString`, then iterates `nPos` from `0` while `m_sString[nPos] != '\0'`, returning `nPos` on the first match.
 * 
 * Edge Cases & Invariants:
 * - Null or empty strings (`""`) safely return `-1`.
 * - Searching for `'\0'` returns `-1` because the loop exits before comparing the terminator.
 * - Assumes NUL-terminated `m_sString`; `m_nBufferLength` is unused.
 * 
 * Codegen Notes:
 * - Under `/O2 /G7`, MSVC 7.1 keeps `m_sString` in `esi` and `cChar` in `dl`, pre-loads `m_sString[0]` into `cl`, advances with `mov cl, [esi+eax+1]` + `add eax, 1`, and shares a single `or eax, -1` exit for null and not-found paths.
 */

#include "je_common.h"

class CExoStringHelper {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    int Find(char cChar);
};

int CExoStringHelper::Find(char cChar)
{
    if (m_sString == 0)
    {
        return -1;
    }

    int nPos = 0;
    while (m_sString[nPos] != '\0')
    {
        if (m_sString[nPos] == cChar)
        {
            return nPos;
        }
        nPos++;
    }

    return -1;
}

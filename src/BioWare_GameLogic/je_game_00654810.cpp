// Function: je_game_00654810
// Address:  0x00654810 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:23:28.289Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654810
/*
 * Notes:
 * Equality comparison operator (`CExoLocString::operator==`) in `BioWare_GameLogic.cpp` (VA 0x00654810, 39 bytes), called across five gameplay and animation sites (0x00423a20, 0x00426640, 0x0045a640, 0x004a8410, and 0x004fea90) to compare two BioWare Aurora localized strings.
 * 
 * Calling convention & layout: Standard `__thiscall` (`this` in `ECX`) taking one stack parameter `const CExoLocString& rOther` at `[esp+0x4]` and cleaning 4 bytes on return (`ret 0x4`). Within `CExoLocString`, bytes `+0x0..+0xb` hold the embedded localized-string list state and offset `+0xc` stores the 32-bit TLK string reference `m_nStringRef` (`-1` / `0xffffffff` indicates no TLK strref and fallback to embedded per-language strings).
 * 
 * Algorithm & side effects: Pure read-only comparison with no side effects. Compares `this->m_nStringRef` against `rOther.m_nStringRef`. If they differ, returns `0` immediately. If they match and are not `-1`, returns `1` without inspecting embedded strings. When both have `m_nStringRef == -1`, delegates via tail-call to `CompareEmbeddedStrings(rOther)` (VA 0x00653860) to compare the embedded localized string lists.
 * 
 * Edge cases & invariants: Assumes `rOther` is a valid non-null reference. When two `CExoLocString` instances share a valid TLK `m_nStringRef != -1`, any differing embedded strings are intentionally ignored in favor of the TLK key match.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), structuring the outer check as `if (m_nStringRef == rOther.m_nStringRef)` emits `jne` to the trailing `xor eax, eax; ret 0x4`, an inline `mov eax, 1; ret 0x4` for the `!= -1` fast path, and sibling tail-call optimization (`mov DWORD PTR [esp+0x4], edx; jmp 0x00653860`) for the embedded-string comparison.
 */

#include "je_common.h"

class CExoLocString {
public:
    uint8_t m_aListData[0xc];
    int32_t m_nStringRef;

    int32_t CompareEmbeddedStrings(const CExoLocString& rOther);
    int32_t operator==(const CExoLocString& rOther);
};

int32_t CExoLocString::operator==(const CExoLocString& rOther) {
    if (m_nStringRef == rOther.m_nStringRef) {
        if (m_nStringRef != -1) {
            return 1;
        }
        return CompareEmbeddedStrings(rOther);
    }
    return 0;
}

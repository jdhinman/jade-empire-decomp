// Function: je_res_00699370
// Address:  0x00699370 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:20.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00699370
/*
 * Notes:
 * CResourceScripting::sub_00699370 (je_res_00699370, Resource_Scripting.cpp, VA 0x00699370, 88 bytes) is a __thiscall method taking (int32_t idx, int32_t val) with callee cleanup (ret 0x8). It computes the 1-based match ordinal `count = m_pOffsets[idx] - val`, increments `count` if `m_pEntries[idx].Equals(...)` (je_crt_006539e0) returns nonzero (`test eax, eax; je`), and scans `m_pArray[0..m_nCount-1]` for the `count`-th element equal to `target = m_pTypes[idx]`, returning its 0-based index or `-1`. Struct offsets on `this`: +0x3c `int32_t* m_pTypes`, +0x44 `int32_t* m_pOffsets`, +0x48 `ScriptEntry* m_pEntries` (12-byte element stride scaled via `idx * 3 * 4`), +0x50 `int32_t m_nCount`, +0x54 `int32_t* m_pArray`. Using a 32-bit `int32_t` return on `ScriptEntry::Equals` produces `test eax, eax` instead of `test al, al`, and MSVC 2003 /O2 schedules lazy callee-save pushes (`ebx`, `esi`, `edi`) and strength-reduced pointer/index iteration (`inc eax; add esi, 4`) identically to the target. Edge cases: if `m_nCount <= 0` (`test ecx, ecx; jle`), if `count <= 0` initially (requiring wrap-around or never hitting `--count == 0`), or if fewer than `count` occurrences of `target` exist in `m_pArray`, the function returns `-1`.
 */

#include "je_common.h"

struct ScriptEntry {
    CExoString name;
    uint32_t flags;
    int32_t Equals(const char* str);
};

struct CResourceScripting {
    uint32_t m_pad00[15];
    int32_t* m_pTypes;
    uint32_t m_pad40;
    int32_t* m_pOffsets;
    ScriptEntry* m_pEntries;
    uint32_t m_pad4C;
    int32_t m_nCount;
    int32_t* m_pArray;

    int32_t sub_00699370(int32_t idx, int32_t val);
};

int32_t CResourceScripting::sub_00699370(int32_t idx, int32_t val) {
    int32_t count = m_pOffsets[idx] - val;
    if (m_pEntries[idx].Equals("")) {
        count++;
    }
    int32_t target = m_pTypes[idx];
    for (int32_t i = 0; i < m_nCount; ++i) {
        if (m_pArray[i] == target && --count == 0) {
            return i;
        }
    }
    return -1;
}

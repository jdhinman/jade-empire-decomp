// Function: je_crt_005299c0
// Address:  0x005299c0 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:48.764Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005299c0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall linear search method (VA 0x005299C0, 84 bytes, 0 stack args, this in ECX) on a table/container struct. Struct offsets: +0x70 holds m_pEntries (pointer to contiguous array of 0x1B4 / 436-byte RuntimeEntry elements), +0x74 holds a 4-byte capacity/padding field, and +0x78 holds signed 32-bit m_nCount. For each index i from 0 to m_nCount - 1, it calls member predicate je_ui_00527f90(RuntimeEntry*) with ECX=this and returns &m_pEntries[i] on the first non-zero result (tested via `test eax, eax`). Codegen rationale: MSVC .NET 2003 (/O2 /Ob2 /Oy) strength-reduces the loop pointer increment to `ebx += 0x1B4` while keeping `esi = i`, then on the early-return block (L26-L39) reloads `[edi+0x70]` and computes `i * 436` (`109 * 4`) via shifts/subs (`lea ecx,[esi*8]`, `sub/add` sequence, `lea eax,[edx+ecx*4]`). Edge cases: when m_nCount <= 0 (`jle L21`) or no entry satisfies the predicate, returns 0 (NULL).
 */

#include "je_common.h"

struct RuntimeEntry {
    uint8_t m_data[0x1b4];
};

struct RuntimeTable {
    uint8_t m_pad00[0x70];
    RuntimeEntry* m_pEntries;
    int32_t m_nCapacity;
    int32_t m_nCount;

    int32_t IsEntryActive(RuntimeEntry* entry);
    RuntimeEntry* sub_005299c0();
};

RuntimeEntry* RuntimeTable::sub_005299c0() {
    for (int32_t i = 0; i < m_nCount; ++i) {
        if (IsEntryActive(&m_pEntries[i])) {
            return &m_pEntries[i];
        }
    }
    return 0;
}

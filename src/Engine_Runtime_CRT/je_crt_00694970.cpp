// Function: je_crt_00694970
// Address:  0x00694970 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:38.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694970
/*
 * Notes:
 * Purpose: Pops a 32-bit value whose type tag equals 4 from the top of an embedded typed stack/array member (CSub at this+0x190), storing the value into *out, removing the top slot via je_crt_00694770 (CSub::Remove(int)), and returning 1 on success or 0 on failure. Struct Offsets: COuter+0x190 embeds CSub: CSub+0x00 (COuter+0x190) is signed int m_nCount; CSub+0x04..0x08 (8 bytes) are capacity/metadata padding; CSub+0x0c (COuter+0x19c) is char* m_pTypes (1-byte type tag array); CSub+0x10 (COuter+0x1a0) is uint32_t* m_pValues (4-byte payload array). ABI & Codegen: __thiscall (ECX=this, 1 stack arg out, callee cleanup ret 0x4). Reading int n = m_sub.m_nCount into a local and using two early returns (if (n <= 0) return 0; and if (m_sub.m_pTypes[idx] != 4) return 0;) causes MSVC to hoist lea edx,[ecx+0x190] before jg, keep outer ECX live for +0x19c/+0x1a0, use BL for cmp bl,0x4, and return 0/1 in EAX. Edge Cases: Empty/non-positive count (n <= 0) returns 0 without reading m_pTypes, m_pValues, or writing *out; mismatched top tag (!= 4) leaves *out and stack untouched; assumes valid non-null out pointer when tag == 4.
 */

#include "je_common.h"

struct CSub {
    int m_nCount;
    int m_pad[2];
    char* m_pTypes;
    uint32_t* m_pValues;
    void Remove(int idx);
};

struct COuter {
    uint8_t m_pad[0x190];
    CSub m_sub;
    int sub_00694970(uint32_t* out);
};

int COuter::sub_00694970(uint32_t* out) {
    int n = m_sub.m_nCount;
    if (n <= 0) {
        return 0;
    }
    int idx = n - 1;
    if (m_sub.m_pTypes[idx] != 4) {
        return 0;
    }
    *out = m_sub.m_pValues[idx];
    m_sub.Remove(idx);
    return 1;
}

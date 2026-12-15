// Function: je_res_0065fce0
// Address:  0x0065fce0 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:39:18.275Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065fce0
/*
 * Notes:
 * CResDataTable::OnResourceFreed (Resource_Scripting.cpp, VA 0x0065FCE0) is a virtual CRes lifecycle callback (__thiscall, 0 stack args, returning int) invoked by the Aurora resource manager when an owned resource subclass instance is unloaded or evicted from memory.
 * 
 * Layout and parameters:
 * - `this` (ECX): pointer to the CRes-derived resource object whose base CRes header occupies bytes +0x00..+0x27.
 * - `+0x28` (m_bLoaded): boolean/flag indicating whether the parsed resource state is currently active.
 * - `+0x2C..+0x40`: five 32-bit parsed table/header descriptor fields.
 * - `+0x44` (m_pAllocatedBuffer): heap-allocated buffer owned by the parsed resource.
 * - `+0x48` (m_nDataSize): trailing 32-bit size/count field.
 * 
 * Algorithm and side effects: if `m_bLoaded` (+0x28) is non-zero and `m_pAllocatedBuffer` (+0x44) is non-null, the method releases `m_pAllocatedBuffer` via CRT `operator delete` / `free` (VA 0x006B2306). It then unconditionally clears all nine 32-bit subclass fields from `+0x28` through `+0x48` to zero and returns 1 (success).
 * 
 * Edge cases and invariants: safe to invoke repeatedly or on an unloaded instance because the deallocation is gated on both `m_bLoaded` and a non-null buffer pointer, and every subclass field is reset to zero before returning.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2): `edi` is zeroed once (`xor edi, edi`) and reused across both null/zero comparisons and all nine contiguous stores (`[esi+0x28]` through `[esi+0x48]`), avoiding immediate zero encodings and keeping the routine compact at 62 bytes.
 */

#include "je_common.h"

class CRes {
public:
    unsigned char m_pad00[0x28];
};

class CResDataTable : public CRes {
public:
    int m_bLoaded;
    int m_nHeaderOffset;
    int m_nRowCount;
    int m_nColumnCount;
    int m_pColumnNames;
    int m_pRowOffsets;
    int m_pDataBlock;
    void* m_pAllocatedBuffer;
    int m_nDataSize;

    int OnResourceFreed();
};

int CResDataTable::OnResourceFreed() {
    if (m_bLoaded) {
        if (m_pAllocatedBuffer != 0) {
            delete[] (char*)m_pAllocatedBuffer;
        }
    }
    m_bLoaded = 0;
    m_nHeaderOffset = 0;
    m_nRowCount = 0;
    m_nColumnCount = 0;
    m_pColumnNames = 0;
    m_pRowOffsets = 0;
    m_pDataBlock = 0;
    m_pAllocatedBuffer = 0;
    m_nDataSize = 0;
    return 1;
}

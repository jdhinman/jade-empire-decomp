// Function: je_crt_004f5e70
// Address:  0x004f5e70 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:09:33.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f5e70
/*
 * Notes:
 * Role & Subsystem:
 * CPropertyTable::GetElement25 (VA 0x004f5e70, 50 bytes, __thiscall) is a bounds-checked element accessor invoked by the model/resource setup routine at 0x004f7300. It retrieves slot index 25 (byte offset +0x64) from an Aurora CExoArrayList-style dynamic pointer table, asserting via CExoDebug if the table contains 25 or fewer entries.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> ESI): CPropertyTable pointer.
 *   - +0x00 (int32_t m_nAllocated): allocated capacity.
 *   - +0x04 (int32_t m_nNum): active element count, signed-compared against 25 (0x19).
 *   - +0x08 (int32_t m_nBlockSize): growth block size.
 *   - +0x0C (void** m_pElements): pointer array; index 25 lies at +0x64 (25 * 4 bytes).
 * - Global g_pExoBase (VA 0x0076c588): pointer to CExoBase, whose m_pcExoDebug member sits at +0x08.
 * - Callee CExoDebug::Assert (VA 0x006531f0, __thiscall): receives line number 0x72b (1835), source path "../commoninclude\\exobase.h", and null message pointer.
 * 
 * Algorithm & Edge Cases:
 * 1. Checks whether m_nNum <= 25 (signed).
 * 2. If out of bounds, invokes g_pExoBase->m_pcExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0) to log/report the bounds violation.
 * 3. Regardless of the assert, dereferences and returns m_pElements[25] in EAX. Callers must ensure the backing allocation holds at least 26 slots when assertions are non-fatal.
 * 
 * Compiler Codegen Notes:
 * With MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), writing `if (m_nNum <= 25) { Assert(...); } return m_pElements[25];` causes the compiler to emit `cmp [esi+4], 0x19; jg fast_path`, tail-duplicating the epilogue (`mov ecx/edx, [esi+0xc]; mov eax, [reg+0x64]; pop esi; ret`) across both paths for an exact 18/18 instruction match.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* sFileName, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

class CPropertyTable {
public:
    int32_t m_nAllocated;
    int32_t m_nNum;
    int32_t m_nBlockSize;
    void** m_pElements;

    void* GetElement25();
};

void* CPropertyTable::GetElement25() {
    if (m_nNum <= 25) {
        g_pExoBase->m_pcExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[25];
}

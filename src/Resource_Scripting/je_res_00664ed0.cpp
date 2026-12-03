// Function: je_res_00664ed0
// Address:  0x00664ed0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:35.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664ed0
/*
 * Notes:
 * Resource/archive cleanup method in Resource_Scripting.cpp (VA 0x00664ed0, 130 bytes). Uses 32-bit x86 __thiscall ABI (this in ECX, zero stack arguments, plain `ret`). Called by je_res_00663480 and je_res_00665090 (typically destructor and Reset/Close paths). Sequentially checks five owned heap buffer pointers on the object at offsets +0x20C, +0x210, +0x214, +0x228, and +0x04; for each non-null pointer, invokes the __cdecl deallocator (je_crt_006b450d / operator delete[] or free) and zeroes the pointer field, finally resetting the 32-bit count/state field at offset +0x00 to zero. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oi /Oy, the compiler hoists 0 into EDI via `xor edi, edi` and reuses it across all five null comparisons and zero stores.
 */

#include "je_common.h"

extern "C" void __cdecl ReleaseMemory(void* pBlock);

struct CScriptResourceArchive {
    uint32_t m_nEntryCount;
    void* m_pEntryTable;
    uint8_t pad08[0x204];
    void* m_pSectionA;
    void* m_pSectionB;
    void* m_pSectionC;
    uint8_t pad218[0x10];
    void* m_pSectionD;

    void sub_00664ed0();
};

void CScriptResourceArchive::sub_00664ed0() {
    if (m_pSectionA != 0) {
        ReleaseMemory(m_pSectionA);
        m_pSectionA = 0;
    }
    if (m_pSectionB != 0) {
        ReleaseMemory(m_pSectionB);
        m_pSectionB = 0;
    }
    if (m_pSectionC != 0) {
        ReleaseMemory(m_pSectionC);
        m_pSectionC = 0;
    }
    if (m_pSectionD != 0) {
        ReleaseMemory(m_pSectionD);
        m_pSectionD = 0;
    }
    if (m_pEntryTable != 0) {
        ReleaseMemory(m_pEntryTable);
        m_pEntryTable = 0;
    }
    m_nEntryCount = 0;
}

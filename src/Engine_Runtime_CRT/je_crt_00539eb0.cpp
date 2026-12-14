// Function: je_crt_00539eb0
// Address:  0x00539eb0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:19:28.494Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00539eb0
/*
 * Notes:
 * Role & Subsystem:
 * Destructor for a dynamic array container (CGameDataEntryArray, following the Aurora CExoArrayList layout) in Engine_Runtime_CRT.cpp owning a heap-allocated vector of 0x24-byte (36-byte) non-trivially destructible records.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, plain ret).
 * - Container layout: m_pElements (CGameDataEntry*) at offset +0x08, preceded by 8 bytes of count/capacity metadata at +0x00 and +0x04.
 * - Element layout: sizeof(CGameDataEntry) == 0x24 bytes, with an out-of-line non-trivial destructor that destroys two 0x0C-byte subobjects at offsets +0x18 and +0x0C.
 * 
 * Algorithm & Side Effects:
 * Executes `delete[] this->m_pElements;`. When m_pElements is NULL, it returns immediately. Otherwise, it reads the MSVC array element-count cookie at `[m_pElements - 4]`, calls `__ehvec_dtor(m_pElements, 0x24, count, &CGameDataEntry::~CGameDataEntry)` to run element destructors in reverse order, and frees the cookie-prefixed allocation via `operator delete[](m_pElements - 4)`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /EHsc) emits a null-check branch (`test eax, eax; je ret`), saves ESI only on the non-null path, computes `lea esi, [eax - 4]`, calls `__ehvec_dtor` (callee-clean stdcall), then calls `operator delete[]` (cdecl, cleaned with `add esp, 4`).
 */

#include "je_common.h"

class CGameDataEntry {
public:
    uint8_t m_data[0x24];
    ~CGameDataEntry();
};

class CGameDataEntryArray {
public:
    uint32_t m_nCount;
    uint32_t m_nCapacity;
    CGameDataEntry* m_pElements;

    ~CGameDataEntryArray();
};

CGameDataEntryArray::~CGameDataEntryArray() {
    delete[] this->m_pElements;
}

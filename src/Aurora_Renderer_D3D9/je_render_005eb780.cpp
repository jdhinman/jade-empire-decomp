// Function: je_render_005eb780
// Address:  0x005eb780 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:19:47.050Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb780
/*
 * Notes:
 * Role & Subsystem:
 * CExoArrayListUInt32::CExoArrayListUInt32 is the copy constructor for BioWare's Aurora Engine dynamic array container CExoArrayList<uint32_t> (used across Aurora_Renderer_D3D9.cpp and resource management routines for copying 4-byte handle/index/pointer lists).
 * 
 * Parameters & Layout:
 * - this (ECX, returned in EAX): CExoArrayListUInt32* (__thiscall, callee-cleaned 4 bytes).
 *   - +0x00 (m_pElements): uint32_t* heap buffer of elements.
 *   - +0x04 (m_nNum): int active element count.
 *   - +0x08 (m_nArraySize): int allocated capacity.
 * - other ([esp+0x4]): const CExoArrayListUInt32& source list to deep-copy.
 * 
 * Algorithm & Side Effects:
 * 1. Caches nCount = other.m_nNum before initializing this->m_nNum = 0, m_nArraySize = 0, and m_pElements = NULL.
 * 2. Calls this->Allocate(nCount) to reserve storage for nCount elements.
 * 3. Sets this->m_nNum = nCount.
 * 4. When nCount > 0, copies elements 0..nCount-1 one 32-bit word at a time from other.m_pElements[i] into this->m_pElements[i].
 * 5. Returns this in EAX per C++ constructor ABI.
 * 
 * Compiler Codegen Notes:
 * Reading int nCount = other.m_nNum before zeroing m_nNum, m_nArraySize, and m_pElements causes MSVC 7.1 (/O2) to push EDI in the prologue, load EDI = [ebx+0x4] before mov esi, ecx, push EDI for Allocate, zero the three fields in order (+0x4, +0x8, +0x0), and then run the indexed copy loop using EAX as induction variable with add eax, 1 and cmp eax, edi.
 */

#include "je_common.h"

class CExoArrayListUInt32 {
public:
    uint32_t* m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);
    CExoArrayListUInt32(const CExoArrayListUInt32& other);
};

CExoArrayListUInt32::CExoArrayListUInt32(const CExoArrayListUInt32& other) {
    int nCount = other.m_nNum;
    m_nNum = 0;
    m_nArraySize = 0;
    m_pElements = 0;
    Allocate(nCount);
    m_nNum = nCount;
    for (int i = 0; i < nCount; ++i) {
        m_pElements[i] = other.m_pElements[i];
    }
}

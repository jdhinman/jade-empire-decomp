// Function: je_render_00403e80
// Address:  0x00403e80 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:32:36.255Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403e80
/*
 * Notes:
 * Role and Subsystem:
 * CExoArrayList_AnimTrackEntry::~CExoArrayList_AnimTrackEntry is the __thiscall destructor of a BioWare Aurora CExoArrayList<T> container holding 0xC4-byte (196-byte) elements with a non-trivial destructor (element destructor at 0x00403270). It is invoked from animation/rendering teardown routines (0x004A8880, 0x004A8980, 0x004AB050) to destroy every constructed element and free the heap-allocated array buffer.
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): CExoArrayList_AnimTrackEntry instance with standard Aurora dynamic array layout:
 *   - +0x00: m_pElements (CAnimTrackEntry*, heap pointer allocated via new[], prefixed at -0x04 with the MSVC array element count cookie)
 *   - +0x04: m_nNum (int32_t active element count)
 *   - +0x08: m_nArraySize (int32_t allocated capacity)
 * 
 * Algorithm and Side Effects:
 * 1. Loads m_pElements from [this + 0x00] and checks whether it is non-null.
 * 2. If non-null, reads the MSVC vector-new element count cookie at [m_pElements - 0x04], invokes CRT __ehvec_dtor (0x006B2816) with (m_pElements, 0xC4, count, ~CAnimTrackEntry) to destruct elements in reverse order, and calls operator delete[] (0x006B2306) on (m_pElements - 0x04).
 * 
 * Edge Cases and Compiler Codegen:
 * A null m_pElements pointer short-circuits immediately to `ret` without touching the stack or ESI. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), `delete[] m_pElements` on a non-trivially destructible 0xC4-byte element type emits the exact cookie read (`mov ecx, [eax-4]`), `lea esi, [eax-4]`, `__ehvec_dtor` (__stdcall), and `operator delete[]` (__cdecl with `add esp, 4`).
 */

#include "je_common.h"

class CAnimTrackEntry {
public:
    unsigned char m_data[0xC4];
    ~CAnimTrackEntry();
};

class CExoArrayList_AnimTrackEntry {
public:
    CAnimTrackEntry* m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;

    ~CExoArrayList_AnimTrackEntry();
};

CExoArrayList_AnimTrackEntry::~CExoArrayList_AnimTrackEntry() {
    delete[] m_pElements;
}

// Function: je_crt_00435440
// Address:  0x00435440 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:14:42.677Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435440
/*
 * Notes:
 * Destructor for a nested Aurora Engine dynamic array container, CExoArrayList<CExoArrayList<uint32_t>>::~CExoArrayList(), compiled in Engine_Runtime_CRT.cpp at VA 0x00435440 (39 bytes).
 * 
 * Container Layout:
 * CExoArrayList<T> is a 12-byte (0x0C) value-type array container used throughout BioWare's Aurora/Odyssey engine:
 * - +0x00 (int m_nNumUsed): number of active elements currently stored in the array.
 * - +0x04 (int m_nAllocated): capacity of the backing heap buffer.
 * - +0x08 (T* m_pArray): pointer to the heap-allocated element array (null when empty or unallocated).
 * 
 * Algorithm & Side Effects:
 * Using the __thiscall convention (this in ECX, no stack parameters), the destructor loads this->m_pArray from [ecx+0x08]. If the pointer is null, it returns immediately without performing any cleanup. When non-null, it executes delete[] m_pArray on the 12-byte inner CExoArrayList<uint32_t> elements. Because the element type has a non-trivial destructor (at 0x0055A820, which frees each inner element's own buffer at [ecx+0x08]), MSVC 7.1 stores the element count in a 4-byte allocation cookie immediately preceding the array base at [m_pArray - 4]. The destructor reads that element count into ECX, saves the cookie address (m_pArray - 4) in ESI, invokes the CRT helper `eh vector destructor iterator` (0x006B2816) with (m_pArray, 0x0C, count, &inner_dtor) to destroy every inner list in reverse order, and finally releases the backing allocation by calling operator delete[] (0x006B2306) on the cookie pointer in ESI.
 * 
 * Edge Cases & Codegen Notes:
 * - Safe to call on default-initialized or empty lists where m_pArray is NULL.
 * - Does not zero m_pArray, m_nNumUsed, or m_nAllocated after freeing because the object lifetime ends upon return.
 * - Compiled with MSVC .NET 2003 (/O2 /Oy /EHsc), which omits a frame pointer and avoids installing an SEH frame because the destructor itself has no local unwinding beyond the single vector-delete sequence.
 */

#include "je_common.h"

template <typename T>
class CExoArrayList {
public:
    int m_nNumUsed;
    int m_nAllocated;
    T* m_pArray;

    ~CExoArrayList();
};

template <>
CExoArrayList<uint32_t>::~CExoArrayList();

template <>
CExoArrayList< CExoArrayList<uint32_t> >::~CExoArrayList() {
    if (m_pArray != 0) {
        delete[] m_pArray;
    }
}

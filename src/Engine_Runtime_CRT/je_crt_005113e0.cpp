// Function: je_crt_005113e0
// Address:  0x005113e0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:17:47.885Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005113e0
/*
 * Notes:
 * Destructor for a dynamic Aurora Engine array container specialization, CExoArrayList<CExoDataRecord>::~CExoArrayList(), located in Engine_Runtime_CRT.cpp at VA 0x005113E0 (39 bytes).
 * 
 * Container & Element Layout:
 * CExoArrayList<T> is the standard 12-byte (0x0C) Aurora/Odyssey dynamic array template:
 * - +0x00 (int m_nNumUsed): number of active elements in the array.
 * - +0x04 (int m_nAllocated): allocated capacity of the backing buffer.
 * - +0x08 (CExoDataRecord* m_pArray): heap-allocated element buffer (NULL when empty).
 * Each CExoDataRecord element is 48 bytes (0x30) and owns multiple internal heap buffers (at offsets +0x00, +0x04, +0x10, etc.) released by its non-trivial destructor at VA 0x00510B70.
 * 
 * Algorithm & Side Effects:
 * Invoked via __thiscall (this in ECX, 0 stack arguments), the destructor loads m_pArray from [ecx+0x08] and returns early if it is NULL. When non-null, it executes delete[] m_pArray. Because the element type has a non-trivial destructor, MSVC .NET 2003 prefixes the array allocation with a 4-byte element-count cookie at [m_pArray - 4]. The destructor reads that count into ECX, saves the cookie base pointer (m_pArray - 4) into ESI, calls the CRT vector destructor helper `eh vector destructor iterator` (0x006B2816) with (m_pArray, 0x30, count, 0x00510B70) to destroy each 48-byte element in reverse order, and then frees the entire block via operator delete[] (0x006B2306) on ESI.
 * 
 * Edge Cases & Codegen Notes:
 * - Safe on default-constructed or cleared lists where m_pArray is NULL.
 * - Does not reset m_pArray, m_nNumUsed, or m_nAllocated after freeing since object lifetime ends on return.
 * - Built with MSVC 7.1 (/O2 /Oy /EHsc), emitting no frame pointer and no local SEH registration frame.
 */

#include "je_common.h"

struct CExoDataRecord {
    void* m_pPrimaryBuffer;
    void* m_pSecondaryBuffer;
    uint32_t m_nCount;
    unsigned char m_pad00C[0x24];

    ~CExoDataRecord();
};

template <typename T>
class CExoArrayList {
public:
    int m_nNumUsed;
    int m_nAllocated;
    T* m_pArray;

    ~CExoArrayList();
};

template <>
CExoArrayList<CExoDataRecord>::~CExoArrayList() {
    if (m_pArray != 0) {
        delete[] m_pArray;
    }
}

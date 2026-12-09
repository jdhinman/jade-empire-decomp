// Function: je_crt_005158e0
// Address:  0x005158e0 (163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:31:42.963Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005158e0
/*
 * Notes:
 * CExoArrayList<uint32_t>::operator= (0x005158e0, 163 bytes, __thiscall, 1 stack arg, ret 0x4) is the copy-assignment operator for Aurora's dynamic array template instantiated for 4-byte elements (uint32_t / pointers), reusing existing buffer capacity while overwriting the contents with those of rhs.
 * 
 * Parameters & object layout:
 * - rhs (const CExoArrayList<uint32_t>&, [esp+4]): source array to assign from.
 * - CExoArrayList<T>: m_nNum (+0x00, active count), m_nArraySize (+0x04, capacity), m_pElement (+0x08, heap buffer).
 * - g_pExoBase->m_pDebug (+0x08): diagnostic assertion sink for "../commoninclude\\exobase.h" lines 0x731 (const operator[]) and 0x77C (Add).
 * 
 * Algorithm & side effects:
 * 1. Resets m_nNum = 0 without freeing or zeroing m_pElement or m_nArraySize.
 * 2. Iterates i from 0 while i < rhs.m_nNum, calling Add(rhs[i]):
 *    - Bounds-checks rhs[i] (line 0x731).
 *    - Asserts m_nNum <= m_nArraySize (line 0x77C) and grows via Allocate(m_nArraySize ? m_nArraySize * 2 : 16) whenever full.
 *    - Appends the 4-byte value and increments m_nNum.
 * 3. Returns *this (pointer in EAX).
 * 
 * Edge cases & compiler codegen:
 * - Self-assignment (this == &rhs) resets m_nNum to 0 before checking rhs.m_nNum, clearing the array.
 * - Passing `const T&` from inline `const operator[]` to inline `Add` keeps `&rhs.m_pElement[i]` in EBX across the conditional Allocate call, matching the exact loop alignment (`lea ecx, [ecx+0]`) and register coloring.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;        // +0x00
    int m_nArraySize;  // +0x04
    T* m_pElement;     // +0x08

    void Allocate(int nSize);

    const T& operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x731, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void Add(const T& t) {
        if (m_nNum > m_nArraySize) {
            g_pExoBase->m_pDebug->Assert(0x77C, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
        }
        m_pElement[m_nNum] = t;
        ++m_nNum;
    }

    CExoArrayList& operator=(const CExoArrayList& rhs);
};

template <typename T>
CExoArrayList<T>& CExoArrayList<T>::operator=(const CExoArrayList<T>& rhs) {
    m_nNum = 0;
    for (int i = 0; i < rhs.m_nNum; ++i) {
        Add(rhs[i]);
    }
    return *this;
}

template CExoArrayList<uint32_t>& CExoArrayList<uint32_t>::operator=(const CExoArrayList<uint32_t>& rhs);

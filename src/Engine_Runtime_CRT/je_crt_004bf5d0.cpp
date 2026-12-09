// Function: je_crt_004bf5d0
// Address:  0x004bf5d0 (163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:29:52.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bf5d0
/*
 * Notes:
 * CExoArrayList<uint32_t>::CExoArrayList (0x004bf5d0, 163 bytes, __thiscall, 1 stack arg, ret 0x4) is the copy constructor for Aurora's dynamic array template instantiated for 4-byte elements (uint32_t / object IDs / pointers).
 * 
 * Parameters & object layout:
 * - rhs (const CExoArrayList<uint32_t>&, [esp+4]): source array to copy.
 * - CExoArrayList<T>: m_nNum (+0x00, active count), m_nArraySize (+0x04, capacity), m_pElement (+0x08, heap buffer).
 * - g_pExoBase->m_pDebug (+0x08): diagnostic assertion sink for exobase.h lines 0x731 (const operator[]) and 0x77C (Add).
 * 
 * Algorithm & side effects:
 * 1. Initializes m_nNum = 0, m_nArraySize = 0, and m_pElement = NULL.
 * 2. Iterates i from 0 while i < rhs.m_nNum, calling Add(rhs[i]) on each element:
 *    - Bounds-checks rhs[i] (asserting line 0x731 if i < 0 || i >= rhs.m_nNum).
 *    - Asserts m_nNum <= m_nArraySize (line 0x77C).
 *    - When m_nNum == m_nArraySize, grows capacity via Allocate(m_nArraySize ? m_nArraySize * 2 : 16).
 *    - Appends the element at m_pElement[m_nNum] and increments m_nNum.
 * 3. Returns `this` in EAX per standard MSVC C++ constructor ABI.
 * 
 * Compiler codegen:
 * - Passing `const T&` from inline `const operator[]` into inline `Add` keeps `&rhs.m_pElement[i]` in EBX (`lea ebx, [ecx+edi*4]`) across the conditional Allocate call, deferring the element load (`mov eax, [ebx]`) until immediately before storing into m_pElement[m_nNum].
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
            g_pExoBase->m_pDebug->Assert(0x731, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void Add(const T& t) {
        if (m_nNum > m_nArraySize) {
            g_pExoBase->m_pDebug->Assert(0x77C, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
        }
        m_pElement[m_nNum] = t;
        ++m_nNum;
    }

    CExoArrayList(const CExoArrayList& rhs);
};

template <typename T>
CExoArrayList<T>::CExoArrayList(const CExoArrayList<T>& rhs) {
    m_nNum = 0;
    m_nArraySize = 0;
    m_pElement = 0;
    for (int i = 0; i < rhs.m_nNum; ++i) {
        Add(rhs[i]);
    }
}

template CExoArrayList<uint32_t>::CExoArrayList(const CExoArrayList<uint32_t>& rhs);

// Function: je_crt_00515810
// Address:  0x00515810 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:31:06.070Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00515810
/*
 * Notes:
 * CExoArrayList<SGuiEventBinding>::operator= (0x00515810, 195 bytes) implements copy assignment for an array list of 12-byte GUI event binding structs (m_nCount at +0x0, m_nCapacity at +0x4, m_pElements at +0x8).
 * 
 * Parameters:
 * - this (ecx): Destination CExoArrayList<SGuiEventBinding> instance.
 * - const CExoArrayList<SGuiEventBinding>& rhs ([esp+0x4]): Source array list to copy from.
 * 
 * Algorithm and side effects:
 * 1. Resets this->m_nCount to 0 (retaining any existing capacity allocation).
 * 2. Loops i from 0 while i < rhs.m_nCount:
 *    - Fetches rhs[i] via operator[], performing an inlined bounds check against "../commoninclude\\exobase.h" line 1841 (0x731) via g_pExoBase->m_pAssertHandler->Assert (0x0076c588 -> +0x8 -> 0x006531f0).
 *    - Appends the 12-byte element via Add(): asserts m_nCount <= m_nCapacity at exobase.h line 1916 (0x77c), grows capacity to max(m_nCapacity * 2, 16) via Allocate (0x00404f00) when full, copies the 3 dwords into m_pElements[m_nCount], and increments m_nCount.
 * 3. Returns *this (eax = esi).
 * 
 * Compiler notes:
 * Inlining both const operator[] and Add() inside CExoArrayList<T> reproduces the exact 12-byte strength-reduced loop induction variable ebp, assert line numbers, capacity doubling, and 3-dword copy across all 69 instructions.
 */

struct SExoAssertHandler {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    SExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

struct SGuiEventBinding {
    void* m_pTarget;
    void* m_pCallback;
    int m_nEventId;
};

template <typename T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    void Allocate(int nNewCapacity);

    const T& operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pAssertHandler->Assert(1841, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Add(const T& item) {
        if (m_nCount > m_nCapacity) {
            g_pExoBase->m_pAssertHandler->Assert(1916, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? m_nCapacity * 2 : 16);
        }
        m_pElements[m_nCount] = item;
        m_nCount++;
    }

    CExoArrayList<T>& operator=(const CExoArrayList<T>& rhs);
};

template <typename T>
CExoArrayList<T>& CExoArrayList<T>::operator=(const CExoArrayList<T>& rhs) {
    m_nCount = 0;
    for (int i = 0; i < rhs.m_nCount; ++i) {
        Add(rhs[i]);
    }
    return *this;
}

template CExoArrayList<SGuiEventBinding>& CExoArrayList<SGuiEventBinding>::operator=(const CExoArrayList<SGuiEventBinding>&);

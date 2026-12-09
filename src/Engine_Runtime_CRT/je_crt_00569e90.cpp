// Function: je_crt_00569e90
// Address:  0x00569e90 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:43:39.034Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569e90
/*
 * Notes:
 * CExoArrayList<SGuiPairItem>::Allocate (0x00569e90, 197 bytes) reallocates the backing buffer of an 8-byte-element CExoArrayList (m_nCount at +0x0, m_nCapacity at +0x4, m_pElements at +0x8) to a new capacity while preserving existing elements.
 * 
 * Parameters:
 * - this (ecx): CExoArrayList<SGuiPairItem> instance.
 * - int nNewCapacity ([esp+0x4]): Target element capacity; asserted > 0.
 * 
 * Algorithm and side effects:
 * 1. Asserts nNewCapacity > 0 via g_pExoBase->m_pAssertHandler->Assert (0x0076c588 -> +0x8 -> 0x006531f0) citing "../commoninclude\\exobase.h" line 1858 (0x742).
 * 2. Saves pOldElements = m_pElements, sets m_nCapacity = nNewCapacity, and allocates m_pElements = new SGuiPairItem[nNewCapacity] (0x006b27aa, with inlined default constructor zeroing both 32-bit fields of each element).
 * 3. Asserts m_pElements != NULL at exobase.h line 1863 (0x747).
 * 4. Computes nCopyCount = min(m_nCapacity, m_nCount) and copies elements [0..nCopyCount-1] from pOldElements into m_pElements.
 * 5. Frees pOldElements via operator delete (0x006b2306) if non-null.
 * 
 * Compiler notes:
 * Defining a value-loading SGuiPairItem::operator= combined with the ternary (m_nCapacity < m_nCount) ? m_nCapacity : m_nCount reproduces exact callee-saved coloring (ebx=0/nCopyCount, ebp=pOldElements, esi=nNewCapacity/copy temp, edi=this) and simultaneous 2-dword load/store across all 73 instructions.
 */

struct SExoAssertHandler {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    SExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

struct SGuiPairItem {
    int m_nKey;
    int m_nValue;

    SGuiPairItem() : m_nKey(0), m_nValue(0) {}
    SGuiPairItem& operator=(const SGuiPairItem& rhs) {
        int nKey = rhs.m_nKey;
        int nVal = rhs.m_nValue;
        m_nKey = nKey;
        m_nValue = nVal;
        return *this;
    }
};

template <typename T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    void Allocate(int nNewCapacity);
};

template <typename T>
void CExoArrayList<T>::Allocate(int nNewCapacity) {
    if (nNewCapacity <= 0) {
        g_pExoBase->m_pAssertHandler->Assert(1858, "../commoninclude\\exobase.h", 0);
    }

    T* pOldElements = m_pElements;
    m_nCapacity = nNewCapacity;
    m_pElements = new T[nNewCapacity];
    if (!m_pElements) {
        g_pExoBase->m_pAssertHandler->Assert(1863, "../commoninclude\\exobase.h", 0);
    }

    int nCopyCount = (m_nCapacity < m_nCount) ? m_nCapacity : m_nCount;
    for (int i = 0; i < nCopyCount; ++i) {
        m_pElements[i] = pOldElements[i];
    }

    if (pOldElements) {
        delete[] pOldElements;
    }
}

template void CExoArrayList<SGuiPairItem>::Allocate(int);

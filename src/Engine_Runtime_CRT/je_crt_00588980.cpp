// Function: je_crt_00588980
// Address:  0x00588980 (354 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:07:35.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00588980
/*
 * Notes:
 * Template instantiation CExoArrayList<CGuiListItemEntry>::Allocate(int nSize) from ../commoninclude\exobase.h, resizing a dynamic array of 0x38c-byte polymorphic GUI list item entries.
 * 
 * Parameters & Key Structures:
 * - Implicit this (CExoArrayList<CGuiListItemEntry>* in ECX): m_nNumElements (+0x00), m_nArraySize (+0x04), m_pElements (+0x08).
 * - nSize (int): requested new capacity in elements.
 * - CGuiListItemEntry (0x38c bytes): inherits from polymorphic CGuiSliderWidget (0x2c4 bytes, non-trivial operator= and virtual destructor), followed by int m_nItemId (+0x2c4) and CGuiSubControl m_subControl (+0x2c8, 0xc4 bytes, non-trivial operator=).
 * 
 * Algorithm & Side Effects:
 * 1. Asserts nSize > 0 via g_pExoBase->m_pDebug->AssertFail (line 0x742 in ../commoninclude\exobase.h).
 * 2. Saves pOldArray = m_pElements, updates m_nArraySize = nSize, and allocates m_pElements = new CGuiListItemEntry[nSize] (invoking __ehvec_ctor with stride 0x38c). Asserts m_pElements != 0 (line 0x747).
 * 3. Computes nCopyCount = min(m_nArraySize, m_nNumElements) and copy-assigns pOldArray[i] to m_pElements[i] for 0 <= i < nCopyCount.
 * 4. Destroys and frees pOldArray via delete[], dispatching the virtual vector deleting destructor (flags = 3) when the array cookie is non-zero.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) computes nSize * 0x38c + 4 via shift/add chains, guards array construction with SEH state 0, inlines the compiler-generated CGuiListItemEntry::operator=, and uses a single strided pointer offset across the copy loop.
 */

struct CExoDebug {
    void AssertFail(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CGuiSliderWidget {
public:
    virtual ~CGuiSliderWidget();
    CGuiSliderWidget& operator=(const CGuiSliderWidget& rhs);
    unsigned char m_pad04[0x2c0];
};

class CGuiSubControl {
public:
    CGuiSubControl& operator=(const CGuiSubControl& rhs);
    unsigned char m_pad00[0xc4];
};

class CGuiListItemEntry : public CGuiSliderWidget {
public:
    CGuiListItemEntry();
    virtual ~CGuiListItemEntry();

    int m_nItemId;
    CGuiSubControl m_subControl;
};

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    void Allocate(int nSize);
};

template <class T>
void CExoArrayList<T>::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->AssertFail(0x742, "../commoninclude\\exobase.h", 0);
    }

    T* pOldArray = m_pElements;
    m_nArraySize = nSize;
    m_pElements = new T[nSize];
    if (m_pElements == 0) {
        g_pExoBase->m_pDebug->AssertFail(0x747, "../commoninclude\\exobase.h", 0);
    }

    int nCopyCount = (m_nArraySize < m_nNumElements) ? m_nArraySize : m_nNumElements;
    for (int i = 0; i < nCopyCount; ++i) {
        m_pElements[i] = pOldArray[i];
    }

    delete[] pOldArray;
}

template void CExoArrayList<CGuiListItemEntry>::Allocate(int nSize);

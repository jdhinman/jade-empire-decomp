// Function: je_crt_0054c970
// Address:  0x0054c970 (292 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:32:35.169Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054c970
/*
 * Notes:
 * Template instantiation of BioWare's CExoArrayList<T>::Allocate(int nSize) (__thiscall, 1 stack arg, ret 0x4) for a polymorphic 0x2c4-byte (708-byte) element type (CGuiListElement).
 * 
 * Layout of CExoArrayList<T>:
 * - 0x00: int m_nNum (current logical element count).
 * - 0x04: int m_nArraySize (allocated capacity).
 * - 0x08: T* m_pElement (heap array allocated via operator new[]).
 * 
 * Algorithm & side effects:
 * 1. Asserts nSize > 0 via g_pExoAppManager->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0).
 * 2. Saves pOldElement = m_pElement, updates m_nArraySize = nSize, and allocates m_pElement = new T[nSize] (size = nSize * 0x2c4 + 4 cookie bytes, invoking __ehvec_ctor with T::T() and T::~T() under an MSVC 7.1 /EHsc SEH frame).
 * 3. Asserts m_pElement != NULL (exobase.h line 0x747).
 * 4. Computes nCopyCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum and copies each element using T::operator= with a 0x2c4 byte stride.
 * 5. Frees pOldElement via delete[], checking the vector cookie at [pOldElement - 4] and dispatching through the virtual vector deleting destructor (flags = 3) when non-zero, or operator delete[] directly when zero.
 * 
 * Codegen: Using the ternary `(m_nArraySize < m_nNum) ? m_nArraySize : m_nNum` loads m_nArraySize into EAX before m_nNum into EBX, matching all 99 instructions.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMessage);
};

class CExoAppManager {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoAppManager* g_pExoAppManager;

class CGuiListElement {
public:
    CGuiListElement();
    virtual ~CGuiListElement();
    CGuiListElement& operator=(const CGuiListElement& other);

    unsigned char m_pad04[0x2c0];
};

template <class T>
class CExoArrayList {
public:
    void Allocate(int nSize);

    int m_nNum;
    int m_nArraySize;
    T* m_pElement;
};

template <class T>
void CExoArrayList<T>::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoAppManager->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0);
    }

    T* pOldElement = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new T[nSize];
    if (!m_pElement) {
        g_pExoAppManager->m_pDebug->Assert(0x747, "../commoninclude\\exobase.h", 0);
    }

    int nCopyCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopyCount; i++) {
        m_pElement[i] = pOldElement[i];
    }

    if (pOldElement) {
        delete[] pOldElement;
    }
}

template void CExoArrayList<CGuiListElement>::Allocate(int nSize);

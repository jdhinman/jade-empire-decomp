// Function: je_crt_00511470
// Address:  0x00511470 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:45:46.130Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511470
/*
 * Notes:
 * CExoArrayList<CExoResourceEntry>::Allocate (../commoninclude\exobase.h, lines 1858-1863, __thiscall, this in ECX, 1 stack arg int nSize, ret 0x4) reallocates the backing array of a 48-byte (0x30) element CExoArrayList to capacity nSize while preserving existing elements.
 * 
 * Layout of CExoArrayList<T>:
 * - +0x00: int m_nNum (current element count)
 * - +0x04: int m_nArraySize (allocated capacity)
 * - +0x08: T* m_pElements (heap-allocated array)
 * 
 * Element type T (0x30 bytes):
 * - +0x00..+0x0f: 16-byte struct (CResRef, copied as 4 dwords)
 * - +0x10..+0x1f: 16-byte struct (CResRef, copied as 4 dwords)
 * - +0x20..+0x23: int m_nValue
 * - +0x24..+0x2f: 12-byte CExoString (copied via CExoString::operator= at 0x00653700)
 * T has non-trivial constructor (0x00510b40) and destructor (0x00510b70).
 * 
 * Algorithm:
 * 1. Asserts via g_pExoBase->m_pExoDebug->Assert(1858, "../commoninclude\\exobase.h", 0) (0x006531f0) if nSize <= 0.
 * 2. Saves old m_pElements, sets m_nArraySize = nSize, allocates new T[nSize] (operator new 0x006b27aa + __ehvec_ctor 0x006b2876 with SEH state 0), and asserts line 1863 if allocation fails.
 * 3. Copies min(m_nArraySize, m_nNum) elements via default T::operator=, then destroys and frees the old array via delete[] (__ehvec_dtor 0x006b2816 + operator delete 0x006b2306).
 */

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nMemPoolId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
};

struct CResRef
{
    char m_resRef[16];
};

struct CExoResourceEntry
{
    CResRef m_cResRef1;
    CResRef m_cResRef2;
    int m_nValue;
    CExoString m_sName;

    CExoResourceEntry();
    ~CExoResourceEntry();
};

class CExoDebug
{
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase
{
public:
    int m_nPad0;
    int m_nPad4;
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList
{
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    void Allocate(int nSize);
};

template <class T>
void CExoArrayList<T>::Allocate(int nSize)
{
    if (nSize <= 0)
    {
        g_pExoBase->m_pExoDebug->Assert(1858, "../commoninclude\\exobase.h", 0);
    }

    T* pOld = m_pElements;
    m_nArraySize = nSize;
    m_pElements = new T[nSize];
    if (!m_pElements)
    {
        g_pExoBase->m_pExoDebug->Assert(1863, "../commoninclude\\exobase.h", 0);
    }

    int nCopyCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopyCount; i++)
    {
        m_pElements[i] = pOld[i];
    }

    if (pOld)
    {
        delete[] pOld;
    }
}

template void CExoArrayList<CExoResourceEntry>::Allocate(int nSize);

// Function: je_crt_00459bc0
// Address:  0x00459bc0 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:14:52.760Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459bc0
/*
 * Notes:
 * Purpose: grows or shrinks the backing buffer of a byte (char) CExoArrayList. Layout: { int m_nCount (+0); int m_nAllocated (+4); char* m_pData (+8) }. This is the same CExoArrayList shape seen elsewhere in Jade Empire, whose forceinlined bounds-checked operator[] asserts at exoarraylist.h line 0x72b. Behaviour of SetAllocated(int nSize), __thiscall, ret 4: (1) If nSize <= 0, it calls g_pExoBase->m_pDebug->Assert(0x742, file, 0) but continues (the assert is non-fatal in release). (2) It saves the old buffer, sets m_nAllocated = nSize, and allocates new char[nSize] via CRT operator new (0x006b27aa). (3) A null result asserts at line 0x747. (4) It copies min(m_nAllocated, m_nCount) bytes byte-by-byte from old to new. m_nCount is NOT clamped, so shrinking below the count leaves m_nCount > m_nAllocated, and later index asserts will fire. Modders should clamp the count themselves. (5) It frees the old buffer with operator delete (0x006b2306) when non-null. Compiler quirks: the ternary clamp ordering matters (the if-form flips the load order). The byte loop uses bl, so ebx is pushed only around the loop (shrink-wrapped), and m_pData is reloaded per iteration due to char aliasing.
 */

struct CExoDebug { void Assert(int nLine, const char* sFile, const char* sMessage); };
struct CExoBase { char m_aPad[8]; CExoDebug* m_pDebug; };
extern CExoBase* g_pExoBase;
struct CExoByteList {
    int m_nCount;
    int m_nAllocated;
    char* m_pData;
    void SetAllocated(int nSize);
};
void CExoByteList::SetAllocated(int nSize)
{
    if (nSize <= 0) g_pExoBase->m_pDebug->Assert(0x742, "exoarraylist.h", 0);
    char* pOld = m_pData;
    m_nAllocated = nSize;
    m_pData = new char[nSize];
    if (m_pData == 0) g_pExoBase->m_pDebug->Assert(0x747, "exoarraylist.h", 0);
    int nCopy = m_nAllocated < m_nCount ? m_nAllocated : m_nCount;
    for (int i = 0; i < nCopy; i++) m_pData[i] = pOld[i];
    if (pOld) delete[] pOld;
}

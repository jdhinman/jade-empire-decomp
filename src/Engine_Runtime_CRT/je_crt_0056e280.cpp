// Function: je_crt_0056e280
// Address:  0x0056e280 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:39:20.208Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056e280
/*
 * Notes:
 * CIdRegistry::FindIdIndex performs a linear search over an embedded CExoArrayList<int> member to locate a matching 32-bit identifier and returns its index or -1 if absent.
 * 
 * Parameters: int nId (32-bit identifier to search for). Returns 0-based index on match, or -1 if not found.
 * 
 * Key fields: CIdRegistry::m_aIds (+0x1004, CExoArrayList<int> containing m_nCount at +0x1004, m_nAllocated at +0x1008, and m_pElements at +0x100C).
 * 
 * Algorithm: Caches nCount = m_aIds.m_nCount into a local (ebx) and iterates i from 0 while i < nCount. On each iteration, indexes m_aIds[i] through the bounds-checked operator[], which asserts at "../commoninclude\\exobase.h" line 1835 (0x72B) if i < 0 or i >= m_aIds.m_nCount, then compares the element against nId. Returns i immediately upon matching, or -1 after exhausting the list.
 * 
 * Compiler codegen details: MSVC 7.1 initializes eax to -1 (or eax, 0xffffffff) before the entry jle guard so an empty list falls directly into the shared epilogue, and shrink-wraps push/pop ebp around the loop body.
 */

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    int m_nPad0[2];
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pAssertHandler->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CIdRegistry {
public:
    int m_nPad0[1025];
    CExoArrayList<int> m_aIds;

    int FindIdIndex(int nId);
};

int CIdRegistry::FindIdIndex(int nId) {
    int nResult = -1;
    int nCount = m_aIds.m_nCount;
    for (int i = 0; i < nCount; ++i) {
        if (m_aIds[i] == nId) {
            nResult = i;
            break;
        }
    }
    return nResult;
}

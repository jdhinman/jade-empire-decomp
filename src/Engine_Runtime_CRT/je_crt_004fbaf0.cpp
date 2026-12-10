// Function: je_crt_004fbaf0
// Address:  0x004fbaf0 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:44:21.449Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fbaf0
/*
 * Notes:
 * CObjectIdSet::ContainsObjectId performs a linear membership search over an embedded CExoArrayList<unsigned int> of object identifiers located at offset 0x28. Parameters: implicit this pointer in ecx (CObjectIdSet*) and const unsigned int& nTargetId. The function iterates i from 0 up to m_aObjectIds.m_nNum, accessing each entry through the bounds-checked CExoArrayList::operator[] (which asserts 0 <= i < m_nNum and calls g_pExoGlobals->m_pAssertHandler->LogAssert referencing exobase.h line 0x72b on violation). If m_aObjectIds[i] equals nTargetId, it immediately returns 1; if the loop completes or the array is empty, it returns 0. No object state is mutated during the search. Holding a zero-initialized local nResult in ebp across the loop reproduces MSVC 7.1's exact callee-saved register allocation (ebp = 0, esi = loop index, edi = this, ebx = &nTargetId) and split empty-array vs loop-exit epilogues.
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct CExoArrayListUInt {
    int m_nNum;
    int m_nArraySize;
    unsigned int* m_pElement;

    __forceinline unsigned int& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoGlobals->m_pAssertHandler->LogAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CObjectIdSet {
    unsigned int m_pad00[10];
    CExoArrayListUInt m_aObjectIds;

    int ContainsObjectId(const unsigned int& nTargetId);
};

int CObjectIdSet::ContainsObjectId(const unsigned int& nTargetId) {
    int nResult = 0;
    for (int i = 0; i < m_aObjectIds.m_nNum; ++i) {
        if (m_aObjectIds[i] == nTargetId) {
            nResult = 1;
            break;
        }
    }
    return nResult;
}

// Function: je_crt_004e16a0
// Address:  0x004e16a0 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:04:53.051Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e16a0
/*
 * Notes:
 * CPairArrayList::DelIndex deletes the 8-byte SPairEntry at the specified index from the dynamic array list, shifting all subsequent entries down by one slot while validating pre- and post-condition bounds assertions.
 * 
 * Parameters: int nIndex (0-based index of the element to remove, ret 4).
 * 
 * Key globals and fields: CPairArrayList stores num (+0x0), array_size (+0x4), and SPairEntry* element (+0x8, 8-byte elements). Bounds failures report to g_pExoBase->m_pDebug->Assert (+0x8).
 * 
 * Algorithm: Asserts 0 <= nIndex < num (exobase.h line 2030). Decrements num and loops i from nIndex to num - 1, copying both 32-bit words of element[i + 1] into element[i]. Finally asserts num >= 0 (exobase.h line 2037) before returning.
 * 
 * Compiler codegen details: MSVC 7.1 (/O2 /G7) lowers --num to add dword ptr [edi], -1, ++i to add esi, 1, and emits the post-decrement assertion as a tail call after popping edi and esi.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SPairEntry {
    int m_nFirst;
    int m_nSecond;
};

class CPairArrayList {
public:
    int num;
    int array_size;
    SPairEntry* element;

    void DelIndex(int nIndex);
};

void CPairArrayList::DelIndex(int nIndex) {
    if (nIndex < 0 || nIndex >= num) {
        g_pExoBase->m_pDebug->Assert(2030, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    --num;
    for (; nIndex < num; ++nIndex) {
        element[nIndex] = element[nIndex + 1];
    }
    if (num < 0) {
        g_pExoBase->m_pDebug->Assert(2037, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
}

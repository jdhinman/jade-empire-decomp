// Function: je_crt_00471790
// Address:  0x00471790 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:52:03.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471790
/*
 * Notes:
 * CKeyRegistry::AddKeyNode allocates and initializes a new 8-byte `SKeyNode` for `nKey` with reference count 1, inserts it into the global `CExoArrayList<SKeyNode*>` either at the end (`!bSorted`) or in ascending unsigned key order (`bSorted`), and returns the insertion index.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CKeyRegistry*` (unused; operates on global `g_KeyNodes`).
 * - `nKey` (stack arg 1, `[esp+0x8]` after `push ebx`): 32-bit unsigned key value.
 * - `bSorted` (stack arg 2, `[esp+0x8]` at entry): boolean controlling sorted vs append insertion.
 * - `SKeyNode`: 8-byte struct (`uint32_t m_nKey`, `int m_nRefCount`) default-constructed to `(0x1000000, 0)`.
 * - `g_KeyNodes`: global `CExoArrayList<SKeyNode*>` (`m_nNum` at `+0x00`, `m_pElement` at `+0x08`).
 * 
 * Algorithm and Side Effects:
 * 1. Reads `nCount = g_KeyNodes.m_nNum`. If `!bSorted`, sets `nInsertIdx = nCount`; otherwise scans `nInsertIdx = 0 .. nCount - 1` (with inlined `operator[]` bounds check asserting `exobase.h` line `0x72B`) and stops at the first element with `m_nKey > nKey` (unsigned `ja`).
 * 2. Allocates `pNode = new SKeyNode()`, sets `pNode->m_nKey = nKey` and `pNode->m_nRefCount = 1`, calls `g_KeyNodes.Insert(pNode, nInsertIdx)`, and returns `nInsertIdx`.
 * 
 * Compiler Notes:
 * Defining `CExoArrayList<T>::Insert(const T&, int)` as `__declspec(noinline)` in the same TU (mirroring `exobase.h`) lets MSVC 7.1 `/O2 /G7` prove `pNode` is not mutated through `&pNode`, keeping `eax` live for `pNode->m_nRefCount = 1` without reloading from `[esp+0x14]`.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    __declspec(noinline) void Insert(const T& tElem, int nIndex) {
        m_pElement[nIndex] = tElem;
        m_nNum++;
    }
};

struct SKeyNode {
    uint32_t m_nKey;
    int m_nRefCount;

    SKeyNode() : m_nKey(0x1000000), m_nRefCount(0) {}
};

extern CExoArrayList<SKeyNode*> g_KeyNodes;

struct CKeyRegistry {
    int AddKeyNode(uint32_t nKey, bool bSorted);
};

int CKeyRegistry::AddKeyNode(uint32_t nKey, bool bSorted) {
    int nCount = g_KeyNodes.m_nNum;
    int nInsertIdx;

    if (!bSorted) {
        nInsertIdx = nCount;
    } else {
        for (nInsertIdx = 0; nInsertIdx < nCount; nInsertIdx++) {
            if (g_KeyNodes[nInsertIdx]->m_nKey > nKey) {
                break;
            }
        }
    }

    SKeyNode* pNode = new SKeyNode();
    pNode->m_nKey = nKey;
    pNode->m_nRefCount = 1;
    g_KeyNodes.Insert(pNode, nInsertIdx);
    return nInsertIdx;
}

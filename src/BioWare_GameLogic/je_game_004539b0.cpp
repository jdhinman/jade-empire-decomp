// Function: je_game_004539b0
// Address:  0x004539b0 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-20T23:45:44.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004539b0
/*
 * Notes:
 * CCollisionHierarchy::ResetAndAdd (BioWare collision hierarchy). The object holds a CExoArrayList<T*> at offset 0x1c with layout m_nCount (+0x1c), m_nAllocated (+0x20) and m_pElements (+0x24). The method first zeroes m_nCount, then calls Release() on the object's CRefCountedBufferPair state at offset 0 (refcount pointer at +4, primary and secondary arrays at +8 and +0xc). After that it walks nCount caller-supplied source records of stride 0x2c and appends the address of each record to the pointer list. CExoArrayList::Add is inlined: it asserts m_nCount <= m_nAllocated through g_pExoBase->m_pDebug->AssertFailure(0x77c, "../commoninclude\\exobase.h", 0), and when count equals allocated it calls the out-of-line Allocate(max(16, 2*allocated)); the zero-capacity path materializes 0x10. Compiled with MSVC 7.1 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope plus the /G7 fallback pass, which produces add [esi],1 instead of inc and a countdown EBX loop with EDI as the advancing source pointer. All 42 normalized instructions match the target with zero stack delta and a clean full-TU match.
 */

#include "je_common.h"

struct Item {
    uint8_t m_data[0x2c];
};

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int nCode);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);

    void Add(T item) {
        if (m_nCount > m_nAllocated) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 0x10);
        }
        m_pElements[m_nCount] = item;
        m_nCount++;
    }
};

class CCollisionHierarchy {
public:
    void Release();
    uint8_t m_pad00[0x1c];
    CExoArrayList<Item*> m_aItems;

    void ResetAndAdd(Item* pItems, int nCount);
};

void CCollisionHierarchy::ResetAndAdd(Item* pItems, int nCount) {
    m_aItems.m_nCount = 0;
    Release();
    for (int i = 0; i < nCount; i++) {
        m_aItems.Add(&pItems[i]);
    }
}

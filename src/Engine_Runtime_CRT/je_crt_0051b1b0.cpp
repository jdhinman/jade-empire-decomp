// Function: je_crt_0051b1b0
// Address:  0x0051b1b0 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:15:06.972Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b1b0
/*
 * Notes:
 * CManagedItemList::RemoveItemByID searches an embedded `CExoArrayList<CManagedItem*>` at offset `+0x0C` for the first item whose `m_nItemID` (`+0x08`) matches `nItemID`, deletes the item via its virtual destructor, removes its slot with `DelIndex`, and returns `1` (or `0` if not found).
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CManagedItemList*`, embedding `CExoArrayList<CManagedItem*> m_Items` at offset `+0x0C` (`m_nNum` at `+0x0C`, `m_pElement` at `+0x14`).
 * - `nItemID` (stack arg 1, `ret 0x4`): integer identifier of the item to remove.
 * - `CManagedItem`: polymorphic base with virtual destructor at vtable `+0x00` and `int m_nItemID` at `+0x08`.
 * - `g_pExoBase`: global engine base singleton holding `CExoDebug* m_pDebug` at `+0x08`.
 * 
 * Algorithm and Side Effects:
 * 1. Captures `nCount = m_Items.m_nNum` and initializes `bRemoved = 0`.
 * 2. Loops `i` from `0` while `i < nCount`. On each iteration, bounds-checks `m_Items[i]` (asserting `../commoninclude\exobase.h` line `0x72B`) and compares `m_Items[i]->m_nItemID == nItemID`.
 * 3. On match, indexes `m_Items[i]` again, invokes `delete m_Items[i]` (null-checked virtual scalar deleting destructor with flag `1`), calls `m_Items.DelIndex(i)`, sets `bRemoved = 1`, and breaks out of the loop.
 * 4. Returns `bRemoved`.
 * 
 * Compiler Notes:
 * Initializing `int bRemoved = 0;` before the loop and setting `bRemoved = 1; break;` produces the exact `xor eax, eax` pre-loop zeroing (`jle` directly to the shared epilogue when `nCount <= 0`) and lazy `push ebp` inside the loop guard.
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
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void DelIndex(int nIndex);
};

struct CManagedItem {
    virtual ~CManagedItem();
    uint8_t m_pad04[0x04];
    int m_nItemID;
};

struct CManagedItemList {
    uint8_t m_pad00[0x0C];
    CExoArrayList<CManagedItem*> m_Items;

    int RemoveItemByID(int nItemID);
};

int CManagedItemList::RemoveItemByID(int nItemID) {
    int nCount = m_Items.m_nNum;
    int bRemoved = 0;

    for (int i = 0; i < nCount; i++) {
        if (m_Items[i]->m_nItemID == nItemID) {
            delete m_Items[i];
            m_Items.DelIndex(i);
            bRemoved = 1;
            break;
        }
    }

    return bRemoved;
}

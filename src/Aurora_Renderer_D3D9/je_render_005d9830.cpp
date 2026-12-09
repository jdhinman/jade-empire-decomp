// Function: je_render_005d9830
// Address:  0x005d9830 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:11:57.569Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9830
/*
 * Notes:
 * PruneExpiredRenderItems (0x005d9830, 196 bytes) drains expired entries from the head of a time-sorted global render item array list, deleting each entry whose expiration timestamp precedes the current render clock.
 * 
 * Parameters & Key Offsets:
 * - Void free function taking no arguments and returning void.
 * - Operates on global CAuroraArrayList<CTimedItem*> g_aTimedItems (CTimedItem** m_pElement at 0x0079bdd8, int m_nNum at 0x0079bddc) and global float g_fCurrentRenderTime (0x0079bda8).
 * - Reads float CTimedItem::m_fExpireTime at +0x00.
 * - Invokes global operator delete (0x006b2306) on each expired item.
 * 
 * Algorithm & Side Effects:
 * 1. Loops while `g_aTimedItems.m_nNum != 0` and `g_aTimedItems.m_pElement[0]->m_fExpireTime < g_fCurrentRenderTime`.
 * 2. Evaluates `delete g_aTimedItems.m_pElement[0]`, whose inlined `~CTimedItem()` destructor calls `g_aTimedItems.Remove(this)` (linearly locating `this` via `IndexOf` and shifting subsequent pointers left via `DelIndex`) before freeing the object via `operator delete`.
 * 3. Immediately calls `g_aTimedItems.DelIndex(0)` to pop the front slot as well.
 * 
 * Codegen Notes:
 * Evaluating `delete g_aTimedItems.m_pElement[0]` directly inside the `while (m_nNum != 0 && m_pElement[0]->m_fExpireTime < g_fCurrentRenderTime)` loop preserves MSVC 7.1's `test esi, esi; je` null check around the inlined destructor and `operator delete` even after `fld [esi]`, matching all 58 instructions under `/G7`.
 */

#include "je_common.h"

struct CTimedItem;

template <typename T>
struct CAuroraArrayList {
    T* m_pElement;    // +0x00
    int m_nNum;       // +0x04
    int m_nArraySize; // +0x08

    int IndexOf(T elem) {
        for (int i = 0; i < m_nNum; ++i) {
            if (m_pElement[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int nIndex) {
        m_nNum--;
        for (int i = nIndex; i < m_nNum; ++i) {
            m_pElement[i] = m_pElement[i + 1];
        }
    }

    void Remove(T elem) {
        int nIdx = IndexOf(elem);
        DelIndex(nIdx);
    }
};

extern float g_fCurrentRenderTime;
extern CAuroraArrayList<CTimedItem*> g_aTimedItems;

struct CTimedItem {
    float m_fExpireTime;

    ~CTimedItem() {
        g_aTimedItems.Remove(this);
    }
};

void PruneExpiredRenderItems() {
    while (g_aTimedItems.m_nNum != 0 && g_aTimedItems.m_pElement[0]->m_fExpireTime < g_fCurrentRenderTime) {
        delete g_aTimedItems.m_pElement[0];
        g_aTimedItems.DelIndex(0);
    }
}

// Function: je_crt_0045a2f0
// Address:  0x0045a2f0 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:50:46.943Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a2f0
/*
 * Notes:
 * CConditionGroup::Evaluate checks whether a logic-gated condition group is satisfied by evaluating its child condition items in AND (`m_bRequireAll == 1`) or OR (`m_bRequireAll == 0`) mode, updating its cached state via `SetSatisfied`.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CConditionGroup*` with layout:
 *   - `+0x10`: `CConditionGraph* m_pGraph` (resolves child items by signed index via `GetItem(int)`)
 *   - `+0x16`: packed `uint8_t` bitfields: bit 0 `m_bSatisfied`, bit 1 `m_bReserved`, bit 2 `m_bRequireAll`
 *   - `+0x18`: embedded `CExoArrayList<int8_t> m_Items` (`m_nNum` at `+0x18`, `m_pElement` at `+0x20`)
 * - `CConditionItem`: stores `uint8_t m_bCompleted : 1` at offset `+0x59`.
 * 
 * Algorithm and Side Effects:
 * 1. If `m_bSatisfied` is already set, returns `1` immediately.
 * 2. Iterates `i` from `0` while `i < m_Items.m_nNum`, fetching each child via `m_pGraph->GetItem(m_Items[i])` (sign-extending `int8_t` and asserting `exobase.h` line `0x72B` on bounds error).
 * 3. If `(pItem->m_bCompleted != 0) == (!m_bRequireAll)` (first false child for AND, or first true child for OR), short-circuits by calling `SetSatisfied(!m_bRequireAll)` and returning `m_bSatisfied`.
 * 4. If the loop completes without short-circuiting, calls `SetSatisfied(m_bRequireAll)` and returns `m_bSatisfied`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /G7` lowers `!m_bRequireAll` on bit 2 of `[esi+0x16]` to `shr reg, 0x2; not reg; and reg, 0x1`, lazily pushes `edi` after the fast `m_bSatisfied` check, and re-reads `m_bSatisfied` (`and eax, 0x1`) after each `SetSatisfied` call.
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
};

struct CConditionItem {
    uint8_t m_pad00[0x59];
    uint8_t m_bCompleted : 1;
};

struct CConditionGraph {
    CConditionItem* GetItem(int nIndex);
};

struct CConditionGroup {
    uint8_t m_pad00[0x10];
    CConditionGraph* m_pGraph;      // +0x10
    uint8_t m_pad14[0x02];
    uint8_t m_bSatisfied : 1;       // +0x16 bit 0
    uint8_t m_bReserved : 1;        // +0x16 bit 1
    uint8_t m_bRequireAll : 1;      // +0x16 bit 2
    uint8_t m_pad17;
    CExoArrayList<int8_t> m_Items;  // +0x18

    void SetSatisfied(int bValue);
    int Evaluate();
};

int CConditionGroup::Evaluate() {
    if (m_bSatisfied) {
        return 1;
    }

    for (int i = 0; i < m_Items.m_nNum; i++) {
        CConditionItem* pItem = m_pGraph->GetItem(m_Items[i]);
        if ((pItem->m_bCompleted != 0) == (!m_bRequireAll)) {
            SetSatisfied(!m_bRequireAll);
            return m_bSatisfied;
        }
    }

    SetSatisfied(m_bRequireAll);
    return m_bSatisfied;
}

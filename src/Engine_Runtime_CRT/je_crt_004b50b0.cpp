// Function: je_crt_004b50b0
// Address:  0x004b50b0 (257 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:12:18.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b50b0
/*
 * Notes:
 * CCreatureState::ClearAllState (0x004B50B0) resets a creature's derived state by clearing its base state, draining and deleting all queued CActionItem entries in m_aActionItems, and destroying its sub-controller object.
 * 
 * Parameters (thiscall):
 * - this (ECX): CCreatureState* instance derived from CCreatureBase.
 * 
 * Key Structure Offsets:
 * - CCreatureBase: exposes ClearBaseState() (0x004D8D00).
 * - CCreatureState + 0x1AC: CSubController* m_pSubController (non-virtual destructor 0x004AF510).
 * - CCreatureState + 0x1CC: int32_t m_nActiveState (cleared to 0).
 * - CCreatureState + 0x22C: CActionItemArray m_aActionItems (`m_nNumElements` at +0x22C, `m_nArraySize` at +0x230, `m_pElements` at +0x234; elements have non-virtual destructor 0x00458250).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `ClearBaseState()` and zeroes `m_nActiveState = 0`.
 * 2. Loops while `m_aActionItems.m_nNumElements != 0`: deletes `m_aActionItems[0]` (invoking `operator[](0)` with bounds assertion at `exobase.h` line 0x72B) and removes index 0 via `RemoveAt(0)` (asserting at lines 0x7EE and 0x7F5, decrementing `m_nNumElements`, and shifting remaining pointers down).
 * 3. Deletes `m_pSubController` (invoking its non-virtual destructor and `operator delete`) and nulls the pointer.
 * 
 * Compiler Codegen Notes:
 * Iterating directly on the `nIndex` parameter inside `RemoveAt` (`while (nIndex < m_nNumElements) { m_pElements[nIndex] = m_pElements[nIndex + 1]; ++nIndex; }`) matches `exobase.h`'s exact template implementation: MSVC keeps `nIndex = 0` in `edi` across the `0x7EE` assertion, passes `push edi` as the null assert message, and reuses `edi` as the shift-loop induction variable.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CActionItem {
public:
    ~CActionItem();
};

class CSubController {
public:
    ~CSubController();
};

class CActionItemArray {
public:
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    CActionItem** m_pElements;

    CActionItem* operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x7EE, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        --m_nNumElements;
        while (nIndex < m_nNumElements) {
            m_pElements[nIndex] = m_pElements[nIndex + 1];
            ++nIndex;
        }
        if (m_nNumElements < 0) {
            g_pExoBase->m_pDebug->Assert(0x7F5, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
    }
};

class CCreatureBase {
public:
    void ClearBaseState();
};

class CCreatureState : public CCreatureBase {
public:
    uint8_t m_pad00[0x1AC];
    CSubController* m_pSubController;
    uint8_t m_pad1B0[0x1C];
    int32_t m_nActiveState;
    uint8_t m_pad1D0[0x5C];
    CActionItemArray m_aActionItems;

    void ClearAllState();
};

void CCreatureState::ClearAllState() {
    ClearBaseState();
    m_nActiveState = 0;

    while (m_aActionItems.m_nNumElements != 0) {
        delete m_aActionItems[0];
        m_aActionItems.RemoveAt(0);
    }

    delete m_pSubController;
    m_pSubController = 0;
}

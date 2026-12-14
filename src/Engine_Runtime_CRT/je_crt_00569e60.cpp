// Function: je_crt_00569e60
// Address:  0x00569e60 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:57:08.571Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569e60
/*
 * Notes:
 * CGuiPanelController::ValidateSelection (Engine_Runtime_CRT.cpp, 48 bytes, __thiscall) ensures that a UI panel's cached selection pointer remains valid within its backing list manager, resetting the selection to the default/first entry if it is NULL or no longer present. Invoked by UI panel update routines (caller at 0x0053c380).
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a CGuiPanelController instance with:
 *   - +0x1258 (m_pListManager): Pointer to the backing CGuiListManager subobject (must be non-null).
 *   - +0x125c (m_pSelectedEntry): Cached pointer to the currently selected CGuiListEntry (nullable).
 * 
 * Behavior & Invariants:
 * Checks whether m_pSelectedEntry is non-null; if so, queries m_pListManager->ContainsEntry(m_pSelectedEntry) (0x00527f90). If m_pSelectedEntry is NULL or ContainsEntry returns 0 (false), refreshes m_pSelectedEntry by calling m_pListManager->GetFirstEntry() (0x005299c0). If the existing selection is still valid, returns immediately without modifying state.
 * 
 * Codegen Notes:
 * MSVC 7.1 /O2 preserves this in ESI across both __thiscall calls, short-circuiting the logical OR with je (null check) and jne (valid check) before reloading m_pListManager (+0x1258) into ECX for the fallback call and storing EAX to [esi+0x125c].
 */

#include "je_common.h"

struct CGuiListEntry;

class CGuiListManager {
public:
    int32_t ContainsEntry(CGuiListEntry* pEntry);
    CGuiListEntry* GetFirstEntry();
};

class CGuiPanelController {
public:
    uint8_t m_pad00[0x1258];
    CGuiListManager* m_pListManager;
    CGuiListEntry* m_pSelectedEntry;

    void ValidateSelection();
};

void CGuiPanelController::ValidateSelection() {
    if (m_pSelectedEntry == 0 || !m_pListManager->ContainsEntry(m_pSelectedEntry)) {
        m_pSelectedEntry = m_pListManager->GetFirstEntry();
    }
}

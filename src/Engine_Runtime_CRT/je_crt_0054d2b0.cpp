// Function: je_crt_0054d2b0
// Address:  0x0054d2b0 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:19:48.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d2b0
/*
 * Notes:
 * UpdateItemCountLabel (0x0054d2b0, Engine_Runtime_CRT.cpp) is an internal static UI helper called from inventory/shop slot refresh routines (`0x54d880`, `0x54db10`, `0x54e890`) to display an item's stack count (formatted as `"%ux"`) or a default empty/placeholder string reference (`0x94`) on a `CGuiItemSlot`'s embedded text label.
 * 
 * ABI & Struct Layout:
 * - Internal `static` function compiled under MSVC 7.1 `/O2` with automatic custom-register ABI (`ret`, caller cleans 1 stack arg):
 *   - `ESI`: `CGuiItemSlot* pSlot` (embedded `CGuiText m_label` at `+0x28C`).
 *   - Stack `[esp+0x40]`: `int nItemId` passed to `CInventory::FindItem` (`0x593150`).
 * - Global `g_pClientExoApp` (`0x76ea40`) holds `CInventory* m_pInventory` at `+0x5E4`.
 * - `CInventoryEntry` holds `unsigned int m_nCount` at `+0x10`.
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns if `pSlot`, `g_pClientExoApp`, or `g_pClientExoApp->m_pInventory` is null.
 * 2. Looks up `pEntry = pInventory->FindItem(nItemId)` and extracts `nCount = pEntry ? pEntry->m_nCount : 0`.
 * 3. If `nCount == 0`, sets the label via `pSlot->m_label.SetStrRef(0x94)` (`0x5292f0`).
 * 4. Otherwise formats `nCount` into a 32-byte stack buffer (`sprintf(sBuf, "%ux", nCount)`) and updates the label via `pSlot->m_label.SetText(sBuf)` (`0x529280`, implicit 12-byte `CExoString` temporary).
 * 
 * Compiler Notes:
 * Defining `UpdateItemCountLabel` as `static __declspec(noinline)` with a same-TU caller causes MSVC 7.1 `/O2 /GS /EHsc` to assign `pSlot` to `ESI`, emit the `/GS` cookie for `char sBuf[32]` (`sub esp, 0x30`), and emit the exact 1-state SEH unwind table (`0x6d1298`) for the temporary `CExoString`.
 */

#include <stdio.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const char* sSource);
    ~CExoString();
};

struct CGuiText {
    void SetStrRef(unsigned int nStrRef);
    void SetText(const CExoString& sText);
};

struct CGuiItemSlot {
    unsigned char m_pad00[0x28C];
    CGuiText m_label;
};

struct CInventoryEntry {
    unsigned char m_pad00[0x10];
    unsigned int m_nCount;
};

struct CInventory {
    CInventoryEntry* FindItem(int nItemId);
};

struct CClientExoApp {
    unsigned char m_pad00[0x5E4];
    CInventory* m_pInventory;
};

extern CClientExoApp* g_pClientExoApp;

static __declspec(noinline) void UpdateItemCountLabel(CGuiItemSlot* pSlot, int nItemId) {
    if (!pSlot) {
        return;
    }
    if (!g_pClientExoApp) {
        return;
    }
    CInventory* pInventory = g_pClientExoApp->m_pInventory;
    if (!pInventory) {
        return;
    }

    CInventoryEntry* pEntry = pInventory->FindItem(nItemId);
    unsigned int nCount = pEntry ? pEntry->m_nCount : 0;
    if (nCount == 0) {
        pSlot->m_label.SetStrRef(0x94);
    } else {
        char sBuf[32];
        sprintf(sBuf, "%ux", nCount);
        pSlot->m_label.SetText(sBuf);
    }
}

void RefreshItemSlot(CGuiItemSlot* pSlot, int nItemId) {
    UpdateItemCountLabel(pSlot, nItemId);
}

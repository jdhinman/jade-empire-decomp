// Function: je_ui_0051d7a0
// Address:  0x0051d7a0 (184 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:19:07.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051d7a0
/*
 * Notes:
 * CGuiManager::BringPanelToFront moves a standard GUI panel to the top (end) of the manager's z-order list and refreshes panel ordering, asserting if the panel is modal or not managed.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 1 stack arg `ret 0x4`): `CGuiManager*` containing `CPanelArrayList m_aPanels` at `+0x30` (`m_nCount` at `+0x30`, `m_pElements` at `+0x38`) and `CPanelArrayList m_aModalPanels` at `+0x3C` (`m_nCount` at `+0x3C`, `m_pElements` at `+0x44`).
 * - `pPanel` (`[esp+0x4]`): `CGuiPanel*` to promote to the front of `m_aPanels`.
 * 
 * Algorithm and Side Effects:
 * 1. Searches `m_aModalPanels` via `IndexOf(pPanel)`. If found (`!= -1`), triggers `g_pExoBase->m_pDebug->AssertFail(0x527, ".\\cgui.cpp", "CGuiManager::BringPanelToFront - Can't change order of modal panels")` and returns immediately without modifying either list.
 * 2. Searches `m_aPanels` via `IndexOf(pPanel)`.
 *    - If not found (`nIndex == -1`), triggers `AssertFail(0x52F, ".\\cgui.cpp", "CGuiManager::BringPanelToFront - Panel is not contained in manager")`.
 *    - Otherwise, calls `m_aPanels.RemoveAt(nIndex)` (`0x57ebe0`) followed by `m_aPanels.Add(pPanel)` (`0x4064a0`, passing `&pPanel`) to move the pointer to the end of the array.
 * 3. Calls `RefreshPanelOrder()` (`0x51ce40`) on both non-modal paths.
 * 
 * Edge Cases and Compiler Details:
 * - Placing `if (nIndex == -1)` before the `else` block with a single shared `RefreshPanelOrder()` call afterward causes MSVC 7.1 to shrink-wrap `push esi` past the modal check, emit both `cmp eax, -1` guards in the exact block order, and tail-duplicate `RefreshPanelOrder()`.
 */

struct CDebugService {
    void AssertFail(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CDebugService* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CGuiPanel;

struct CPanelArrayList {
    int m_nCount;
    int m_nCapacity;
    CGuiPanel** m_pElements;

    int IndexOf(CGuiPanel* pPanel) {
        for (int i = 0; i < m_nCount; i++) {
            if (m_pElements[i] == pPanel) {
                return i;
            }
        }
        return -1;
    }

    void RemoveAt(int nIndex);
    void Add(CGuiPanel*& pPanel);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x30];
    CPanelArrayList m_aPanels;
    CPanelArrayList m_aModalPanels;

    void RefreshPanelOrder();
    void BringPanelToFront(CGuiPanel* pPanel);
};

void CGuiManager::BringPanelToFront(CGuiPanel* pPanel) {
    if (m_aModalPanels.IndexOf(pPanel) != -1) {
        g_pExoBase->m_pDebug->AssertFail(0x527, ".\\cgui.cpp", "CGuiManager::BringPanelToFront - Can't change order of modal panels");
        return;
    }

    int nIndex = m_aPanels.IndexOf(pPanel);
    if (nIndex == -1) {
        g_pExoBase->m_pDebug->AssertFail(0x52f, ".\\cgui.cpp", "CGuiManager::BringPanelToFront - Panel is not contained in manager");
    } else {
        m_aPanels.RemoveAt(nIndex);
        m_aPanels.Add(pPanel);
    }
    RefreshPanelOrder();
}

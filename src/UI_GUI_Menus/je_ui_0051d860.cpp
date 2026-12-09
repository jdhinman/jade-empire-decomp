// Function: je_ui_0051d860
// Address:  0x0051d860 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:26:43.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051d860
/*
 * Notes:
 * Moves a GUI panel to the front (index 0) of the GUI manager's z-order panel list, rejecting fixed-order panels and logging warnings on invalid requests.
 * 
 * Subsystem & Role:
 * Part of the Aurora GUI manager (`CGuiManager::BringPanelToFront`, `.\\cgui.cpp`). Maintains panel draw/input priority ordering while preventing reordering of pinned/fixed panels.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiManager*` containing:
 *   - `+0x30`: `CGuiPanelArray m_aPanels` (`+0x30` count, `+0x34` capacity, `+0x38` data)
 *   - `+0x3c`: `CGuiPanelArray m_aFixedPanels` (`+0x3c` count, `+0x40` capacity, `+0x44` data)
 * - `pPanel`: `CGuiPanel*` to promote to front.
 * 
 * Algorithm & Side Effects:
 * 1. Searches `m_aFixedPanels` linearly for `pPanel`. If found (index != `-1`), logs a debug warning via `g_pExoBase->m_pDebug->LogWarning` (`0x5a3290`, line `0x547` in `.\\cgui.cpp`) and returns immediately without modifying panel order.
 * 2. Searches `m_aPanels` linearly for `pPanel`. If not found (index == `-1`), logs a warning at line `0x54f`. Otherwise removes the panel from its current index (`RemoveAt`, `0x57ebe0`) and re-inserts it at index `0` (`InsertAt`, `0x51d0c0`).
 * 3. Calls `UpdatePanelOrder()` (`0x51ce40`) on both the not-found and reordered paths.
 * 
 * Edge Cases & Invariants:
 * - Fixed panels return early without calling `UpdatePanelOrder()`.
 * - Panels absent from both lists still trigger `UpdatePanelOrder()` after logging the warning.
 * 
 * Compiler Codegen:
 * MSVC 7.1 inlines `Find()` with its `nResult = -1; ... break; return nResult;` pattern, emitting explicit `cmp eax, -1` checks at both join blocks, and tail-duplicates `UpdatePanelOrder()` into both the warning and reorder branches.
 */

struct CExoDebugLogger {
    void LogWarning(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CExoDebugLogger* m_pDebug;
};

extern CExoBaseGlobals* g_pExoBase;

class CGuiPanel;

struct CGuiPanelArray {
    int m_nCount;
    int m_nCapacity;
    CGuiPanel** m_pData;

    int Find(CGuiPanel* pPanel) {
        int nResult = -1;
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pData[i] == pPanel) {
                nResult = i;
                break;
            }
        }
        return nResult;
    }

    void RemoveAt(int nIndex);
    void InsertAt(CGuiPanel*& rpPanel, int nIndex);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x30];
    CGuiPanelArray m_aPanels;
    CGuiPanelArray m_aFixedPanels;

    void UpdatePanelOrder();
    void BringPanelToFront(CGuiPanel* pPanel);
};

void CGuiManager::BringPanelToFront(CGuiPanel* pPanel) {
    if (m_aFixedPanels.Find(pPanel) != -1) {
        g_pExoBase->m_pDebug->LogWarning(0x547, ".\\cgui.cpp", "CGuiManager::BringPanelToFront - Can't change order of fixed panel");
        return;
    }

    int nIndex = m_aPanels.Find(pPanel);
    if (nIndex == -1) {
        g_pExoBase->m_pDebug->LogWarning(0x54f, ".\\cgui.cpp", "CGuiManager::BringPanelToFront - Panel is not contained in manager");
    } else {
        m_aPanels.RemoveAt(nIndex);
        m_aPanels.InsertAt(pPanel, 0);
    }
    UpdatePanelOrder();
}

// Function: je_ui_0051d530
// Address:  0x0051d530 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:54:51.690Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051d530
/*
 * Notes:
 * Role & Subsystem:
 * CGuiPanel::SendControlToBack is a UI z-order management routine in the BioWare Aurora Engine GUI framework (UI_GUI_Menus / cgui.cpp). It moves an existing child control to index 0 of the panel's control list so it renders behind all sibling controls.
 * 
 * Parameters & Key Struct Layout:
 * - this (CGuiPanel*, ecx): Panel container holding CExoArrayList<CGuiControl*> m_aControls at +0x30 (+0x30 m_nNum, +0x34 m_nAllocated, +0x38 m_pElements).
 * - pControl (CGuiControl*): Pointer to the child control to reorder to the back of the panel.
 * 
 * Algorithm & Side Effects:
 * 1. Searches m_aControls linearly via IndexOf(pControl) to locate the control's current index.
 * 2. If not found (nIndex == -1), logs an error via g_pExoBase->m_pErrorHandler->LogError(948, ".\\cgui.cpp", "CGuiPanel::SendControlToBack - control is not a part of the panel") and returns without modifying the array.
 * 3. Otherwise removes the entry at nIndex via m_aControls.DelIndex(nIndex) and reinserts pControl at position 0 via m_aControls.Insert(pControl, 0).
 * 
 * Compiler Codegen Details:
 * Inlining IndexOf(const T&) directly into SendControlToBack lets MSVC 7.1 (/O2 /G7) hold &m_aControls in esi, walk m_pElements via pointer increment add edx, 4 alongside add eax, 1, and pass &pControl by stack address (lea ecx, [esp+0x10]) to Insert(const T&, 0), matching all 38 instructions with stack_delta == 0.
 */

class CExoErrorHandler {
public:
    void LogError(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

class CGuiControl;

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    int IndexOf(const T& elem) const {
        for (int i = 0; i < m_nNum; ++i) {
            if (m_pElements[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int nIndex);
    void Insert(const T& elem, int nIndex);
};

class CGuiPanel {
public:
    int m_nPad0[12];
    CExoArrayList<CGuiControl*> m_aControls;

    void SendControlToBack(CGuiControl* pControl);
};

void CGuiPanel::SendControlToBack(CGuiControl* pControl) {
    int nIndex = m_aControls.IndexOf(pControl);
    if (nIndex == -1) {
        g_pExoBase->m_pErrorHandler->LogError(948, ".\\cgui.cpp", "CGuiPanel::SendControlToBack - control is not a part of the panel");
        return;
    }
    m_aControls.DelIndex(nIndex);
    m_aControls.Insert(pControl, 0);
}

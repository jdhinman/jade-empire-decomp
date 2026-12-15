// Function: je_ui_0051d920
// Address:  0x0051d920 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:41:49.799Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051d920
/*
 * Notes:
 * Role: CGuiManager::PushModalPanel(CGuiPanel* pPanel) in cgui.cpp / UI_GUI_Menus.cpp (VA 0x0051d920, 144 B). Pushes a GUI panel onto the GUI manager's modal panel stack after validating it is non-null, registered with the manager, and not already modal.
 * 
 * ABI & Struct Layout (`this` in ECX, __thiscall, 1 stack arg `pPanel`, `ret 4`):
 * - +0x30: m_aPanels (CExoArrayList<CGuiPanel*>), searched by FindPanel (0x0051cc70).
 * - +0x3C: m_aModalPanels (CExoArrayList<CGuiPanel*>), searched by FindModalPanel (0x0051cc10) and appended via CExoArrayList::Add(const T&) (0x004064a0).
 * - g_pExoBase (0x0076c588) +0x08: CExoDebug* for WriteToErrorFile (0x005a3290).
 * 
 * Algorithm & Side Effects:
 * 1. If pPanel is null, logs "CGuiManager::PushModalPanel - No panel specified" (.\cgui.cpp:1507) and returns 0.
 * 2. If FindPanel(pPanel) returns -1, registers it via AddPanel(pPanel, 0, 1) (0x0051d6e0).
 * 3. If FindModalPanel(pPanel) != -1, logs "Specified panel is already on the modal stack" (.\cgui.cpp:1518) and returns 0.
 * 4. Appends pPanel to m_aModalPanels via Add(pPanel) and returns 1.
 * 
 * Codegen: Providing the real header body of CExoArrayList<T>::Add(const T&) (from exobase.h:1916) lets MSVC 7.1 (/O2) emit it out-of-line while proving &pPanel does not escape or mutate pPanel, keeping pPanel in EDI across calls and passing lea edx,[esp+0xc] directly.
 */

#include "je_common.h"

class CGuiPanel;

class CExoDebug {
public:
    void WriteToErrorFile(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    void Allocate(int nSize);

    void Add(const T& element) {
        if (m_nCount > m_nCapacity) {
            g_pExoBase->m_pDebug->WriteToErrorFile(
                0x77c,
                "../commoninclude\\exobase.h",
                0);
        }
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? m_nCapacity * 2 : 16);
        }
        m_pElements[m_nCount++] = element;
    }
};

class CGuiManager {
public:
    unsigned char m_pad00[0x3C];
    CExoArrayList<CGuiPanel*> m_aModalPanels;

    int FindPanel(CGuiPanel* pPanel);
    int AddPanel(CGuiPanel* pPanel, int bFlag1, int bFlag2);
    int FindModalPanel(CGuiPanel* pPanel);
    int PushModalPanel(CGuiPanel* pPanel);
};

int CGuiManager::PushModalPanel(CGuiPanel* pPanel) {
    if (!pPanel) {
        g_pExoBase->m_pDebug->WriteToErrorFile(
            1507,
            ".\\cgui.cpp",
            "CGuiManager::PushModalPanel - No panel specified");
        return 0;
    }

    if (FindPanel(pPanel) == -1) {
        AddPanel(pPanel, 0, 1);
    }

    if (FindModalPanel(pPanel) != -1) {
        g_pExoBase->m_pDebug->WriteToErrorFile(
            1518,
            ".\\cgui.cpp",
            "CGuiManager::PushModalPanel - Specified panel is already on the modal stack");
        return 0;
    }

    m_aModalPanels.Add(pPanel);
    return 1;
}
